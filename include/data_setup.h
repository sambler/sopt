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


} // data name space

#endif // SCPT_DATA_SETUP_H
