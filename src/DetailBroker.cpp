/*
 * DetailBroker.cpp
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

#include "DetailBroker.h"
#include "data.h"
#include "common.h"
#include "scptMain.h"

//(*InternalHeaders(DetailBroker)
#include <wx/intl.h>
#include <wx/string.h>
//*)

//(*IdInit(DetailBroker)
const long DetailBroker::ID_STATICTEXT1 = wxNewId();
const long DetailBroker::ID_STATICTEXT2 = wxNewId();
const long DetailBroker::ID_STATICTEXT3 = wxNewId();
const long DetailBroker::ID_STATICTEXT4 = wxNewId();
const long DetailBroker::ID_TEXTCTRL1 = wxNewId();
const long DetailBroker::ID_STATICTEXT5 = wxNewId();
const long DetailBroker::ID_TEXTCTRL2 = wxNewId();
const long DetailBroker::ID_BUTTON1 = wxNewId();
const long DetailBroker::ID_BUTTON2 = wxNewId();
//*)

BEGIN_EVENT_TABLE(DetailBroker,wxDialog)
	//(*EventTable(DetailBroker)
	//*)
END_EVENT_TABLE()

DetailBroker::DetailBroker(wxWindow* parent)
{
	//(*Initialize(DetailBroker)
	wxBoxSizer* BoxSizer1;
	wxBoxSizer* BoxSizer2;
	wxFlexGridSizer* FlexGridSizer1;

	Create(parent, wxID_ANY, _("Broker Detail"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER|wxCLOSE_BOX, _T("wxID_ANY"));
	BoxSizer1 = new wxBoxSizer(wxVERTICAL);
	m_action = new wxStaticText(this, ID_STATICTEXT1, _("Add new Broker"), wxDefaultPosition, wxDefaultSize, wxALIGN_CENTRE, _T("ID_STATICTEXT1"));
	BoxSizer1->Add(m_action, 0, wxALL|wxEXPAND, 5);
	FlexGridSizer1 = new wxFlexGridSizer(0, 2, 0, 0);
	FlexGridSizer1->AddGrowableCol(1);
	m_id_label = new wxStaticText(this, ID_STATICTEXT2, _("ID:"), wxDefaultPosition, wxDefaultSize, 0, _T("ID_STATICTEXT2"));
	m_id_label->Hide();
	FlexGridSizer1->Add(m_id_label, 1, wxALL|wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL, 5);
	m_id = new wxStaticText(this, ID_STATICTEXT3, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0, _T("ID_STATICTEXT3"));
	m_id->Hide();
	FlexGridSizer1->Add(m_id, 1, wxALL|wxEXPAND, 5);
	StaticText4 = new wxStaticText(this, ID_STATICTEXT4, _("Name:"), wxDefaultPosition, wxDefaultSize, 0, _T("ID_STATICTEXT4"));
	FlexGridSizer1->Add(StaticText4, 1, wxALL|wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL, 5);
	m_name = new wxTextCtrl(this, ID_TEXTCTRL1, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("ID_TEXTCTRL1"));
	FlexGridSizer1->Add(m_name, 1, wxALL|wxEXPAND, 5);
	StaticText5 = new wxStaticText(this, ID_STATICTEXT5, _("Site:"), wxDefaultPosition, wxDefaultSize, 0, _T("ID_STATICTEXT5"));
	FlexGridSizer1->Add(StaticText5, 1, wxALL|wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL, 5);
	m_site = new wxTextCtrl(this, ID_TEXTCTRL2, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("ID_TEXTCTRL2"));
	FlexGridSizer1->Add(m_site, 1, wxALL|wxEXPAND, 5);
	BoxSizer1->Add(FlexGridSizer1, 1, wxALL|wxEXPAND, 5);
	BoxSizer2 = new wxBoxSizer(wxHORIZONTAL);
	m_but_insert_new = new wxButton(this, ID_BUTTON1, _("Insert && New"), wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON1"));
	BoxSizer2->Add(m_but_insert_new, 1, wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
	m_but_insert = new wxButton(this, ID_BUTTON2, _("Insert"), wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON2"));
	BoxSizer2->Add(m_but_insert, 1, wxALL|wxALIGN_CENTER_VERTICAL, 5);
	BoxSizer1->Add(BoxSizer2, 0, wxALL|wxALIGN_RIGHT, 5);
	SetSizer(BoxSizer1);
	BoxSizer1->Fit(this);
	BoxSizer1->SetSizeHints(this);

	Connect(ID_BUTTON1,wxEVT_COMMAND_BUTTON_CLICKED,(wxObjectEventFunction)&DetailBroker::On_but_insert_newClick);
	Connect(ID_BUTTON2,wxEVT_COMMAND_BUTTON_CLICKED,(wxObjectEventFunction)&DetailBroker::On_but_insertClick);
	Connect(wxID_ANY,wxEVT_CLOSE_WINDOW,(wxObjectEventFunction)&DetailBroker::OnClose);
	//*)

	int w,h;
	GetSize(&w, &h);
	SetSize(300, h);

	Bind(wxEVT_CHAR_HOOK, &DetailBroker::On_Key_Pressed, this);
}

DetailBroker::~DetailBroker()
{
	//(*Destroy(DetailBroker)
	//*)

	static_cast<scptFrame*>(GetParent())->UpdateData();
}

void DetailBroker::OnClose(wxCloseEvent& event)
{
    Destroy();
}

void DetailBroker::On_Key_Pressed(wxKeyEvent& event)
{
    if(event.GetKeyCode() == WXK_ESCAPE) {
        Destroy();
    }else if(event.GetKeyCode() == WXK_RETURN || event.GetKeyCode() == WXK_NUMPAD_ENTER) {
        wxCommandEvent e;
        On_but_insert_newClick(e);
    }else{
        event.Skip();
    }
}

void DetailBroker::SetBroker(int id)
{
    m_broker_id = id;
    data::Broker b{cache::CacheBrokers.get_broker(id)};

    m_id->SetLabelText(std::to_string(id));
#if DEBUGGING
    m_id->Show();
    m_id_label->Show();
#endif // DEBUGGING
    m_name->SetValue(b.name());
    m_site->SetValue(b.site());

    m_action->SetLabelText(_(update_broker_label_text));
    m_but_insert->SetLabel(but_update_label);
    m_but_insert_new->Hide();
}

void DetailBroker::ClearEntries()
{
    m_broker_id = 0;
    m_name->SetValue("");
    m_site->SetValue("");
    m_action->SetLabelText(_(add_broker_label_text));
    m_name->SetFocus();
}

void DetailBroker::On_but_insertClick(wxCommandEvent& event)
{
    if(InsertBroker()) {
        Destroy();
    }
}

void DetailBroker::On_but_insert_newClick(wxCommandEvent& event)
{
    if(m_broker_id > 0) {
        // we are updating
        if(InsertBroker()) {
            Destroy();
        }
    }else{
        if(InsertBroker()) {
            ClearEntries();
        }
    }

}

bool DetailBroker::InsertBroker()
{
    bool res{false};
    data::DBConn db;
    data::Broker b(m_broker_id,
                   m_name->GetValue().ToStdString(),
                   m_site->GetValue().ToStdString()
                   );
    if(m_broker_id > 0) {
        if(db.update_broker(b)) {
            res = true;
        }
    }else{
        if(db.insert_broker(b)) {
            res = true;
        }
    }
    return res;
}

