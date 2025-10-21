/*
 * data_setup.h
 *
 * Copyright (c)2025 Shane Ambler <Develop@Shaneware.Biz>
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met:
 *
 * 1 Redistributions of source code must retain the above copyright
 *   notice, this list of conditions and the following disclaimer.
 * 2 Redistributions in binary form must reproduce the above
 *   copyright notice, this list of conditions and the following disclaimer
 *   in the documentation and/or other materials provided with the
 *   distribution.
 * 3 Neither the name of the  nor the names of its
 *   contributors may be used to endorse or promote products derived from
 *   this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 *
 */

#ifndef SCPT_DATA_SETUP_H
#define SCPT_DATA_SETUP_H

#include "data.h"

namespace data {

using namespace std;

extern const string db_for_creation;
extern string db_owner;
extern string db_owner_psswd;


class DBConnSetup : public DBConn
{
public:
    DBConnSetup(string user, string pass,
                string dbname=prefs::database_name, string host=prefs::database_host,
                string port=prefs::database_port);
    virtual ~DBConnSetup();

    // ddl creation -- for cli only
    bool create_database(string db_name);
    bool setup_data_structure();
#if DEBUGGING
    bool cleanout_test_structure();
#endif

private:
    bool check_db_exists();
    bool create_table_config();
    bool create_functions();
    bool create_table_stocks();
    bool create_table_brokers();
    bool create_table_banking();
    bool create_table_stock_price_history();
    bool create_table_stock_dividend_history();
    bool create_table_stock_activity();
    bool create_table_calls();
    bool create_table_calls_archive();
    bool create_table_puts();
    bool create_table_puts_archive();
    bool create_default_data();

};


const string ddl_check_db_exists("select datname from pg_catalog.pg_database where datname=$1");

const string ddl_grant_access("grant select, insert, update on all tables in schema public to "); // access role appended before call
const string ddl_grant_access_seq("grant select, update on all sequences in schema public to "); // access role appended before call
const string ddl_revoke_delete("revoke delete on all tables in schema public from "); // access role appended before call

const string ddl_check_structure_exists("select tablename from pg_tables where tablename = 'config' ");
const string ddl_check_expected("config");

const string ddl_table_config("create table config(key text not null, value text not null)");
const string ddl_start_vers("insert into config(key,value) values('dbvers', '0')");
const string ddl_set_dbvers("update config set value = $1 where key = 'dbvers' ");

// KEEP IN SYNC with market list in data.cpp
const string ddl_type_market("create type market as "
                            "enum ('Nasdaq', "
                            "'New York Stock Exchange',"
                            "'London Stock Exchange',"
                            "'Australian Securities Exchange',"
                            "'Shanghai Stock Exchange',"
                            "'Tokyo Stock Exchange',"
                            "'Euronext',"
                            "'Hong Kong Stock Exchange',"
                            "'Bombay Stock Exchange',"
                            "'National Stock Exchange',"
                            "'Shenzhen Stock Exchange',"
                            "'Toronto Stock Exchange',"
                            "'Saudi Exchange',"
                            "'Taiwan Stock Exchange',"
                            "'German Stock Exchange',"
                            "'Tehran Stock Exchange',"
                            "'SIX Swiss Exchange',"
                            "'Korea Exchange')" );

const string ddl_table_stocks("create table stocks(id serial, "
                              "ticker varchar(6) not null, "
                              "name text, "
                              "market market )");
const string ddl_pk_stocks( "alter table stocks "
                            "add constraint stocks_pk primary key(ticker)");

const string ddl_table_brokers("create table brokers(id serial, "
                               "name text, "
                               "site text )");
const string ddl_pk_brokers("alter table brokers "
                            "add constraint brokers_pk primary key(id)");

const string ddl_table_stock_activity("create table stock_activity(id serial, "
                                      "ticker varchar(6) not null, "
                                      "id_brokers integer not null, "
                                      "happened timestamptz default now(), "
                                      "qty integer, "
                                      "price numeric(12,5) ) ");
const string ddl_pk_stock_activity("alter table stock_activity "
                                   "add constraint stock_hist_pk primary key(id)");
const string ddl_fk_stock_activity("alter table stock_activity "
                                  "add constraint stock_has_history foreign key(ticker) "
                                  "references stocks(ticker) on update cascade on delete restrict");
const string ddl_fk_brk_stock_activity("alter table stock_activity "
                                       "add constraint stocks_have_broker foreign key(id_brokers) "
                                       "references brokers(id) on update cascade on delete restrict");

const string ddl_table_stock_price_history("create table stock_price_history ( "
                                           "id serial not null, "
                                           "ticker varchar(6) not null, "
                                           "id_brokers integer not null, "
                                           "happened timestamptz, "
                                           "price numeric(12,5) )");
const string ddl_pk_stock_price_history("alter table stock_price_history "
                                        "add constraint stock_price_hist_pk primary key(id)");
const string ddl_fk_stock_price_history("alter table stock_price_history "
                                        "add constraint stock_price_has_history foreign key(ticker) "
                                        "references stocks(ticker) on update cascade on delete restrict");
const string ddl_fk_brk_stock_price_history("alter table stock_price_history "
                                            "add constraint stock_price_have_broker foreign key(id_brokers) "
                                            "references brokers(id) on update cascade on delete restrict");

const string ddl_table_stock_dividend_history("create table stock_dividend_history ( "
                                              "id serial not null, "
                                              "ticker varchar(6) not null, "
                                              "id_brokers integer not null, "
                                              "happened timestamptz, "
                                              "amt numeric(12,5) )");
const string ddl_pk_stock_dividend_history("alter table stock_dividend_history "
                                           "add constraint stock_div_hist_pk primary key(id)");
const string ddl_fk_stock_dividend_history("alter table stock_dividend_history "
                                           "add constraint stock_div_has_history foreign key(ticker) "
                                           "references stocks(ticker) on update cascade on delete restrict");
const string ddl_fk_brk_stock_dividend_history("alter table stock_dividend_history "
                                               "add constraint stock_div_have_broker foreign key(id_brokers) "
                                               "references brokers(id) on update cascade on delete restrict");

const string ddl_table_calls("create table calls ( "
                             "id serial not null, "
                             "ticker varchar(6) not null, "
                             "id_brokers integer not null, "
                             "happened timestamptz, "
                             "expiry timestamptz, "
                             "qty integer, "
                             "price numeric(12,5) )");
const string ddl_pk_calls("alter table calls "
                          "add constraint calls_pk primary key(id)");
const string ddl_fk_calls("alter table calls "
                          "add constraint calls_have_stock foreign key(ticker) "
                          "references stocks(ticker) on update cascade on delete restrict");
const string ddl_fk_brk_calls("alter table calls "
                              "add constraint calls_have_broker foreign key(id_brokers) "
                              "references brokers(id) on update cascade on delete restrict");

const string ddl_table_calls_archive("create table calls_archive ( "
                                     "id serial not null, "
                                     "ticker varchar(6) not null, "
                                     "id_brokers integer not null, "
                                     "happened timestamptz, "
                                     "expiry timestamptz, "
                                     "qty integer, "
                                     "price numeric(12,5) )");
const string ddl_pk_calls_archive("alter table calls_archive "
                                  "add constraint calls_archive_pk primary key(id)");
const string ddl_fk_calls_archive("alter table calls_archive "
                                  "add constraint calls_arch_have_stock foreign key(ticker) "
                                  "references stocks(ticker) on update cascade on delete restrict");
const string ddl_fk_brk_calls_archive("alter table calls_archive "
                                      "add constraint calls_arch_have_broker foreign key(id_brokers) "
                                      "references brokers(id) on update cascade on delete restrict");

const string ddl_table_puts("create table puts ( "
                            "id serial not null, "
                            "ticker varchar(6) not null, "
                            "id_brokers integer not null, "
                            "happened timestamptz, "
                            "expiry timestamptz, "
                            "qty integer, "
                            "price numeric(12,5) )");
const string ddl_pk_puts("alter table puts "
                         "add constraint puts_pk primary key(id)");
const string ddl_fk_puts("alter table puts "
                         "add constraint puts_have_stock foreign key(ticker) "
                         "references stocks(ticker) on update cascade on delete restrict");
const string ddl_fk_brk_puts("alter table puts "
                             "add constraint puts_have_broker foreign key(id_brokers) "
                             "references brokers(id) on update cascade on delete restrict");

const string ddl_table_puts_archive("create table puts_archive ( "
                                    "id serial not null, "
                                    "ticker varchar(6) not null, "
                                    "id_brokers integer not null, "
                                    "happened timestamptz, "
                                    "expiry timestamptz, "
                                    "qty integer, "
                                    "price numeric(12,5) )");
const string ddl_pk_puts_archive("alter table puts_archive "
                                 "add constraint puts_archive_pk primary key(id)");
const string ddl_fk_puts_archive("alter table puts_archive "
                                 "add constraint puts_arch_have_stock foreign key(ticker) "
                                 "references stocks(ticker) on update cascade on delete restrict");
const string ddl_fk_brk_puts_archive("alter table puts_archive "
                                     "add constraint puts_arch_have_broker foreign key(id_brokers) "
                                     "references brokers(id) on update cascade on delete restrict");

const string default_stocks("insert into stocks(ticker, name, market) values "
                            "('AAPL', 'Apple Inc', 'Nasdaq'),"
                            "('GOOG', 'Alphabet Inc', 'Nasdaq'),"
                            "('AMZN', 'Amazon.com Inc', 'Nasdaq'),"
                            "('NVDA', 'NVIDIA Corporation', 'Nasdaq'),"
                            "('F', 'Ford Motor Company', 'New York Stock Exchange'),"
                            "('XOM', 'Exxon Mobil Corporation', 'New York Stock Exchange'),"
                            "('TSLA', 'Tesla Inc', 'Nasdaq'),"
                            "('BABA', 'Alibaba Group Holding Limited', 'New York Stock Exchange'),"
                            "('DOW', 'Dow Inc', 'New York Stock Exchange'),"
                            "('BHP', 'BHP Group Limited', 'New York Stock Exchange'),"
                            "('RIO', 'Rio Tinto Group', 'New York Stock Exchange') "
                            " on conflict do nothing");
const string default_brokers("insert into brokers(name, site) values "
                             "('IG','https://www.ig.com/au'),"
                             "('Webull','https://www.webull.com'),"
                             "('eToro','https://www.etoro.com/au/'),"
                             "('Tiger Brokers','https://www.itiger.com/au/'),"
                             "('Superhero','https://www.superhero.com.au/'),"
                             "('Selfwealth','https://www.selfwealth.com.au/'),"
                             "('CMC Invest','https://www.cmcinvest.com/en-gb'),"
                             "('AVATrade','https://www.avatrade.com.au/')");


} // data name space

#endif // SCPT_DATA_SETUP_H
