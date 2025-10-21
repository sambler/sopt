/*
 * data.h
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

#ifndef SCPT_DATA_H
#define SCPT_DATA_H

#include <pqxx/pqxx>

#include <iostream>
#include <format>


inline std::string boolString(bool v) {return v ? "True" : "False";}

namespace prefs
{

using namespace std;

extern const string vendor_short;
extern const string vendor_name;
extern const string app_name;
extern const string config_dir_name; // also use as app internal name

extern bool use_postgres;
extern string database_host;
extern string database_port;
extern string database_name;
extern string database_user;
extern string database_passwd;

void SaveSettings();
void ReadSettings();
void ShowSettings();

extern string active_broker;
extern string active_stock;


}


namespace data
{
using namespace std;

extern const int DBVERS;
extern const string NOPASS;

extern const vector<string> markets;

const string TICKER_NAME_SEP(" - ");

class Broker
{
public:
    Broker() : m_id(0), m_name(""), m_site("") {}
    Broker(int id, string name, string site) : m_id(id), m_name(name), m_site(site) {}

    int id() const {return m_id;}
    string name() const {return m_name;}
    string site() const {return m_site;}

private:
    int m_id;
    string m_name;
    string m_site;
};


class Banking
{
public:
    Banking() : m_id(0),
                m_broker(0),
                m_happened(""),
                m_credit(0.0),
                m_debit(0.0),
                m_desc("") {}
    Banking(int id,
            int broker,
            string happened,
            double credit,
            double debit,
            string desc) : m_id(id),
                           m_broker(broker),
                           m_happened(happened),
                           m_credit(credit),
                           m_debit(debit),
                           m_desc(desc) {}

    int id() const {return m_id;}
    int broker_id() const {return m_broker;}
    string happened() const {return m_happened;}
    double credit() const {return m_credit;}
    double debit() const {return m_debit;}
    string description() const {return m_desc;}

private:
    int m_id;
    int m_broker;
    string m_happened;
    double m_credit;
    double m_debit;
    string m_desc;
};


class Stock
{
public:
    Stock() : m_id(0), m_ticker(""), m_name(""), m_market("") {}
    Stock(int id, string ticker, string name, string market) : m_id(id), m_ticker(ticker), m_name(name), m_market(market) {}

    int id() const {return m_id;}
    string display() const {return m_ticker + TICKER_NAME_SEP + m_name;}
    string ticker() const {return m_ticker;}
    string name() const {return m_name;}
    string market() const {return m_market;}

    static string ticker_from_display(string disp) {
        size_t pos = disp.find(TICKER_NAME_SEP);
        return disp.substr(0, pos);
    }

private:
    int m_id;
    string m_ticker;
    string m_name;
    string m_market;
};


class Call
{
public:
    Call() : m_id(0),
             m_ticker(""),
             m_broker(0),
             m_broker_name(""),
             m_happened(""),
             m_expire(""),
             m_qty(0),
             m_price(0.0) {}
    Call(int id,
         string ticker,
         int broker,
         string broker_name,
         string happ,
         string exp,
         int qty,
         double price) : m_id(id),
                         m_ticker(ticker),
                         m_broker(broker),
                         m_broker_name(broker_name),
                         m_happened(happ),
                         m_expire(exp),
                         m_qty(qty),
                         m_price(price) {}

    int id() const {return m_id;}
    string ticker() const {return m_ticker;}
    int broker_id() const {return m_broker;}
    string broker_name() const {return m_broker_name;}
    string happened() const {return m_happened;}
    string expire() const {return m_expire;}
    int qty() const {return m_qty;}
    double price() const {return m_price;}

private:
    int m_id;
    string m_ticker;
    int m_broker;
    string m_broker_name;
    string m_happened;
    string m_expire;
    int m_qty;
    double m_price;
};


class Put
{
public:
    Put() : m_id(0),
            m_ticker(""),
            m_broker(0),
            m_broker_name(""),
            m_happened(""),
            m_expire(""),
            m_qty(0),
            m_price(0.0)  {}
    Put(int id,
        string ticker,
        int broker,
        string broker_name,
        string happ,
        string exp,
        int qty,
        double price) : m_id(id),
                        m_ticker(ticker),
                        m_broker(broker),
                        m_broker_name(broker_name),
                        m_happened(happ),
                        m_expire(exp),
                        m_qty(qty),
                        m_price(price)  {}

    int id() const {return m_id;}
    string ticker() const {return m_ticker;}
    int broker_id() const {return m_broker;}
    string broker_name() const {return m_broker_name;}
    string happened() const {return m_happened;}
    string expire() const {return m_expire;}
    int qty() const {return m_qty;}
    double price() const {return m_price;}

private:
    int m_id;
    string m_ticker;
    int m_broker;
    string m_broker_name;
    string m_happened;
    string m_expire;
    int m_qty;
    double m_price;
};


class DBConn
{
public:
    DBConn() : DBConn(prefs::database_user, prefs::database_passwd, prefs::database_name,
                      prefs::database_host, prefs::database_port) {}
    DBConn(string user, string pass,
           string dbname=prefs::database_name, string host=prefs::database_host,
           string port=prefs::database_port);
    ~DBConn();

    static void Setup(string user, string pass,
           string dbname, string host, string port);
    bool connect();

    pqxx::result query(string sql, pqxx::params qry_params=pqxx::params{});
    void start_transaction();
    void commit();
    void rollback();

    int get_db_version();

    // data manipulation
    bool insert_stock(Stock s);
    bool update_stock(Stock s);
    vector<Stock> get_stock_list();
    Stock get_stock(int id);

    bool insert_broker(Broker b);
    bool update_broker(Broker b);
    vector<Broker> get_broker_list();
    Broker get_broker(int id);

    bool insert_banking(Banking b);
    bool update_banking(Banking b);
    vector<Banking> get_banking_list(Broker b);
    double get_broker_balance(Broker b);

    bool insert_call(Call c);
    bool update_call(Call c);
    vector<Call> get_call_list();
    Call get_call(int id);

    bool insert_put(Put p);
    bool update_put(Put p);
    vector<Put> get_put_list();
    Put get_put(int id);

protected:
    pqxx::connection *m_pgdb = nullptr;
    pqxx::nontransaction *m_tx = nullptr;
    string m_conn_string;
    string connection_str(string user=prefs::database_user, string pass=prefs::database_passwd,
                          string db=prefs::database_name, string host=prefs::database_host,
                          string port=prefs::database_port);

};

const string ddl_get_dbvers{"select value from config where key = 'dbvers' " };

const string qry_broker_insert{"insert into brokers(name, site) values ($1, $2)"};
const string qry_broker_update{"update brokers set name=$1, site=$2 where id=$3"};
const string qry_broker_select_id{"select id, name, site from brokers where id=$1"};
const string qry_brokers_list_all{"select id, name, site from brokers order by name"};

const string qry_stock_insert{"insert into stocks(ticker, name, market) values ($1, $2, $3)"};
const string qry_stock_update{"update stocks set name=$1, market=$2, ticker=$3 where id=$4"};
const string qry_stock_select_id{"select id, ticker, name, market from stocks where id=$1"};
const string qry_stock_list_all{"select id, ticker, name, market from stocks order by ticker"};

const string qry_call_insert{"insert into calls(ticker, id_brokers, happened, expiry, qty, price) values ($1, $2, $3, $4, $5, $6)"};
const string qry_call_update{"update calls set "
                             "ticker=$1, "
                             "id_brokers=$2, "
                             "happened=$3, "
                             "expiry=$4, "
                             "qty=$5, "
                             "price=$6 "
                             "where id=$7"};
const string qry_call_select_id{"select id, ticker, id_brokers, (select name from brokers where id=id_brokers) as broker_name, "
                                "happened, expiry, qty, price from calls where id=$1"};
const string qry_call_list_all{"select id, ticker, id_brokers, (select name from brokers where id=id_brokers) as broker_name, "
                               "happened, expiry, qty, price from calls order by expiry"};
const string qry_call_list_broker{"select id, ticker, id_brokers, (select name from brokers where id=id_brokers) as broker_name, "
                                  "happened, expiry, qty, price from calls where id_brokers=$1 order by expiry"};

const string qry_put_insert{"insert into puts(ticker, id_brokers, happened, expiry, qty, price) values ($1, $2, $3, $4, $5, $6)"};
const string qry_put_update{"update puts set "
                            "ticker=$1, "
                            "id_brokers=$2, "
                            "happened=$3, "
                            "expiry=$4, "
                            "qty=$5, "
                            "price=$6 "
                            "where id=$7"};
const string qry_put_select_id{"select id, ticker, id_brokers, (select name from brokers where id=id_brokers) as broker_name, "
                               "happened, expiry, qty, price from puts where id=$1"};
const string qry_put_list_all{"select id, ticker, id_brokers, (select name from brokers where id=id_brokers) as broker_name, "
                              "happened, expiry, qty, price from puts order by expiry"};
const string qry_put_list_broker{"select id, ticker, id_brokers, (select name from brokers where id=id_brokers) as broker_name, "
                                 "happened, expiry, qty, price from puts where id_brokers=$1 order by expiry"};



}

namespace cache
{

using namespace data;

// cache known brokers
class BrokersCache
{
public:
    BrokersCache() {} // can't refresh here, needs to be done after app is running - do in window init

    void Refresh();

    int id(string name);
    string name(int id);
    string site(int id);
    string site(string name);

    Broker broker_from_list_index(int idx);
    Broker get_broker(int id);

    vector<Broker> brokers_list();

private:
    vector<Broker> m_cache_data;
};

extern BrokersCache CacheBrokers;

class StocksCache
{
public:
    StocksCache() {} // can't refresh here, needs to be done after app is running - do in window init

    void Refresh();

    int id(string ticker);
    string display(string ticker);
    string ticker(int id);
    string name(int id);
    string name(string ticker);
    string market(int id);
    string market(string ticker);

    vector<Stock> stock_list();

    Stock get_stock(int id);

private:
    vector<Stock> m_cache_data;
};

extern StocksCache CacheStocks;


}


#endif // SCPT_DATA_H
