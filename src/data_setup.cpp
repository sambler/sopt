/*
 * data_setup.cpp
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

#include "data_setup.h"

namespace data {

const string db_for_creation{"postgres"};
const string db_comment{"Data storage for stock call and put tracker"};

string db_owner{"scpt"};
string db_owner_psswd{""};

DBConnSetup::DBConnSetup(string user, string pass,
                         string dbname, string host, string port)
                         : DBConn(user, pass, dbname, host, port)
{
}

DBConnSetup::~DBConnSetup()
{
}

bool DBConnSetup::setup_data_structure()
{
    bool setup{false};
    if(!connect()) {
        cerr << "Failed to connect" << endl;
        return setup;
    }
    // query if db setup
    pqxx::result res = query(ddl_check_structure_exists);
    if (res.affected_rows() != 1) {
#if DEBUGGING
        cout << "DB not setup, creating stucture..." << endl;
#endif // DEBUGGING
        // no db setup - create all
        start_transaction();
        if (!create_table_config()) {
            cerr << "Failed creating config table!" << endl;
            return setup;
        }
        if (!create_functions()) {
            cerr << "Failed creating functions!" << endl;
            return setup;
        }
        if (!create_table_stocks()) {
            cerr << "Failed creating stocks table!" << endl;
            return setup;
        }
        if (!create_table_banking()) {
            cerr << "Failed creating banking table!" << endl;
        }
        if (!create_table_brokers()) {
            cerr << "Failed creating brokers table!" << endl;
            return setup;
        }
        if (!create_table_stock_price_history()) {
            cerr << "Failed creating stock price history table!" << endl;
            return setup;
        }
        if (!create_table_stock_dividend_history()) {
            cerr << "Failed creating stock dividend history table!" << endl;
            return setup;
        }
        if (!create_table_stock_activity()) {
            cerr << "Failed creating stock activity table!" << endl;
            return setup;
        }
        if (!create_table_calls()) {
            cerr << "Failed creating calls table!" << endl;
            return setup;
        }
        if (!create_table_calls_archive()) {
            cerr << "Failed creating calls archive table!" << endl;
            return setup;
        }
        if (!create_table_puts()) {
            cerr << "Failed creating puts table!" << endl;
            return setup;
        }
        if (!create_table_puts_archive()) {
            cerr << "Failed creating puts archive table!" << endl;
            return setup;
        }
        string qry_access{ddl_grant_access + db_owner};
        query(qry_access);
        qry_access = ddl_grant_access_seq + db_owner;
        query(qry_access);
        qry_access = ddl_revoke_delete + db_owner;
        query(qry_access);
        create_default_data();
        query(ddl_set_dbvers, pqxx::params{DBVERS});
        commit();
        setup = true;
    } else if (res.at(0,0).c_str() == ddl_check_expected) {
#if DEBUGGING
        cout << "Checking DB version" << endl;
#endif // DEBUGGING
        int dbv = get_db_version();
        // adjust DBVERS in data.h
        if (dbv != DBVERS) {
            if (dbv == 1) {
                // update to v2
//                cout << "Updating DB to v2" << endl;
//                start_transaction();
//                try {
//                    //query(ddl_change_xxx);
//                    query(ddl_set_dbvers, {2,});
//                    commit();
//                    setup = true;
//                }catch(pqxx::failure& e) {
//                    // query shows error
//                    // we just want to get to return no success
//                }
            }
//            dbv = get_db_version();
//            if (dbv == 2) {
//                // update to v3
//                cout << "Updating DB to v3" << endl;
//                start_transaction();
//                try {
//                    query(ddl_set_dbvers, {3,});
//                    commit();
//                    setup = true;
//                }catch(pqxx::failure& e) {
//                    // query shows error
//                    // we just want to get to return no success
//                    setup = false;
//                }
//            }
        }
        // check default stocks exist
        create_default_data();
#if DEBUGGING
        cout << "DB appears setup" << endl;
#endif // DEBUGGING
        setup = true;
    }

    return setup;
}

#if DEBUGGING
bool DBConnSetup::cleanout_test_structure()
{
    bool success = false;
    try {
        cout << "Clearing DB stucture..." << endl;

        start_transaction();
        query("drop table calls_archive");
        query("drop table calls");
        query("drop table puts_archive");
        query("drop table puts");
        query("drop table stock_activity");
        query("drop table stock_price_history");
        query("drop table stock_dividend_history");
        query("drop table brokers");
        query("drop table stocks");
        query("drop type market");
        query("drop table config");
        commit();
        success = true;
    }catch(pqxx::failure& e) {
    }

    return success;
}
#endif

bool DBConnSetup::create_database(string dbname)
{
    bool setup{false};
    if(!connect()) {
        cerr << "Failed to connect" << endl;
        return setup;
    }
    pqxx::result res = query(ddl_check_db_exists, pqxx::params{dbname});
    if (res.affected_rows() != 1) {
#if DEBUGGING
        cout << "DB doesn't exist, creating database..." << endl;
#endif // DEBUGGING
        // create DB
        try {
            // we can't use params in ddl so build ddl queries here
            string qry_role_exists{"select rolname from pg_roles where rolname='" + db_owner +"'"};
            pqxx::result res = query(qry_role_exists);
            if(res[0][0].is_null() || (res[0][0].as<string>() == "")) {
                string qry_create_role{ "create role " + db_owner + " with login "
                                        "nosuperuser "
                                        "nocreatedb "
                                        "nocreaterole "
                                        "inherit "
                                        "noreplication "
                                        "connection limit -1 "
                                        "password '"+ db_owner_psswd +"'" };
                query(qry_create_role);
            }
            string qry_create{  "create database " + dbname + " with owner='" + db_owner +
                                "' encoding='UTF-8' "
                                "lc_collate='C' "
                                "lc_ctype='en_AU.UTF-8' "
                                "tablespace=pg_default "
                                "connection_limit=-1"};
            query(qry_create);
            string qry_comment{"comment on database "+ dbname +" is '" + db_comment + "'"};
            query(qry_comment);
            delete m_pgdb;
            m_pgdb = nullptr;
            delete m_tx;
            m_tx = nullptr;
            setup = true;
        }catch(pqxx::failure& e) {
            // query shows error
            // we just want to get to return no success
#ifdef DEBUGGING
            cerr << "Failed creating Database!" << endl;
#endif // DEBUGGING
        }catch(pqxx::conversion_error& e) {
            cerr << "except: " << e.what() << endl;
        }
    }else{
        // DB exists
        setup = true;
    }

    return setup;
}

bool DBConnSetup::create_table_config()
{
    bool success = false;
    try {
        query(ddl_table_config);
        query(ddl_start_vers);
        success = true;
    } catch(pqxx::failure& e) {
        // query shows error
        // we just want to get to return no success
    }

    return success;
}

bool DBConnSetup::create_functions()
{
    bool success = false;
    try {
        // also include type definitions
        query(ddl_type_market);
        success = true;
    } catch(pqxx::failure& e) {
        // query shows error
        // we just want to get to return no success
    }

    return success;
}

bool DBConnSetup::create_table_stocks()
{
    bool success = false;
    try {
        query(ddl_table_stocks);
        query(ddl_pk_stocks);
        success = true;
    } catch(pqxx::failure& e) {
        // query shows error
        // we just want to get to return no success
    }

    return success;
}

bool DBConnSetup::create_table_brokers()
{
    bool success = false;
    try {
        query(ddl_table_brokers);
        query(ddl_pk_brokers);
        success = true;
    } catch(pqxx::failure& e) {
        // query shows error
        // we just want to get to return no success
    }

    return success;
}

const string ddl_table_banking("create table banking(id serial, "
                               "id_brokers integer, "
                               "happened timestamptz default now(), "
                               "credit numeric(16,4), "
                               "debit numeric(16,4), "
                               "description text )");
const string ddl_pk_banking("alter table banking "
                            "add constraint banking_pk primary key(id)");
const string ddl_fk_brk_banking("alter table banking "
                                "add constraint banking_has_broker foreign key(id_brokers) "
                                "references brokers(id) on update cascade on delete restrict");

bool DBConnSetup::create_table_banking()
{
    bool success = false;
    try {
        query(ddl_table_banking);
        query(ddl_pk_banking);
        query(ddl_fk_brk_banking);
        success = true;
    } catch(pqxx::failure& e) {
        // query shows error
        // we just want to get to return no success
    }

    return success;
}

bool DBConnSetup::create_table_stock_price_history()
{
    bool success = false;
    try {
        query(ddl_table_stock_price_history);
        query(ddl_pk_stock_price_history);
        query(ddl_fk_stock_price_history);
        success = true;
    } catch(pqxx::failure& e) {
        // query shows error
        // we just want to get to return no success
    }

    return success;
}

bool DBConnSetup::create_table_stock_dividend_history()
{
    bool success = false;
    try {
        query(ddl_table_stock_dividend_history);
        query(ddl_pk_stock_dividend_history);
        query(ddl_fk_stock_dividend_history);
        success = true;
    } catch(pqxx::failure& e) {
        // query shows error
        // we just want to get to return no success
    }

    return success;
}

bool DBConnSetup::create_table_stock_activity()
{
    bool success = false;
    try {
        query(ddl_table_stock_activity);
        query(ddl_pk_stock_activity);
        query(ddl_fk_stock_activity);
        query(ddl_fk_brk_stock_activity);
        success = true;
    } catch(pqxx::failure& e) {
        // query shows error
        // we just want to get to return no success
    }

    return success;
}

bool DBConnSetup::create_table_calls()
{
    bool success = false;
    try {
        query(ddl_table_calls);
        query(ddl_pk_calls);
        query(ddl_fk_calls);
        query(ddl_fk_brk_calls);
        success = true;
    } catch(pqxx::failure& e) {
        // query shows error
        // we just want to get to return no success
    }

    return success;
}

bool DBConnSetup::create_table_calls_archive()
{
    bool success = false;
    try {
        query(ddl_table_calls_archive);
        query(ddl_pk_calls_archive);
        query(ddl_fk_calls_archive);
        query(ddl_fk_brk_calls_archive);
        success = true;
    } catch(pqxx::failure& e) {
        // query shows error
        // we just want to get to return no success
    }

    return success;
}

bool DBConnSetup::create_table_puts()
{
    bool success = false;
    try {
        query(ddl_table_puts);
        query(ddl_pk_puts);
        query(ddl_fk_puts);
        query(ddl_fk_brk_puts);
        success = true;
    } catch(pqxx::failure& e) {
        // query shows error
        // we just want to get to return no success
    }

    return success;
}

bool DBConnSetup::create_table_puts_archive()
{
    bool success = false;
    try {
        query(ddl_table_puts_archive);
        query(ddl_pk_puts_archive);
        query(ddl_fk_puts_archive);
        query(ddl_fk_brk_puts_archive);
        success = true;
    } catch(pqxx::failure& e) {
        // query shows error
        // we just want to get to return no success
    }

    return success;
}

bool DBConnSetup::create_default_data()
{
    // enter some default data
    bool success = false;
    try {
        start_transaction();
        query(default_stocks);
        query(default_brokers);
        commit();
        success = true;
    } catch(pqxx::failure& e) {
#if DEBUGGING
        cerr << "ERROR: adding default data: " << e.what() << endl;
#endif // DEBUGGING
        // query shows error
        success = false;
    }
    return success;
}



} // data name space
