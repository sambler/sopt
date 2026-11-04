-- Database generated with pgModeler (PostgreSQL Database Modeler).
-- pgModeler version: 1.1.6
-- PostgreSQL version: 17.0
-- Project Site: pgmodeler.io
-- Model Author: ---
-- object: scpt | type: ROLE --
-- DROP ROLE IF EXISTS scpt;
CREATE ROLE scpt WITH 
	LOGIN;
-- ddl-end --


-- Database creation must be performed outside a multi lined SQL file. 
-- These commands were put in this file only as a convenience.
-- 
-- object: scpt_data | type: DATABASE --
-- DROP DATABASE IF EXISTS scpt_data;
CREATE DATABASE scpt_data;
-- ddl-end --


-- object: public.stock_activity | type: TABLE --
-- DROP TABLE IF EXISTS public.stock_activity CASCADE;
CREATE TABLE public.stock_activity (
	id serial NOT NULL,
	ticker varchar(6) NOT NULL,
	id_brokers integer NOT NULL,
	happened timestamptz,
	qty integer,
	price numeric(12,5),
	CONSTRAINT stock_activity_pk PRIMARY KEY (id)
);
-- ddl-end --
ALTER TABLE public.stock_activity OWNER TO scpt;
-- ddl-end --

-- object: public.stock_price_history | type: TABLE --
-- DROP TABLE IF EXISTS public.stock_price_history CASCADE;
CREATE TABLE public.stock_price_history (
	id serial NOT NULL,
	ticker varchar(6) NOT NULL,
	happened timestamptz,
	price numeric(12,5),
	CONSTRAINT stock_price_history_pk PRIMARY KEY (id)
);
-- ddl-end --
ALTER TABLE public.stock_price_history OWNER TO scpt;
-- ddl-end --

-- object: public.stock_dividend_history | type: TABLE --
-- DROP TABLE IF EXISTS public.stock_dividend_history CASCADE;
CREATE TABLE public.stock_dividend_history (
	id serial NOT NULL,
	ticker varchar(6) NOT NULL,
	happened timestamptz,
	amt numeric(12,5),
	CONSTRAINT stock_dividend_history_pk PRIMARY KEY (id)
);
-- ddl-end --
ALTER TABLE public.stock_dividend_history OWNER TO scpt;
-- ddl-end --

-- object: public.calls | type: TABLE --
-- DROP TABLE IF EXISTS public.calls CASCADE;
CREATE TABLE public.calls (
	id serial NOT NULL,
	ticker varchar(6) NOT NULL,
	id_brokers integer NOT NULL,
	happened timestamptz,
	expiry timestamptz,
	qty integer,
	price numeric(12,5),
	CONSTRAINT calls_pk PRIMARY KEY (id)
);
-- ddl-end --
ALTER TABLE public.calls OWNER TO scpt;
-- ddl-end --

-- object: public.puts | type: TABLE --
-- DROP TABLE IF EXISTS public.puts CASCADE;
CREATE TABLE public.puts (
	id serial NOT NULL,
	ticker varchar(6) NOT NULL,
	id_brokers integer NOT NULL,
	happened timestamptz,
	expiry timestamptz,
	qty integer,
	price numeric(12,5),
	CONSTRAINT puts_pk PRIMARY KEY (id)
);
-- ddl-end --
ALTER TABLE public.puts OWNER TO scpt;
-- ddl-end --

-- object: public.calls_archive | type: TABLE --
-- DROP TABLE IF EXISTS public.calls_archive CASCADE;
CREATE TABLE public.calls_archive (
	id integer NOT NULL,
	ticker varchar(6) NOT NULL,
	id_brokers integer NOT NULL,
	happened timestamptz,
	expiry timestamptz,
	qty integer,
	price numeric(12,5),
	CONSTRAINT calls_archive_pk PRIMARY KEY (id)
);
-- ddl-end --
ALTER TABLE public.calls_archive OWNER TO scpt;
-- ddl-end --

