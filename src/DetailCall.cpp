/*
 * DetailCall.cpp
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

#include "DetailCall.h"
#include "data.h"
#include "common.h"
#include "scptMain.h"

#include "number_format/number_format.h"

//(*InternalHeaders(DetailCall)
#include <wx/intl.h>
#include <wx/string.h>
//*)

//(*IdInit(DetailCall)
const long DetailCall::ID_STATICTEXT1 = wxNewId();
const long DetailCall::ID_STATICTEXT2 = wxNewId();
const long DetailCall::ID_STATICTEXT3 = wxNewId();
const long DetailCall::ID_STATICTEXT4 = wxNewId();
const long DetailCall::ID_COMBOBOX2 = wxNewId();
const long DetailCall::ID_STATICTEXT5 = wxNewId();
const long DetailCall::ID_COMBOBOX1 = wxNewId();
const long DetailCall::ID_STATICTEXT6 = wxNewId();
const long DetailCall::ID_DATEPICKERCTRL1 = wxNewId();
const long DetailCall::ID_STATICTEXT7 = wxNewId();
const long DetailCall::ID_DATEPICKERCTRL2 = wxNewId();
const long DetailCall::ID_STATICTEXT8 = wxNewId();
const long DetailCall::ID_TEXTCTRL5 = wxNewId();
const long DetailCall::ID_STATICTEXT9 = wxNewId();
const long DetailCall::ID_TEXTCTRL6 = wxNewId();
const long DetailCall::ID_BUTTON1 = wxNewId();
const long DetailCall::ID_BUTTON2 = wxNewId();
//*)

BEGIN_EVENT_TABLE(DetailCall,wxDialog)
	//(*EventTable(DetailCall)
	//*)
END_EVENT_TABLE()

DetailCall::DetailCall(wxWindow* parent)
{
	//(*Initialize(DetailCall)
	wxBoxSizer* BoxSizer1;
	wxBoxSizer* BoxSizer2;
	wxFlexGridSizer* FlexGridSizer1;

	Create(parent, wxID_ANY, _("Call Detail"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER|wxCLOSE_BOX, _T("wxID_ANY"));
	BoxSizer1 = new wxBoxSizer(wxVERTICAL);
	m_action = new wxStaticText(this, ID_STATICTEXT1, _("Add New Call"), wxDefaultPosition, wxDefaultSize, wxALIGN_CENTRE, _T("ID_STATICTEXT1"));
	BoxSizer1->Add(m_action, 0, wxALL|wxEXPAND, 5);
	FlexGridSizer1 = new wxFlexGridSizer(0, 2, 0, 0);
	FlexGridSizer1->AddGrowableCol(1);
	m_id_label = new wxStaticText(this, ID_STATICTEXT2, _("ID:"), wxDefaultPosition, wxDefaultSize, 0, _T("ID_STATICTEXT2"));
	m_id_label->Hide();
	FlexGridSizer1->Add(m_id_label, 1, wxALL|wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL, 5);
	m_id = new wxStaticText(this, ID_STATICTEXT3, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0, _T("ID_STATICTEXT3"));
	m_id->Hide();
	FlexGridSizer1->Add(m_id, 1, wxALL|wxEXPAND, 5);
	StaticText4 = new wxStaticText(this, ID_STATICTEXT4, _("Ticker:"), wxDefaultPosition, wxDefaultSize, 0, _T("ID_STATICTEXT4"));
	FlexGridSizer1->Add(StaticText4, 1, wxALL|wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL, 5);
	m_ticker = new wxComboBox(this, ID_COMBOBOX2, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0, 0, 0, wxDefaultValidator, _T("ID_COMBOBOX2"));
	FlexGridSizer1->Add(m_ticker, 1, wxALL|wxEXPAND, 5);
	StaticText5 = new wxStaticText(this, ID_STATICTEXT5, _("Broker:"), wxDefaultPosition, wxDefaultSize, 0, _T("ID_STATICTEXT5"));
	FlexGridSizer1->Add(StaticText5, 1, wxALL|wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL, 5);
	m_broker = new wxComboBox(this, ID_COMBOBOX1, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0, 0, 0, wxDefaultValidator, _T("ID_COMBOBOX1"));
	FlexGridSizer1->Add(m_broker, 1, wxALL|wxEXPAND, 5);
	StaticText6 = new wxStaticText(this, ID_STATICTEXT6, _("When:"), wxDefaultPosition, wxDefaultSize, 0, _T("ID_STATICTEXT6"));
	FlexGridSizer1->Add(StaticText6, 1, wxALL|wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL, 5);
	m_happened = new wxDatePickerCtrl(this, ID_DATEPICKERCTRL1, wxDefaultDateTime, wxDefaultPosition, wxDefaultSize, wxDP_DEFAULT|wxDP_SHOWCENTURY, wxDefaultValidator, _T("ID_DATEPICKERCTRL1"));
	FlexGridSizer1->Add(m_happened, 1, wxALL|wxEXPAND, 5);
	StaticText7 = new wxStaticText(this, ID_STATICTEXT7, _("Expiry:"), wxDefaultPosition, wxDefaultSize, 0, _T("ID_STATICTEXT7"));
	FlexGridSizer1->Add(StaticText7, 1, wxALL|wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL, 5);
	m_expire = new wxDatePickerCtrl(this, ID_DATEPICKERCTRL2, wxDefaultDateTime, wxDefaultPosition, wxDefaultSize, wxDP_DEFAULT|wxDP_SHOWCENTURY, wxDefaultValidator, _T("ID_DATEPICKERCTRL2"));
	FlexGridSizer1->Add(m_expire, 1, wxALL|wxEXPAND, 5);
	StaticText8 = new wxStaticText(this, ID_STATICTEXT8, _("Qty:"), wxDefaultPosition, wxDefaultSize, 0, _T("ID_STATICTEXT8"));
	FlexGridSizer1->Add(StaticText8, 1, wxALL|wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL, 5);
	m_qty = new wxTextCtrl(this, ID_TEXTCTRL5, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("ID_TEXTCTRL5"));
	FlexGridSizer1->Add(m_qty, 1, wxALL|wxEXPAND, 5);
	StaticText9 = new wxStaticText(this, ID_STATICTEXT9, _("Price:"), wxDefaultPosition, wxDefaultSize, 0, _T("ID_STATICTEXT9"));
	FlexGridSizer1->Add(StaticText9, 1, wxALL|wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL, 5);
	m_price = new wxTextCtrl(this, ID_TEXTCTRL6, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("ID_TEXTCTRL6"));
	FlexGridSizer1->Add(m_price, 1, wxALL|wxEXPAND, 5);
	BoxSizer1->Add(FlexGridSizer1, 1, wxALL|wxEXPAND, 5);
	BoxSizer2 = new wxBoxSizer(wxHORIZONTAL);
	m_but_insert_new = new wxButton(this, ID_BUTTON1, _("Insert && New"), wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON1"));
	BoxSizer2->Add(m_but_insert_new, 1, wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
	m_but_insert = new wxButton(this, ID_BUTTON2, _("Insert"), wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON2"));
	BoxSizer2->Add(m_but_insert, 1, wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
	BoxSizer1->Add(BoxSizer2, 0, wxALL|wxALIGN_RIGHT, 5);
	SetSizer(BoxSizer1);
	BoxSizer1->Fit(this);
	BoxSizer1->SetSizeHints(this);

	Connect(ID_BUTTON1,wxEVT_COMMAND_BUTTON_CLICKED,(wxObjectEventFunction)&DetailCall::On_but_insert_newClick);
	Connect(ID_BUTTON2,wxEVT_COMMAND_BUTTON_CLICKED,(wxObjectEventFunction)&DetailCall::On_but_insertClick);
	//*)

    Bind(wxEVT_CHAR_HOOK, &DetailCall::On_Key_Pressed, this);

    m_ticker->Clear();
    for(data::Stock s : cache::CacheStocks.stock_list()) {
        m_ticker->Append(s.display());
    }

    m_broker->Clear();
    for(data::Broker b : cache::CacheBrokers.brokers_list()) {
        m_broker->Append(b.name());
    }

#if !DEBUGGING
    m_id->Hide();
    m_id_label->Hide();
#endif // !DEBUGGING

    ClearEntries();
}

DetailCall::~DetailCall()
{
	//(*Destroy(DetailCall)
	//*)

	static_cast<scptFrame*>(GetParent())->UpdateData();
}

void DetailCall::On_Key_Pressed(wxKeyEvent& event)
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

void DetailCall::SetCall(int id)
{
    m_call_id = id;
    data::DBConn db;
    data::Call c{db.get_call(id)};

    m_id->SetLabelText(std::to_string(id));
#if DEBUGGING
    m_id->Show();
    m_id_label->Show();
#endif // DEBUGGING
    m_ticker->SetSelection(m_ticker->FindString(cache::CacheStocks.display(c.ticker())));
    m_broker->SetSelection(m_broker->FindString(cache::CacheBrokers.name(c.broker_id())));

    wxDateTime d;
    wxString::const_iterator end;
    d.ParseFormat(c.happened(), "%Y-%m-%d" , &end);
    m_happened->SetValue(d);
    d.ParseFormat(c.expire(), "%Y-%m-%d", &end);
    m_expire->SetValue(d);

    m_qty->SetValue(to_string(c.qty()));
    m_price->SetValue(oemstr::double_to_string(c.price(), true));

    m_action->SetLabelText(_(update_call_label_text));
    m_but_insert->SetLabel(but_update_label);
    m_but_insert_new->Hide();
    m_ticker->SetFocus();
}

void DetailCall::ClearEntries()
{
    m_ticker->SetValue("");
    m_broker->SetValue(prefs::active_broker);
    wxDateTime td{wxDateTime::Today()};
    m_happened->SetValue(td);
    td.SetMonth(static_cast<wxDateTime::Month>(td.GetMonth()+1));
    m_expire->SetValue(td);
    m_qty->SetValue("");
    m_price->SetValue("");
    m_action->SetLabelText(_(add_call_label_text));
    m_ticker->SetFocus();
}

bool DetailCall::InsertCall()
{
    bool res{false};
    data::DBConn db;
    // GetMonth uses a zero based list of month - add one
    string happ_str{std::format("{}-{}-{} 00:00:00", m_happened->GetValue().GetYear(),
                                                     m_happened->GetValue().GetMonth()+1,
                                                     m_happened->GetValue().GetDay())};
    string exp_str{std::format("{}-{}-{} 00:00:00", m_expire->GetValue().GetYear(),
                                                    m_expire->GetValue().GetMonth()+1,
                                                    m_expire->GetValue().GetDay())};
    data::Call c(m_call_id,
                 data::Stock::ticker_from_display(m_ticker->GetValue().ToStdString()),
                 cache::CacheBrokers.id(m_broker->GetValue().ToStdString()),
                 happ_str,
                 exp_str,
                 stoi(m_qty->GetValue().ToStdString()),
                 stod(m_price->GetValue().ToStdString())
                 );
    if(m_call_id> 0) {
        if(db.update_call(c)) {
            res = true;
        }
    }else{
        if(db.insert_call(c)) {
            res = true;
        }
    }
    return res;
}

void DetailCall::On_but_insertClick(wxCommandEvent& event)
{
    if(InsertCall()) {
        Destroy();
    }
}

void DetailCall::On_but_insert_newClick(wxCommandEvent& event)
{
    if(m_call_id > 0) {
        // we are updating
        if(InsertCall()) {
            Destroy();
        }

    }else{
        if(InsertCall()) {
            ClearEntries();
        }
    }


}
