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
#endif // DEBUGGING
}

} // prefs name space


namespace data
{
const int DBVERS = 1;
const string NOPASS{"NOPASS"};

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

int DBConn::get_db_version()
{
    return query(ddl_get_dbvers).at(0,0).as<int>();
}




} // data name space

namespace cache
{

} // cache name space
