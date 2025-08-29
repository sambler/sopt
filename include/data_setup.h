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
    bool create_default_data();

};


const string ddl_check_db_exists("select datname from pg_catalog.pg_database where datname=$1");

const string ddl_grant_access("grant select, insert, update on all tables in schema public to $1");
const string ddl_revoke_delete("revoke delete on all tables in schema public from $1");

const string ddl_check_structure_exists("select tablename from pg_tables where tablename = 'config' ");
const string ddl_check_expected("config");

const string ddl_table_config("create table config(key text not null, value text not null)");
const string ddl_start_vers("insert into config(key,value) values('dbvers', '0')");
const string ddl_set_dbvers("update config set value = $1 where key = 'dbvers' ");



} // data name space

#endif // SCPT_DATA_SETUP_H
