/*
 * SelectBroker.h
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


#ifndef SCPT_SELECTBROKER_H
#define SCPT_SELECTBROKER_H

//(*Headers(SelectBroker)
#include <wx/dialog.h>
#include <wx/listbox.h>
#include <wx/sizer.h>
//*)

using namespace std;

class SelectBroker: public wxDialog
{
	public:

		SelectBroker(wxWindow* parent);
		virtual ~SelectBroker();

		//(*Declarations(SelectBroker)
		wxListBox* m_broker_select;
		//*)

	protected:

		//(*Identifiers(SelectBroker)
		static const long ID_LISTBOX1;
		//*)

	private:

        void On_Key_Pressed(wxKeyEvent& event);
        void RefreshList();

		//(*Handlers(SelectBroker)
		void On_broker_selectDClick(wxCommandEvent& event);
		//*)

		DECLARE_EVENT_TABLE()
};

#endif // SCPT_SELECTBROKER_H