-- object: public.puts_archive | type: TABLE --
-- DROP TABLE IF EXISTS public.puts_archive CASCADE;
CREATE TABLE public.puts_archive (
	id integer NOT NULL,
	ticker varchar(6) NOT NULL,
	id_brokers integer NOT NULL,
	happened timestamptz,
	expiry timestamptz,
	qty integer,
	price numeric(12,5),
	CONSTRAINT puts_archive_pk PRIMARY KEY (id)
);
-- ddl-end --
ALTER TABLE public.puts_archive OWNER TO scpt;
-- ddl-end --

-- object: public.market | type: TYPE --
-- DROP TYPE IF EXISTS public.market CASCADE;
CREATE TYPE public.market AS
ENUM ('Nasdaq (US)','New York Stock Exchange','London Stock Exchange','Australian Securities Exchange','Shanghai Stock Exchange','Tokyo Stock Exchange','Euronext','Hong Kong Stock Exchange','Bombay Stock Exchange','National Stock Exchange','Shenzhen Stock Exchange','Toronto Stock Exchange','Saudi Exchange','Taiwan Stock Exchange','German Stock Exchange','Tehran Stock Exchange','SIX Swiss Exchange','Korea Exchange');
-- ddl-end --
ALTER TYPE public.market OWNER TO scpt;
-- ddl-end --

-- object: public.stocks | type: TABLE --
-- DROP TABLE IF EXISTS public.stocks CASCADE;
CREATE TABLE public.stocks (
	ticker varchar(6) NOT NULL,
	name text,
	market public.market,
	CONSTRAINT stocks_pk PRIMARY KEY (ticker)
);
-- ddl-end --
ALTER TABLE public.stocks OWNER TO scpt;
-- ddl-end --

-- object: stocks_fk | type: CONSTRAINT --
-- ALTER TABLE public.stock_price_history DROP CONSTRAINT IF EXISTS stocks_fk CASCADE;
ALTER TABLE public.stock_price_history ADD CONSTRAINT stocks_fk FOREIGN KEY (ticker)
REFERENCES public.stocks (ticker) MATCH FULL
ON DELETE RESTRICT ON UPDATE CASCADE;
-- ddl-end --

-- object: stocks_fk | type: CONSTRAINT --
-- ALTER TABLE public.stock_dividend_history DROP CONSTRAINT IF EXISTS stocks_fk CASCADE;
ALTER TABLE public.stock_dividend_history ADD CONSTRAINT stocks_fk FOREIGN KEY (ticker)
REFERENCES public.stocks (ticker) MATCH FULL
ON DELETE RESTRICT ON UPDATE CASCADE;
-- ddl-end --

-- object: stocks_fk | type: CONSTRAINT --
-- ALTER TABLE public.stock_activity DROP CONSTRAINT IF EXISTS stocks_fk CASCADE;
ALTER TABLE public.stock_activity ADD CONSTRAINT stocks_fk FOREIGN KEY (ticker)
REFERENCES public.stocks (ticker) MATCH FULL
ON DELETE RESTRICT ON UPDATE CASCADE;
-- ddl-end --

-- object: stocks_fk | type: CONSTRAINT --
-- ALTER TABLE public.calls DROP CONSTRAINT IF EXISTS stocks_fk CASCADE;
ALTER TABLE public.calls ADD CONSTRAINT stocks_fk FOREIGN KEY (ticker)
REFERENCES public.stocks (ticker) MATCH FULL
ON DELETE RESTRICT ON UPDATE CASCADE;
-- ddl-end --

-- object: stocks_fk | type: CONSTRAINT --
-- ALTER TABLE public.puts DROP CONSTRAINT IF EXISTS stocks_fk CASCADE;
ALTER TABLE public.puts ADD CONSTRAINT stocks_fk FOREIGN KEY (ticker)
REFERENCES public.stocks (ticker) MATCH FULL
ON DELETE RESTRICT ON UPDATE CASCADE;
-- ddl-end --

-- object: stocks_fk | type: CONSTRAINT --
-- ALTER TABLE public.calls_archive DROP CONSTRAINT IF EXISTS stocks_fk CASCADE;
ALTER TABLE public.calls_archive ADD CONSTRAINT stocks_fk FOREIGN KEY (ticker)
REFERENCES public.stocks (ticker) MATCH FULL
ON DELETE RESTRICT ON UPDATE CASCADE;
-- ddl-end --

