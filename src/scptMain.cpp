/*
 * scptMain.cpp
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

#include "scptMain.h"

#include <wx/msgdlg.h>

//(*InternalHeaders(scptFrame)
#include <wx/intl.h>
#include <wx/string.h>
//*)


//(*IdInit(scptFrame)
const long scptFrame::ID_PANEL4 = wxNewId();
const long scptFrame::ID_PANEL1 = wxNewId();
const long scptFrame::ID_GRID1 = wxNewId();
const long scptFrame::ID_PANEL5 = wxNewId();
const long scptFrame::ID_PANEL2 = wxNewId();
const long scptFrame::ID_TREECTRL1 = wxNewId();
const long scptFrame::ID_PANEL6 = wxNewId();
const long scptFrame::ID_PANEL3 = wxNewId();
const long scptFrame::ID_NOTEBOOK1 = wxNewId();
const long scptFrame::idFileQuit = wxNewId();
const long scptFrame::idEditUndo = wxNewId();
const long scptFrame::idEditCut = wxNewId();
const long scptFrame::idEditCopy = wxNewId();
const long scptFrame::idEditPaste = wxNewId();
const long scptFrame::idEditPrefs = wxNewId();
const long scptFrame::idMenuAbout = wxNewId();
const long scptFrame::ID_STATUSBAR1 = wxNewId();
//*)

BEGIN_EVENT_TABLE(scptFrame,wxFrame)
    //(*EventTable(scptFrame)
    //*)
END_EVENT_TABLE()

scptFrame::scptFrame(const wxString& title)
                :scptFrame(NULL, -1, wxPoint(-1,-1), wxSize(-1,-1))
{
    SetTitle(title);
    Centre();
}

scptFrame::scptFrame(wxWindow* parent,wxWindowID id, const wxPoint& pos,const wxSize& size)
{
    //(*Initialize(scptFrame)
    wxBoxSizer* BoxSizer1;
    wxFlexGridSizer* FlexGridSizer1;
    wxFlexGridSizer* FlexGridSizer2;
    wxFlexGridSizer* FlexGridSizer3;
    wxFlexGridSizer* FlexGridSizer4;
    wxFlexGridSizer* FlexGridSizer5;
    wxFlexGridSizer* FlexGridSizer6;
    wxMenu* Menu1;
    wxMenu* Menu2;
    wxMenuBar* MenuBar1;
    wxMenuItem* MenuItem1;
    wxMenuItem* MenuItem2;

    Create(parent, id, _("My Stock Info"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_FRAME_STYLE, _T("id"));
    BoxSizer1 = new wxBoxSizer(wxHORIZONTAL);
    m_tabs = new wxNotebook(this, ID_NOTEBOOK1, wxDefaultPosition, wxDefaultSize, 0, _T("ID_NOTEBOOK1"));
    Panel1 = new wxPanel(m_tabs, ID_PANEL1, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL, _T("ID_PANEL1"));
    FlexGridSizer1 = new wxFlexGridSizer(0, 3, 0, 0);
    Panel4 = new wxPanel(Panel1, ID_PANEL4, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL, _T("ID_PANEL4"));
    FlexGridSizer4 = new wxFlexGridSizer(0, 3, 0, 0);
    Panel4->SetSizer(FlexGridSizer4);
    FlexGridSizer4->Fit(Panel4);
    FlexGridSizer4->SetSizeHints(Panel4);
    FlexGridSizer1->Add(Panel4, 1, wxALL|wxEXPAND, 5);
    Panel1->SetSizer(FlexGridSizer1);
    FlexGridSizer1->Fit(Panel1);
    FlexGridSizer1->SetSizeHints(Panel1);
    Panel2 = new wxPanel(m_tabs, ID_PANEL2, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL, _T("ID_PANEL2"));
    FlexGridSizer2 = new wxFlexGridSizer(0, 3, 0, 0);
    Panel5 = new wxPanel(Panel2, ID_PANEL5, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL, _T("ID_PANEL5"));
    FlexGridSizer5 = new wxFlexGridSizer(0, 3, 0, 0);
    m_options_table = new wxGrid(Panel5, ID_GRID1, wxDefaultPosition, wxDefaultSize, 0, _T("ID_GRID1"));
    m_options_table->CreateGrid(12,6);
    m_options_table->EnableEditing(false);
    m_options_table->EnableGridLines(true);
    m_options_table->SetDefaultCellFont( m_options_table->GetFont() );
    m_options_table->SetDefaultCellTextColour( m_options_table->GetForegroundColour() );
    FlexGridSizer5->Add(m_options_table, 1, wxALL|wxEXPAND, 5);
    Panel5->SetSizer(FlexGridSizer5);
    FlexGridSizer5->Fit(Panel5);
    FlexGridSizer5->SetSizeHints(Panel5);
    FlexGridSizer2->Add(Panel5, 1, wxALL|wxEXPAND, 5);
    Panel2->SetSizer(FlexGridSizer2);
    FlexGridSizer2->Fit(Panel2);
    FlexGridSizer2->SetSizeHints(Panel2);
    Panel3 = new wxPanel(m_tabs, ID_PANEL3, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL, _T("ID_PANEL3"));
    FlexGridSizer3 = new wxFlexGridSizer(0, 3, 0, 0);
    Panel6 = new wxPanel(Panel3, ID_PANEL6, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL, _T("ID_PANEL6"));
    FlexGridSizer6 = new wxFlexGridSizer(0, 3, 0, 0);
    m_puts_table = new wxTreeCtrl(Panel6, ID_TREECTRL1, wxDefaultPosition, wxDefaultSize, wxTR_FULL_ROW_HIGHLIGHT|wxTR_HIDE_ROOT|wxTR_SINGLE|wxTR_DEFAULT_STYLE, wxDefaultValidator, _T("ID_TREECTRL1"));
    wxTreeItemId m_puts_table_Item1 = m_puts_table->AddRoot(_T("root"));
    m_puts_table->SetItemTextColour(m_puts_table_Item1, wxColour(238,238,236));
    wxTreeItemId m_puts_table_Item2 = m_puts_table->AppendItem(m_puts_table_Item1, _T("item 1"));
    m_puts_table->SetItemTextColour(m_puts_table_Item2, wxColour(238,238,236));
    wxTreeItemId m_puts_table_Item3 = m_puts_table->AppendItem(m_puts_table_Item1, _T("item 2"));
    m_puts_table->SetItemTextColour(m_puts_table_Item3, wxColour(238,238,236));
    wxTreeItemId m_puts_table_Item4 = m_puts_table->AppendItem(m_puts_table_Item1, _T("item 3"));
    m_puts_table->SetItemTextColour(m_puts_table_Item4, wxColour(238,238,236));
    wxTreeItemId m_puts_table_Item5 = m_puts_table->AppendItem(m_puts_table_Item1, _T("item 4"));
    m_puts_table->SetItemTextColour(m_puts_table_Item5, wxColour(238,238,236));
    wxTreeItemId m_puts_table_Item6 = m_puts_table->AppendItem(m_puts_table_Item1, _T("item 5"));
    m_puts_table->SetItemTextColour(m_puts_table_Item6, wxColour(238,238,236));
    m_puts_table->ScrollTo(m_puts_table_Item2);
    FlexGridSizer6->Add(m_puts_table, 1, wxALL|wxEXPAND, 5);
    Panel6->SetSizer(FlexGridSizer6);
    FlexGridSizer6->Fit(Panel6);
    FlexGridSizer6->SetSizeHints(Panel6);
    FlexGridSizer3->Add(Panel6, 1, wxALL|wxEXPAND, 5);
    Panel3->SetSizer(FlexGridSizer3);
    FlexGridSizer3->Fit(Panel3);
    FlexGridSizer3->SetSizeHints(Panel3);
    m_tabs->AddPage(Panel1, _("Stocks"), false);
    m_tabs->AddPage(Panel2, _("Calls"), false);
    m_tabs->AddPage(Panel3, _("Puts"), false);
    BoxSizer1->Add(m_tabs, 1, wxALL|wxEXPAND, 0);
    SetSizer(BoxSizer1);
    MenuBar1 = new wxMenuBar();
    Menu1 = new wxMenu();
    MenuItem1 = new wxMenuItem(Menu1, idFileQuit, _("Quit\tAlt-F4"), _("Quit the application"), wxITEM_NORMAL);
    Menu1->Append(MenuItem1);
    MenuBar1->Append(Menu1, _("&File"));
    Menu3 = new wxMenu();
    MenuItem3 = new wxMenuItem(Menu3, idEditUndo, _("Undo\tCtrl-Z"), _("Undo the last action"), wxITEM_NORMAL);
    Menu3->Append(MenuItem3);
    MenuItem3->Enable(false);
    MenuItem4 = new wxMenuItem(Menu3, idEditCut, _("Cut\tCtrl-X"), _("Cut the current selection to the clipboard"), wxITEM_NORMAL);
    Menu3->Append(MenuItem4);
    MenuItem4->Enable(false);
    MenuItem5 = new wxMenuItem(Menu3, idEditCopy, _("Copy\tCtrl-C"), _("Copy the curent selection to the clipboard"), wxITEM_NORMAL);
    Menu3->Append(MenuItem5);
    MenuItem5->Enable(false);
    MenuItem6 = new wxMenuItem(Menu3, idEditPaste, _("Paste\tCtrl-V"), _("Paste the clipboard contents"), wxITEM_NORMAL);
    Menu3->Append(MenuItem6);
    MenuItem6->Enable(false);
    Menu3->AppendSeparator();
    MenuItem7 = new wxMenuItem(Menu3, idEditPrefs, _("Preferences"), _("Edit preferences"), wxITEM_NORMAL);
    Menu3->Append(MenuItem7);
    MenuBar1->Append(Menu3, _("Edit"));
    Menu2 = new wxMenu();
    MenuItem2 = new wxMenuItem(Menu2, idMenuAbout, _("About"), _("Show info about this application"), wxITEM_NORMAL);
    Menu2->Append(MenuItem2);
    MenuBar1->Append(Menu2, _("Help"));
    SetMenuBar(MenuBar1);
    StatusBar1 = new wxStatusBar(this, ID_STATUSBAR1, 0, _T("ID_STATUSBAR1"));
    int __wxStatusBarWidths_1[1] = { -1 };
    int __wxStatusBarStyles_1[1] = { wxSB_NORMAL };
    StatusBar1->SetFieldsCount(1,__wxStatusBarWidths_1);
    StatusBar1->SetStatusStyles(1,__wxStatusBarStyles_1);
    SetStatusBar(StatusBar1);
    BoxSizer1->Fit(this);
    BoxSizer1->SetSizeHints(this);

    Connect(idFileQuit,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&scptFrame::OnQuit);
    Connect(idMenuAbout,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&scptFrame::OnAbout);
    //*)
}

scptFrame::~scptFrame()
{
    //(*Destroy(scptFrame)
    //*)
}

void scptFrame::OnQuit(wxCommandEvent& event)
{
    Close();
}

void scptFrame::OnAbout(wxCommandEvent& event)
{
    wxString msg{"Built by me"};
    wxMessageBox(msg, _("Welcome to..."));
}
