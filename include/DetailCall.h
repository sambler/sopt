/*
 * DetailCall.h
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

#ifndef SCPT_DETAILCALL_H
#define SCPT_DETAILCALL_H

//(*Headers(DetailCall)
#include <wx/button.h>
#include <wx/combobox.h>
#include <wx/datectrl.h>
#include <wx/dateevt.h>
#include <wx/dialog.h>
#include <wx/sizer.h>
#include <wx/stattext.h>
#include <wx/textctrl.h>
//*)

const std::string add_call_label_text{"Add New Call"};
const std::string update_call_label_text{"Update Call"};

class DetailCall: public wxDialog
{
	public:

		DetailCall(wxWindow* parent);
		virtual ~DetailCall();

		void SetCall(int id);

		//(*Declarations(DetailCall)
		wxButton* m_but_insert;
		wxButton* m_but_insert_new;
		wxComboBox* m_broker;
		wxComboBox* m_ticker;
		wxDatePickerCtrl* m_expire;
		wxDatePickerCtrl* m_happened;
		wxStaticText* StaticText4;
		wxStaticText* StaticText5;
		wxStaticText* StaticText6;
		wxStaticText* StaticText7;
		wxStaticText* StaticText8;
		wxStaticText* StaticText9;
		wxStaticText* m_action;
		wxStaticText* m_id;
		wxStaticText* m_id_label;
		wxTextCtrl* m_price;
		wxTextCtrl* m_qty;
		//*)

	protected:

		//(*Identifiers(DetailCall)
		static const long ID_STATICTEXT1;
		static const long ID_STATICTEXT2;
		static const long ID_STATICTEXT3;
		static const long ID_STATICTEXT4;
		static const long ID_COMBOBOX2;
		static const long ID_STATICTEXT5;
		static const long ID_COMBOBOX1;
		static const long ID_STATICTEXT6;
		static const long ID_DATEPICKERCTRL1;
		static const long ID_STATICTEXT7;
		static const long ID_DATEPICKERCTRL2;
		static const long ID_STATICTEXT8;
		static const long ID_TEXTCTRL5;
		static const long ID_STATICTEXT9;
		static const long ID_TEXTCTRL6;
		static const long ID_BUTTON1;
		static const long ID_BUTTON2;
		//*)

	private:
	    int m_call_id{0};

	    void On_Key_Pressed(wxKeyEvent& event);
	    void ClearEntries();
	    bool InsertCall();

		//(*Handlers(DetailCall)
		void On_but_insert_newClick(wxCommandEvent& event);
		void On_but_insertClick(wxCommandEvent& event);
		//*)

		DECLARE_EVENT_TABLE()
};

#endif // SCPT_DETAILCALL_H
