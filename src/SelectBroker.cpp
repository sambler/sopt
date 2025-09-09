/*
 * SelectBroker.cpp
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


#include "SelectBroker.h"
#include "data.h"

//(*InternalHeaders(SelectBroker)
#include <wx/button.h>
#include <wx/intl.h>
#include <wx/string.h>
//*)

//(*IdInit(SelectBroker)
const long SelectBroker::ID_LISTBOX1 = wxNewId();
//*)

BEGIN_EVENT_TABLE(SelectBroker,wxDialog)
	//(*EventTable(SelectBroker)
	//*)
END_EVENT_TABLE()

SelectBroker::SelectBroker(wxWindow* parent)
{
	//(*Initialize(SelectBroker)
	wxBoxSizer* BoxSizer1;
	wxStdDialogButtonSizer* StdDialogButtonSizer1;

	Create(parent, wxID_ANY, _("Select Broker"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER|wxCLOSE_BOX, _T("wxID_ANY"));
	BoxSizer1 = new wxBoxSizer(wxVERTICAL);
	m_broker_select = new wxListBox(this, ID_LISTBOX1, wxDefaultPosition, wxSize(100,200), 0, 0, 0, wxDefaultValidator, _T("ID_LISTBOX1"));
	m_broker_select->Append(_("Broker 1"));
	m_broker_select->Append(_("Broker 2"));
	m_broker_select->Append(_("Broker 3"));
	BoxSizer1->Add(m_broker_select, 1, wxALL|wxEXPAND, 5);
	StdDialogButtonSizer1 = new wxStdDialogButtonSizer();
	StdDialogButtonSizer1->AddButton(new wxButton(this, wxID_OK, wxEmptyString));
	StdDialogButtonSizer1->AddButton(new wxButton(this, wxID_CANCEL, wxEmptyString));
	StdDialogButtonSizer1->Realize();
	BoxSizer1->Add(StdDialogButtonSizer1, 0, wxALL|wxALIGN_RIGHT, 5);
	SetSizer(BoxSizer1);
	BoxSizer1->Fit(this);
	BoxSizer1->SetSizeHints(this);

	Connect(ID_LISTBOX1,wxEVT_COMMAND_LISTBOX_DOUBLECLICKED,(wxObjectEventFunction)&SelectBroker::On_broker_selectDClick);
	//*)

	Bind(wxEVT_CHAR_HOOK, &SelectBroker::On_Key_Pressed, this);

	RefreshList();
}

SelectBroker::~SelectBroker()
{
	//(*Destroy(SelectBroker)
	//*)
}

void SelectBroker::On_Key_Pressed(wxKeyEvent& event)
{
    if(event.GetKeyCode() == WXK_ESCAPE) {
        Destroy();
    }else if(event.GetKeyCode() == WXK_RETURN || event.GetKeyCode() == WXK_NUMPAD_ENTER) {
        EndModal(wxID_OK);
    }else if(event.GetKeyCode() == WXK_F5) {
        cache::CacheBrokers.Refresh();
        RefreshList();
    }else{
        event.Skip();
    }
}

void SelectBroker::RefreshList()
{
    data::DBConn db;

    vector<wxString> broklist;
    int items = 0;
    int sel = 0;
    for(data::Broker b : cache::CacheBrokers.brokers_list()) {
        broklist.push_back(_(b.name()));
        if(b.name() == prefs::active_broker) {
            sel = items;
        }
        items++;
    }

    m_broker_select->Set(broklist);
    m_broker_select->SetSelection(sel, true);
}


void SelectBroker::On_broker_selectDClick(wxCommandEvent& event)
{
    EndModal(wxID_OK);
}
