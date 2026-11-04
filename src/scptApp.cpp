/*
 * scptApp.cpp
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

#include "scptApp.h"
#include "scptMain.h"
#include "data.h"

#include <signal.h>

#include <wx/wx.h>
#include <wx/stdpaths.h>
#include <wx/uilocale.h>

//(*AppHeaders
#include "include/scptMain.h"
#include <wx/image.h>
//*)

IMPLEMENT_APP(scptApp);

bool scptApp::OnInit()
{
    // prevent abort on pgsql connection breaks
    signal(SIGPIPE, SIG_IGN);

    wxStandardPaths::Get().SetFileLayout(wxStandardPaths::FileLayout_XDG);

    SetVendorName(prefs::vendor_short);
    SetVendorDisplayName(prefs::vendor_name);
    SetAppName(_(prefs::config_dir_name));
    SetAppDisplayName(_(prefs::app_name));

    wxUILocale::UseDefault();

    srand(time(0));

    // TODO archive calls/puts

    scptFrame* win = new scptFrame(prefs::app_name);
    win->Show(true);

    return true;
}