-- object: stocks_fk | type: CONSTRAINT --
-- ALTER TABLE public.puts_archive DROP CONSTRAINT IF EXISTS stocks_fk CASCADE;
ALTER TABLE public.puts_archive ADD CONSTRAINT stocks_fk FOREIGN KEY (ticker)
REFERENCES public.stocks (ticker) MATCH FULL
ON DELETE RESTRICT ON UPDATE CASCADE;
-- ddl-end --

-- object: public.brokers | type: TABLE --
-- DROP TABLE IF EXISTS public.brokers;
CREATE TABLE public.brokers (
	id serial NOT NULL,
	name text,
	site text,
	CONSTRAINT brokers_pk PRIMARY KEY (id)
)
TABLESPACE pg_default;
-- ddl-end --
ALTER TABLE public.brokers OWNER TO postgres;
-- ddl-end --

-- object: brokers_fk | type: CONSTRAINT --
-- ALTER TABLE public.calls DROP CONSTRAINT IF EXISTS brokers_fk CASCADE;
ALTER TABLE public.calls ADD CONSTRAINT brokers_fk FOREIGN KEY (id_brokers)
REFERENCES public.brokers (id) MATCH FULL
ON DELETE RESTRICT ON UPDATE CASCADE;
-- ddl-end --

-- object: brokers_fk | type: CONSTRAINT --
-- ALTER TABLE public.calls_archive DROP CONSTRAINT IF EXISTS brokers_fk CASCADE;
ALTER TABLE public.calls_archive ADD CONSTRAINT brokers_fk FOREIGN KEY (id_brokers)
REFERENCES public.brokers (id) MATCH FULL
ON DELETE RESTRICT ON UPDATE CASCADE;
-- ddl-end --

-- object: brokers_fk | type: CONSTRAINT --
-- ALTER TABLE public.puts DROP CONSTRAINT IF EXISTS brokers_fk CASCADE;
ALTER TABLE public.puts ADD CONSTRAINT brokers_fk FOREIGN KEY (id_brokers)
REFERENCES public.brokers (id) MATCH FULL
ON DELETE RESTRICT ON UPDATE CASCADE;
-- ddl-end --

-- object: brokers_fk | type: CONSTRAINT --
-- ALTER TABLE public.puts_archive DROP CONSTRAINT IF EXISTS brokers_fk CASCADE;
ALTER TABLE public.puts_archive ADD CONSTRAINT brokers_fk FOREIGN KEY (id_brokers)
REFERENCES public.brokers (id) MATCH FULL
ON DELETE RESTRICT ON UPDATE CASCADE;
-- ddl-end --

-- object: brokers_fk | type: CONSTRAINT --
-- ALTER TABLE public.stock_activity DROP CONSTRAINT IF EXISTS brokers_fk CASCADE;
ALTER TABLE public.stock_activity ADD CONSTRAINT brokers_fk FOREIGN KEY (id_brokers)
REFERENCES public.brokers (id) MATCH FULL
ON DELETE RESTRICT ON UPDATE CASCADE;
-- ddl-end --

-- object: public.banking | type: TABLE --
-- DROP TABLE IF EXISTS public.banking CASCADE;
CREATE TABLE public.banking (
	id serial NOT NULL,
	id_brokers integer,
	happened timestamptz DEFAULT now(),
	credit numeric(16,4),
	debit numeric(16,4),
	description text,
	CONSTRAINT banking_pk PRIMARY KEY (id)
);
-- ddl-end --
ALTER TABLE public.banking OWNER TO scpt;
-- ddl-end --

-- object: banking_has_broker | type: CONSTRAINT --
-- ALTER TABLE public.banking DROP CONSTRAINT IF EXISTS banking_has_broker CASCADE;
ALTER TABLE public.banking ADD CONSTRAINT banking_has_broker FOREIGN KEY (id_brokers)
REFERENCES public.brokers (id) MATCH SIMPLE
ON DELETE RESTRICT ON UPDATE CASCADE;
-- ddl-end --


