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

}


namespace data
{
using namespace std;

extern const int DBVERS;
extern const string NOPASS;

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

protected:
    pqxx::connection *m_pgdb = nullptr;
    pqxx::nontransaction *m_tx = nullptr;
    string m_conn_string;
    string connection_str(string user=prefs::database_user, string pass=prefs::database_passwd,
                          string db=prefs::database_name, string host=prefs::database_host,
                          string port=prefs::database_port);

};

const string ddl_get_dbvers("select value from config where key = 'dbvers' " );


}

namespace cache
{

}


#endif // SCPT_DATA_H
