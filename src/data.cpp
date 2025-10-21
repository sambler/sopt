/*
 * data.cpp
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

#include "data.h"

#include <wx/filename.h>
#include <wx/stdpaths.h>
#include <wx/textfile.h>

namespace prefs
{
using namespace std;

const string vendor_short{"SAmbler"};
const string vendor_name{"Shane Ambler"};
const string app_name{"Stock Calls and Puts Tracker"};

const string config_dir_name{"scpt"};
const string config_file_name{"scpt"};
const string config_ext{"conf"};
const string config_ext_backup{"conf.bak"};

bool use_postgres{true};
string database_host{"127.0.0.1"};
string database_port{"5432"};
#if DEBUGGING
string database_name{"scpt_data_test"};
#else
string database_name{"scpt_data"};
#endif
string database_user{"scpt"};
string database_passwd{"NOPASS"}; // TODO hold passwd safely??

string active_broker{"All"};
string active_stock{"All"};

wxFileName ConfigFile()
{
    wxFileName config_file(wxStandardPaths::Get().GetUserConfigDir(), "");
    config_file.AppendDir(config_dir_name);
#if DEBUGGING
    config_file.SetName(config_file_name + "_debug");
#else
    config_file.SetName(config_file_name);
#endif // DEBUGGING

    config_file.SetExt(config_ext);
    return config_file;
}

void SaveSettings()
{
    wxFileName c_path{ConfigFile()};
    wxTextFile c_file{c_path.GetFullPath()};
    bool renaming_file{false};

    if(c_path.FileExists()) {
        wxFileName old_c_file{c_path.GetFullPath()};
        old_c_file.SetExt(config_ext_backup);
        renaming_file = wxRenameFile(c_path.GetFullPath(), old_c_file.GetFullPath(), true);
        if(!renaming_file) {
            wxPrintf("Error renaming config file.\n");
        }
    }else if(!c_path.DirExists()) {
        c_path.Mkdir(wxS_DIR_DEFAULT, wxPATH_MKDIR_FULL);
    }
    c_file.Create();
    c_file.AddLine(wxString::Format("use_pg: %s", boolString(use_postgres)));
    c_file.AddLine(wxString::Format("host: %s", database_host));
    c_file.AddLine(wxString::Format("port: %s", database_port));
    c_file.AddLine(wxString::Format("name: %s", database_name));
    c_file.AddLine(wxString::Format("user: %s", database_user));
    c_file.AddLine(wxString::Format("broker: %s", active_broker));
    c_file.AddLine(wxString::Format("stock: %s", active_stock));
    c_file.Write();
}

void ReadSettings()
{
    wxFileName c_path{ConfigFile()};
    wxTextFile c_file{c_path.GetFullPath()};

    if(c_path.FileExists()) {
        c_file.Open();
        for(size_t l=0; l<c_file.GetLineCount(); l++) {
            wxString line = c_file.GetLine(l);
            string val;
            int p{0};
            p = line.Find(":");
            val = line.SubString(p+2, line.Length());
            if(line.starts_with("use_pg:")) {
                use_postgres = (val == "True")? true : false;
            }else if(line.starts_with("host:")) {
                database_host = val;
            }else if(line.starts_with("port:")) {
                database_port = val;
            }else if(line.starts_with("name:")) {
                database_name = val;
            }else if(line.starts_with("user:")) {
                database_user = val;
            }else if(line.starts_with("broker:")) {
                active_broker = val;
            }else if(line.starts_with("stock:")) {
                active_stock = val;
            }
        }
    }
}

void ShowSettings()
{
#if DEBUGGING
    cout << "Host: " << database_host << endl;
    cout << "Port: " << database_port << endl;
    cout << "Db: " << database_name << endl;
    cout << "User: " << database_user << endl;
    cout << "Passwd: " << database_passwd << endl;
    cout << "Broker: " << active_broker << endl;
    cout << "Stock: " << active_stock << endl;
#endif // DEBUGGING
}

} // prefs name space


namespace data
{
const int DBVERS = 1;
const string NOPASS{"NOPASS"};

// KEEP IN SYNC with pg market type definition in data_setup.h
const vector<string> markets{   "Nasdaq",
                                "New York Stock Exchange",
                                "London Stock Exchange",
                                "Australian Securities Exchange",
                                "Bombay Stock Exchange",
                                "Euronext",
                                "German Stock Exchange",
                                "Hong Kong Stock Exchange",
                                "Korea Exchange",
                                "National Stock Exchange",
                                "SIX Swiss Exchange",
                                "Saudi Exchange",
                                "Shanghai Stock Exchange",
                                "Shenzhen Stock Exchange",
                                "Taiwan Stock Exchange",
                                "Tehran Stock Exchange",
                                "Tokyo Stock Exchange",
                                "Toronto Stock Exchange"};

void DBConn::Setup(string user, string pass, string dbname, string host, string port)
{
    prefs::database_user = user;
    prefs::database_passwd = pass;
    prefs::database_name = dbname;
    prefs::database_host = host;
    prefs::database_port = port;
}

DBConn::DBConn(string user, string pass, string db, string host, string port)
{
    try {
        m_pgdb = new pqxx::connection(connection_str(user, pass, db, host, port));
        m_tx = new pqxx::nontransaction(*m_pgdb);
    } catch(pqxx::failure& e) {
        cerr << "Construct failure!!" << endl;
        cerr << e.what() << endl;
#if DEBUGGING
    } catch(const exception& e) {
        cerr << "Odd construct exception!!" << endl;
        cerr << e.what() << endl;
#endif // DEBUGGING
        return; // so we don't set values from error
    }
    // store connection settings used so they can be saved
    prefs::use_postgres = true;
    prefs::database_host = host;
    prefs::database_port = port;
    prefs::database_name = db;
    prefs::database_user = user;
    prefs::database_passwd = pass;
}

string DBConn::connection_str(string user, string pass, string db, string host, string port)
{
//#if DEBUGGING
//    cout << "build conn str-- user: " << user << " pass: " << pass;
//    cout << " db: " << db << " host: " << host << " port: " << port << endl;
//#endif // DEBUGGING
    if (pass.compare(NOPASS) == 0) {
        // not specifying password, will get pass from .pgpass
        m_conn_string = format("dbname={} user={} hostaddr={} port={} application_name='{}'", db, user, host, port, prefs::app_name);
    } else {
        m_conn_string = format("dbname={} user={} password={} hostaddr={} port={} application_name='{}'", db, user, pass, host, port, prefs::app_name);
    }
    return m_conn_string;
}

DBConn::~DBConn()
{
    if(m_tx) {
        rollback();
        delete m_tx;
    }
    if(m_pgdb) {
        m_pgdb->close();
        delete m_pgdb;
    }
}

bool DBConn::connect()
{
    bool valid = false;
    try {
        m_pgdb = new pqxx::connection(m_conn_string);
        if (m_pgdb->is_open()) {
                valid = true;
//#if DEBUGGING
//            cout << "Connection made" << endl;
//        } else {
//            cout << "Cannot connect" << endl;
//#endif // DEBUGGING
        }
    } catch(pqxx::failure& e) {
        cerr << "Connection failure!!" << endl;
        cerr << e.what() << endl;
#if DEBUGGING
    } catch(const exception& e) {
        cerr << "Odd connect exception!!" << endl;
        cerr << e.what() << endl;
#endif // DEBUGGING
    }
    return valid;
}

pqxx::result DBConn::query(string sql, pqxx::params qry_params)
{
    pqxx::result res;
    try {
        if (m_pgdb == nullptr) {
            if (!connect()) {
                return res;
            }
        } else if (!m_pgdb->is_open()) {
            return res;
        }
    } catch(pqxx::failure& e) {
#if DEBUGGING
        cerr << "Query failed: " << endl;
        cerr << e.what() << endl;
#endif // DEBUGGING
        throw(e);
#if DEBUGGING
    } catch(const std::exception& e) {
        cerr << "Odd connection Error: " << endl;
        cerr << e.what() << endl;
        throw(e);
#endif // DEBUGGING
    }
    if(m_pgdb->is_open()) {
        try {
            //run qry
            res = m_tx->exec(sql, qry_params);
        } catch(pqxx::failure& e) {
#if DEBUGGING
            cerr << "Query failed: " << endl;
            cerr << e.what() << endl;
#endif // DEBUGGING
            throw(e);
#if DEBUGGING
        } catch(const std::exception& e) {
            cerr << "Odd Query Error: " << endl;
            cerr << e.what() << endl;
            throw(e);
#endif // DEBUGGING
        }
    }
    return res;
}

void DBConn::start_transaction()
{
    if(!m_tx) {
        m_tx = new pqxx::nontransaction(*m_pgdb);
    }else{
        m_tx->exec("begin;");
    }
}

void DBConn::rollback()
{
    if(!m_tx) {
        m_tx = new pqxx::nontransaction(*m_pgdb);
    }else{
        m_tx->exec("rollback");
    }
}

void DBConn::commit()
{
    if(!m_tx) {
        m_tx = new pqxx::nontransaction(*m_pgdb);
    }else{
        m_tx->exec("commit");
    }
}

const string ddl_get_dbvers{"select value from config where key = 'dbvers' " };

int DBConn::get_db_version()
{
    return query(ddl_get_dbvers).at(0,0).as<int>();
}

const string qry_stock_insert{"insert into stocks(ticker, name, market) values ($1, $2, $3)"};

bool DBConn::insert_stock(Stock s)
{
    try {
        pqxx::result res = query(qry_stock_insert, pqxx::params{s.ticker(), s.name(), s.market()});
        commit();
    }catch(pqxx::failure& e) {
        return false;
    }catch(const std::exception& e) {
        return false;
    }
    return true;
}

const string qry_stock_update{"update stocks set name=$1, market=$2, ticker=$3 where id=$4"};

bool DBConn::update_stock(Stock s)
{
    try {
        pqxx::result res = query(qry_stock_update, pqxx::params{s.name(), s.market(), s.ticker(), s.id()});
        commit();
    }catch(pqxx::failure& e) {
        return false;
    }catch(const std::exception& e) {
        return false;
    }
    return true;
}

const string qry_stock_list_all{"select id, ticker, name, market from stocks order by ticker"};

vector<Stock> DBConn::get_stock_list()
{
    vector<Stock> stock_list;
    try {
        pqxx::result res = query(qry_stock_list_all);
        for(auto r : res) {
            int id{0};
            if(!r["id"].is_null()) {
                id = r["id"].as<int>();
            }
            string ticker{""};
            if(!r["ticker"].is_null()) {
                ticker = r["ticker"].as<string>();
            }
            string name{""};
            if(!r["name"].is_null()) {
                name = r["name"].as<string>();
            }
            string market{""};
            if(!r["market"].is_null()) {
                market = r["market"].as<string>();
            }
            Stock s{id, ticker, name, market};
            stock_list.push_back(s);
        }
    }catch(pqxx::failure& e){
#if DEBUGGING
        cerr << "err running query: " << qry_stock_list_all << endl;
        cerr << e.what() << endl;
#endif // DEBUGGING
    }catch(std::exception& e) {
        cerr << e.what() << endl;
    }
    return  stock_list;
}

const string qry_stock_select_id{"select id, ticker, name, market from stocks where id=$1"};

Stock DBConn::get_stock(int id)
{
    try {
        pqxx::result res = query(qry_stock_select_id, pqxx::params{id});
        int id{0};
        if(!res[0]["id"].is_null()) {
            id = res[0]["id"].as<int>();
        }
        string ticker{""};
        if(!res[0]["ticker"].is_null()) {
            ticker = res[0]["ticker"].as<string>();
        }
        string name{""};
        if(!res[0]["name"].is_null()) {
            name = res[0]["name"].as<string>();
        }
        string market{""};
        if(!res[0]["market"].is_null()) {
            market = res[0]["market"].as<string>();
        }
        Stock s{id, ticker, name, market};
        return s;
    }catch(pqxx::failure& e){
#if DEBUGGING
        cerr << "err running query: " << qry_stock_select_id << endl;
        cerr << e.what() << endl;
#endif // DEBUGGING
    }catch(std::exception& e) {
        cerr << e.what() << endl;
    }
    return  Stock();
}

const string qry_broker_insert{"insert into brokers(name, site) values ($1, $2)"};

bool DBConn::insert_broker(Broker b)
{
    try {
        pqxx::result res = query(qry_broker_insert, pqxx::params{b.name(), b.site()});
        commit();
    }catch(pqxx::failure& e) {
        return false;
    }catch(const std::exception& e) {
        return false;
    }
    return true;
}

const string qry_broker_update{"update brokers set name=$1, site=$2 where id=$3"};

bool DBConn::update_broker(Broker b)
{
    try {
        if(b.id()) {
            pqxx::result res = query(qry_broker_update, pqxx::params{b.name(), b.site(), b.id()});
            commit();
        }else{
            return insert_broker(b);
        }
    }catch(pqxx::failure& e) {
        return false;
    }catch(const std::exception& e) {
        return false;
    }
    return true;
}

const string qry_brokers_list_all{"select id, name, site from brokers order by name"};

vector<Broker> DBConn::get_broker_list()
{
    vector<Broker> broker_list;
    try {
        pqxx::result res = query(qry_brokers_list_all);
        for(auto r : res) {
            int id{0};
            if(!r["id"].is_null()) {
                id = r["id"].as<int>();
            }
            string name{""};
            if(!r["name"].is_null()) {
                name = r["name"].as<string>();
            }
            string site{""};
            if(!r["site"].is_null()) {
                site = r["site"].as<string>();
            }
            Broker b{id, name, site};
            broker_list.push_back(b);
        }
    }catch(pqxx::failure& e){
#if DEBUGGING
        cerr << "err running query: " << qry_brokers_list_all << endl;
        cerr << e.what() << endl;
#endif // DEBUGGING
    }catch(std::exception& e) {
        cerr << e.what() << endl;
    }
    return  broker_list;
}

const string qry_broker_select_id{"select id, name, site from brokers where id=$1"};

Broker DBConn::get_broker(int id)
{
    try {
        pqxx::result res = query(qry_broker_select_id, pqxx::params{id});
        int id{0};
        if(!res[0]["id"].is_null()) {
            id = res[0]["id"].as<int>();
        }
        string name{""};
        if(!res[0]["name"].is_null()) {
            name = res[0]["name"].as<string>();
        }
        string site{""};
        if(!res[0]["site"].is_null()) {
            site = res[0]["site"].as<string>();
        }
        Broker b{id, name, site};
        return b;
    }catch(pqxx::failure& e){
#if DEBUGGING
        cerr << "err running query: " << qry_broker_select_id << endl;
        cerr << e.what() << endl;
#endif // DEBUGGING
    }catch(std::exception& e) {
        cerr << e.what() << endl;
    }
    return Broker();
}

const string qry_banking_insert("insert into banking(id_brokers, happened, credit, debit, description) values "
                                "($1, $2, $3, $4, $5)");

bool DBConn::insert_banking(Banking b)
{
    try {
        pqxx::result res = query(qry_banking_insert, pqxx::params{b.broker_id(), b.happened(), b.credit(), b.debit(), b.description()});
        commit();
    }catch(pqxx::failure& e) {
        return false;
    }catch(const std::exception& e) {
        return false;
    }
    return true;
}

const string qry_banking_update("update banking set "
                                "id_brokers=$1, "
                                "happened=$2, "
                                "credit=$3, "
                                "debit=$4, "
                                "description=$5 "
                                "where id=$6");

bool DBConn::update_banking(Banking b)
{
    try {
        if(b.id()) {
            pqxx::result res = query(qry_banking_update, pqxx::params{b.broker_id(), b.happened(), b.credit(), b.debit(), b.description(), b.id()});
            commit();
        }else{
            return insert_banking(b);
        }
    }catch(pqxx::failure& e) {
        return false;
    }catch(const std::exception& e) {
        return false;
    }
    return true;
}

const string qry_banking_list_broker("select id, id_brokers, happened, credit, debit, description "
                                     "from banking "
                                     "where id_brokers=$1 "
                                     "order by happened desc");

vector<Banking> DBConn::get_banking_list(Broker b)
{
    vector<Banking> banking_list;
    try {
        pqxx::result res = query(qry_banking_list_broker, pqxx::params{b.id()});
        for(auto r : res) {
            int id{0};
            if(!r["id"].is_null()) {
                id = r["id"].as<int>();
            }
            int id_brokers{0};
            if(!r["id_brokers"].is_null()) {
                id_brokers = r["id_brokers"].as<int>();
            }
            string happened{""};
            if(!r["happened"].is_null()) {
                happened = r["happened"].as<string>();
            }
            double credit{0};
            if(!r["credit"].is_null()) {
                credit = r["credit"].as<double>();
            }
            double debit{0};
            if(!r["debit"].is_null()) {
                debit = r["debit"].as<double>();
            }
            string desc{""};
            if(!r["description"].is_null()) {
                desc = r["description"].as<string>();
            }
            Banking b{id, id_brokers, happened, credit, debit, desc};
            banking_list.push_back(b);
        }
    }catch(pqxx::failure& e){
#if DEBUGGING
        cerr << "err running query: " << qry_banking_list_broker << endl;
        cerr << e.what() << endl;
#endif // DEBUGGING
    }catch(std::exception& e) {
        cerr << e.what() << endl;
    }
    return  banking_list;
}

const string qry_broker_balance("select (sum(credit) - sum(debit)) as balance "
                                "from banking "
                                "where id_brokers=$1");

double DBConn::get_broker_balance(Broker b)
{
    try {
        pqxx::result res = query(qry_broker_balance, pqxx::params{b.id()});
        if(!res[0][0].is_null()) {
            return res[0][0].as<double>();
        }
    }catch(pqxx::failure& e) {
        return 0.0;
    }catch(const std::exception& e) {
        return 0.0;
    }
    return 0.0;
}

const string qry_call_insert{"insert into calls(ticker, id_brokers, happened, expiry, qty, price) values ($1, $2, $3, $4, $5, $6)"};

bool DBConn::insert_call(Call c)
{
    try {
        pqxx::result res = query(qry_call_insert, pqxx::params{ c.ticker(),
                                                                c.broker_id(),
                                                                c.happened(),
                                                                c.expire(),
                                                                c.qty(),
                                                                c.price()});
        commit();
    }catch(pqxx::failure& e) {
        return false;
    }catch(const std::exception& e) {
        return false;
    }
    return true;
}

const string qry_call_update{"update calls set "
                             "ticker=$1, "
                             "id_brokers=$2, "
                             "happened=$3, "
                             "expiry=$4, "
                             "qty=$5, "
                             "price=$6 "
                             "where id=$7"};

bool DBConn::update_call(Call c)
{
    try {
        if(c.id()) {
            pqxx::result res = query(qry_call_update, pqxx::params{ c.ticker(),
                                                                    c.broker_id(),
                                                                    c.happened(),
                                                                    c.expire(),
                                                                    c.qty(),
                                                                    c.price(),
                                                                    c.id()});
            commit();
        }else{
            return insert_call(c);
        }
    }catch(pqxx::failure& e) {
        return false;
    }catch(const std::exception& e) {
        return false;
    }
    return true;
}

const string qry_call_list_all{"select id, ticker, id_brokers, "
                               "happened, expiry, qty, price from calls order by expiry"};

vector<Call> DBConn::get_call_list()
{
    vector<Call> call_list;
    try {
        pqxx::result res = query(qry_call_list_all);
        for(auto r : res) {
            int id{0};
            if(!r["id"].is_null()) {
                id = r["id"].as<int>();
            }
            string ticker{""};
            if(!r["ticker"].is_null()) {
                ticker = r["ticker"].as<string>();
            }
            int bid{0};
            if(!r["id_brokers"].is_null()) {
                bid = r["id_brokers"].as<int>();
            }
            string happ{""};
            if(!r["happened"].is_null()) {
                happ = r["happened"].as<string>();
            }
            string exp{""};
            if(!r["expiry"].is_null()) {
                exp = r["expiry"].as<string>();
            }
            int qty{0};
            if(!r["qty"].is_null()) {
                qty = r["qty"].as<int>();
            }
            double price{0.0};
            if(!r["price"].is_null()) {
                price = r["price"].as<double>();
            }
            Call c{id, ticker, bid, happ, exp, qty, price};
            call_list.push_back(c);
        }
    }catch(pqxx::failure& e){
#if DEBUGGING
        cerr << "err running query: " << qry_call_list_all << endl;
        cerr << e.what() << endl;
#endif // DEBUGGING
    }catch(std::exception& e) {
        cerr << e.what() << endl;
    }
    return  call_list;
}

const string qry_call_list_broker{"select id, ticker, id_brokers, "
                                  "happened, expiry, qty, price from calls where id_brokers=$1 order by expiry"};

const string qry_call_select_id{"select id, ticker, id_brokers, "
                                "happened, expiry, qty, price from calls where id=$1"};

Call DBConn::get_call(int id)
{
    try {
        pqxx::result res = query(qry_call_select_id, pqxx::params{id});
        int id{0};
        if(!res[0]["id"].is_null()) {
            id = res[0]["id"].as<int>();
        }
        string ticker{""};
        if(!res[0]["ticker"].is_null()) {
            ticker = res[0]["ticker"].as<string>();
        }
        int bid{0};
        if(!res[0]["id_brokers"].is_null()) {
            bid = res[0]["id_brokers"].as<int>();
        }
        string happ{""};
        if(!res[0]["happened"].is_null()) {
            happ = res[0]["happened"].as<string>();
        }
        string exp{""};
        if(!res[0]["expiry"].is_null()) {
            exp = res[0]["expiry"].as<string>();
        }
        int qty{0};
        if(!res[0]["qty"].is_null()) {
            qty = res[0]["qty"].as<int>();
        }
        double price{0.0};
        if(!res[0]["price"].is_null()) {
            price = res[0]["price"].as<double>();
        }
        Call c{id, ticker, bid, happ, exp, qty, price};
        return c;
    }catch(pqxx::failure& e){
#if DEBUGGING
        cerr << "err running query: " << qry_call_select_id << endl;
        cerr << e.what() << endl;
#endif // DEBUGGING
    }catch(std::exception& e) {
        cerr << e.what() << endl;
    }
    return  Call();
}

const string qry_put_insert{"insert into puts(ticker, id_brokers, happened, expiry, qty, price) values ($1, $2, $3, $4, $5, $6)"};

bool DBConn::insert_put(Put p)
{
    try {
        pqxx::result res = query(qry_put_insert, pqxx::params{  p.ticker(),
                                                                p.broker_id(),
                                                                p.happened(),
                                                                p.expire(),
                                                                p.qty(),
                                                                p.price()});
        commit();
    }catch(pqxx::failure& e) {
        return false;
    }catch(const std::exception& e) {
        return false;
    }
    return true;
}

const string qry_put_update{"update puts set "
                            "ticker=$1, "
                            "id_brokers=$2, "
                            "happened=$3, "
                            "expiry=$4, "
                            "qty=$5, "
                            "price=$6 "
                            "where id=$7"};

bool DBConn::update_put(Put p)
{
    try {
        if(p.id()) {
            pqxx::result res = query(qry_put_update, pqxx::params{ p.ticker(),
                                                                   p.broker_id(),
                                                                   p.happened(),
                                                                   p.expire(),
                                                                   p.qty(),
                                                                   p.price(),
                                                                   p.id()});
            commit();
        }else{
            return insert_put(p);
        }
    }catch(pqxx::failure& e) {
        return false;
    }catch(const std::exception& e) {
        return false;
    }
    return true;
}

const string qry_put_list_all{"select id, ticker, id_brokers, "
                              "happened, expiry, qty, price from puts order by expiry"};

vector<Put> DBConn::get_put_list()
{
    vector<Put> put_list;
    try {
        pqxx::result res = query(qry_put_list_all);
        for(auto r : res) {
            int id{0};
            if(!r["id"].is_null()) {
                id = r["id"].as<int>();
            }
            string ticker{""};
            if(!r["ticker"].is_null()) {
                ticker = r["ticker"].as<string>();
            }
            int bid{0};
            if(!r["id_brokers"].is_null()) {
                bid = r["id_brokers"].as<int>();
            }
            string happ{""};
            if(!r["happened"].is_null()) {
                happ = r["happened"].as<string>();
            }
            string exp{""};
            if(!r["expiry"].is_null()) {
                exp = r["expiry"].as<string>();
            }
            int qty{0};
            if(!r["qty"].is_null()) {
                qty = r["qty"].as<int>();
            }
            double price{0.0};
            if(!r["price"].is_null()) {
                price = r["price"].as<double>();
            }
            Put p{id, ticker, bid, happ, exp, qty, price};
            put_list.push_back(p);
        }
    }catch(pqxx::failure& e){
#if DEBUGGING
        cerr << "err running query: " << qry_put_list_all << endl;
        cerr << e.what() << endl;
#endif // DEBUGGING
    }catch(std::exception& e) {
        cerr << e.what() << endl;
    }
    return  put_list;
}

const string qry_put_list_broker{"select id, ticker, id_brokers, "
                                 "happened, expiry, qty, price from puts where id_brokers=$1 order by expiry"};

const string qry_put_select_id{"select id, ticker, id_brokers, "
                               "happened, expiry, qty, price from puts where id=$1"};

Put DBConn::get_put(int id)
{
    try {
        pqxx::result res = query(qry_put_select_id, pqxx::params{id});
        int id{0};
        if(!res[0]["id"].is_null()) {
            id = res[0]["id"].as<int>();
        }
        string ticker{""};
        if(!res[0]["ticker"].is_null()) {
            ticker = res[0]["ticker"].as<string>();
        }
        int bid{0};
        if(!res[0]["id_brokers"].is_null()) {
            bid = res[0]["id_brokers"].as<int>();
        }
        string happ{""};
        if(!res[0]["happened"].is_null()) {
            happ = res[0]["happened"].as<string>();
        }
        string exp{""};
        if(!res[0]["expiry"].is_null()) {
            exp = res[0]["expiry"].as<string>();
        }
        int qty{0};
        if(!res[0]["qty"].is_null()) {
            qty = res[0]["qty"].as<int>();
        }
        double price{0.0};
        if(!res[0]["price"].is_null()) {
            price = res[0]["price"].as<double>();
        }
        Put p{id, ticker, bid, happ, exp, qty, price};
        return p;
    }catch(pqxx::failure& e){
#if DEBUGGING
        cerr << "err running query: " << qry_put_select_id << endl;
        cerr << e.what() << endl;
#endif // DEBUGGING
    }catch(std::exception& e) {
        cerr << e.what() << endl;
    }
    return  Put();
}


} // data name space

namespace cache
{

BrokersCache CacheBrokers;

void BrokersCache::Refresh()
{
    DBConn db;
    m_cache_data.clear();
    m_cache_data = db.get_broker_list();
}

int BrokersCache::id(string name)
{
    for(Broker b : m_cache_data) {
        if(b.name() == name) {
            return b.id();
        }
    }
    return 0;
}

string BrokersCache::name(int id)
{
    for(Broker b : m_cache_data) {
        if(b.id() == id) {
            return b.name();
        }
    }
    return "";
}

string BrokersCache::site(int id)
{
    for(Broker b : m_cache_data) {
        if(b.id() == id) {
            return b.site();
        }
    }
    return "";
}

string BrokersCache::site(string name)
{
    for(Broker b : m_cache_data) {
        if(b.name() == name) {
            return b.site();
        }
    }
    return "";
}

Broker BrokersCache::broker_from_list_index(int idx)
{
    return m_cache_data[idx];
}

vector<Broker> BrokersCache::brokers_list()
{
    return m_cache_data;
}

Broker BrokersCache::get_broker(int id)
{
    for(Broker b : m_cache_data) {
        if(b.id() == id) {
            return b;
        }
    }
    return Broker(0, "", "");
}

StocksCache CacheStocks;



void StocksCache::Refresh()
{
    DBConn db;
    m_cache_data.clear();
    m_cache_data = db.get_stock_list();
}

int StocksCache::id(string ticker)
{
    for(Stock s : m_cache_data) {
        if(s.ticker() == ticker) {
            return s.id();
        }
    }
    return 0;
}

string StocksCache::display(string ticker)
{
    return ticker + TICKER_NAME_SEP + name(ticker);
}

string StocksCache::ticker(int id)
{
    for(Stock s : m_cache_data) {
        if(s.id() == id) {
            return s.ticker();
        }
    }
    return "";
}

string StocksCache::name(int id)
{
    for(Stock s : m_cache_data) {
        if(s.id() == id) {
            return s.name();
        }
    }
    return "";
}

string StocksCache::name(string ticker)
{
    for(Stock s : m_cache_data) {
        if(s.ticker() == ticker) {
            return s.name();
        }
    }
    return "";
}

string StocksCache::market(int id)
{
    for(Stock s : m_cache_data) {
        if(s.id() == id) {
            return s.market();
        }
    }
    return "";
}

string StocksCache::market(string ticker)
{
    for(Stock s : m_cache_data) {
        if(s.ticker() == ticker) {
            return s.market();
        }
    }
    return "";
}

vector<Stock> StocksCache::stock_list()
{
    return m_cache_data;
}

Stock StocksCache::get_stock(int id)
{
    for(Stock s : m_cache_data) {
        if(s.id() == id) {
            return s;
        }
    }
    return Stock(0, "", "", "");
}


} // cache name space
