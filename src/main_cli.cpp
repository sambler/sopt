/*
 * main_cli.cpp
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

#include "main_cli.h"
#include "data.h"
#include "data_setup.h"
#include "common.h"

#include "cli_utils/cli_utils.h"

#include <wx/cmdline.h>
#include <wx/stdpaths.h>
#include <wx/filename.h>

using namespace std;

static const wxCmdLineEntryDesc cmdLineDesc[] =
{
    { wxCMD_LINE_SWITCH, "h", "help", "Show this help message",
        wxCMD_LINE_VAL_NONE, wxCMD_LINE_OPTION_HELP },
    { wxCMD_LINE_SWITCH, "v", "version", "Show app version",
        wxCMD_LINE_VAL_NONE, 0 },
    /* we get a conflict with login db and db name to create so split create and setup into two */
    { wxCMD_LINE_SWITCH, "c", "create", "Create database",
        wxCMD_LINE_VAL_NONE, 0 },
    { wxCMD_LINE_SWITCH, "s", "setup", "Setup database",
        wxCMD_LINE_VAL_NONE, 0 },
#if DEBUGGING
    // ONLY for testing database setup
    { wxCMD_LINE_SWITCH, "d", "destroy", "Destroy database structure",
        wxCMD_LINE_VAL_NONE, wxCMD_LINE_HIDDEN },
    // ONLY for testing
    { wxCMD_LINE_SWITCH, "t", "test", "test some code",
        wxCMD_LINE_VAL_NONE, wxCMD_LINE_HIDDEN },
#endif // DEBUGGING

    wxCMD_LINE_DESC_END
};

void setup_database()
{
    string adminuser{"pgsql"};
    string adminpass{"NOPASS"};

#ifndef DEBUGGING
    cout << "Database Admin Login: ";
    cin >> adminuser;
    oemcli::SetStdinEcho(false);
    cout << "Admin password: ";
    cin >> adminpass;
    cout << endl;
    oemcli::SetStdinEcho(true);
#endif // ! DEBUGGING

    // create db connection
    data::DBConnSetup db(adminuser, adminpass);
    // check db has been setup
    if(!db.setup_data_structure()) {
        std::cerr << "Error setting up database!" << std::endl;
        return;
    }
}

void create_database()
{
    string adminuser{"pgsql"};
    string adminpass{"NOPASS"};

#ifndef DEBUGGING
    cout << "Database Admin Login: ";
    cin >> adminuser;
    oemcli::SetStdinEcho(false);
    cout << "Admin password: ";
    cin >> adminpass;
    cout << endl;
    oemcli::SetStdinEcho(true);
#endif // ! DEBUGGING

    cout << "Database owner role: ";
    cin >> data::db_owner;
    oemcli::SetStdinEcho(false);
    cout << "Database owner password: ";
    cin >> data::db_owner_psswd;
    cout << endl;
    oemcli::SetStdinEcho(true);

    // create db connection to postgres db to create target db
    string dbname{prefs::database_name};
    data::DBConnSetup db(adminuser, adminpass, data::db_for_creation);
    // check db has been setup
    if(!db.create_database(dbname)) {
        std::cerr << "Error creating database!" << std::endl;
        return;
    }
}

void clearout_database()
{
    string adminuser{"pgsql"};
    string adminpass{"NOPASS"};

#if DEBUGGING
    // create db connection
    data::DBConnSetup db(adminuser, adminpass);
    // clear out database
    if(!db.cleanout_test_structure()) {
        std::cerr << "Error clearing database!" << std::endl;
        return;
    }
#endif // DEBUGGING
}

void test_data()
{
    cache::CacheBrokers.Refresh();
    cache::CacheStocks.Refresh();

    data::DBConn db;

    for(data::Call c : db.get_call_list()) {
        cout << c.id() << ", " << c.ticker() << ", " << cache::CacheBrokers.name(c.broker_id()) << ", " << c.happened() << ", " << c.expire() << endl;
    }
}

int main(int argc, char **argv)
{
    // prevent abort on pgsql connection breaks
    signal(SIGPIPE, SIG_IGN);

    wxInitializer initializer;
    wxApp::CheckBuildOptions(WX_BUILD_OPTIONS_SIGNATURE, "program");
    wxStandardPaths::Get().SetFileLayout(wxStandardPaths::FileLayout_XDG);

    if ( !initializer )
    {
        fprintf(stderr, "Failed to initialise the wxWidgets library, aborting.");
        return -1;
    }

    srand(time(0));

    // read prefs used for db connect
    prefs::ReadSettings();

    wxCmdLineParser parser(cmdLineDesc, argc, argv);
    switch ( parser.Parse() )
    {
        case -1:
            // help was given, terminating
            break;

        case 0:
            // everything is ok; proceed
            if (parser.Found("v"))
            {
                wxPrintf(_("%s v%s\n"), argv[0], SCPT_VERSION_STR);
            }
            if (parser.Found("s"))
            {
                setup_database();
            }
            if (parser.Found("c"))
            {
                create_database();
            }
#if DEBUGGING
            if(parser.Found("d"))
            {
                clearout_database(); // only used in debug
            }
            if(parser.Found("t")) {
                // some test code here
                test_data();
            }
#endif // DEBUGGING

            break;

    }

    return 0;
}
