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
#include "common.h"
#include "data.h"
#include "AboutBox.h"
#include "SelectBroker.h"
#include "DetailBroker.h"
#include "DetailStock.h"
#include "DetailCall.h"
#include "DetailPut.h"

#include "number_format/number_format.h"

#include <wx/msgdlg.h>

//(*InternalHeaders(scptFrame)
#include <wx/intl.h>
#include <wx/string.h>
//*)


//(*IdInit(scptFrame)
const long scptFrame::ID_CUSTOM2 = wxNewId();
const long scptFrame::ID_PANEL8 = wxNewId();
const long scptFrame::ID_PANEL7 = wxNewId();
const long scptFrame::ID_CUSTOM1 = wxNewId();
const long scptFrame::ID_PANEL4 = wxNewId();
const long scptFrame::ID_PANEL1 = wxNewId();
const long scptFrame::ID_CUSTOM3 = wxNewId();
const long scptFrame::ID_PANEL5 = wxNewId();
const long scptFrame::ID_PANEL2 = wxNewId();
const long scptFrame::ID_CUSTOM4 = wxNewId();
const long scptFrame::ID_PANEL6 = wxNewId();
const long scptFrame::ID_PANEL3 = wxNewId();
const long scptFrame::ID_NOTEBOOK1 = wxNewId();
const long scptFrame::idFileRefresh = wxNewId();
const long scptFrame::idFileQuit = wxNewId();
const long scptFrame::idEditUndo = wxNewId();
const long scptFrame::idEditCut = wxNewId();
const long scptFrame::idEditCopy = wxNewId();
const long scptFrame::idEditPaste = wxNewId();
const long scptFrame::idEditPrefs = wxNewId();
const long scptFrame::idBrokersShow = wxNewId();
const long scptFrame::idBrokerChoose = wxNewId();
const long scptFrame::idBrokerNew = wxNewId();
const long scptFrame::idBrokerEdit = wxNewId();
const long scptFrame::idStocksShow = wxNewId();
const long scptFrame::idStockNew = wxNewId();
const long scptFrame::idStockEdit = wxNewId();
const long scptFrame::idCallsShow = wxNewId();
const long scptFrame::idCallNew = wxNewId();
const long scptFrame::idCallEdit = wxNewId();
const long scptFrame::idPutsshow = wxNewId();
const long scptFrame::idPutNew = wxNewId();
const long scptFrame::idPutEdit = wxNewId();
const long scptFrame::idMenuAbout = wxNewId();
const long scptFrame::ID_STATUSBAR1 = wxNewId();
//*)

BEGIN_EVENT_TABLE(scptFrame,wxFrame)
    //(*EventTable(scptFrame)
    //*)
END_EVENT_TABLE()

using namespace std;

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
    wxFlexGridSizer* FlexGridSizer7;
    wxFlexGridSizer* FlexGridSizer8;
    wxMenu* Menu1;
    wxMenu* Menu2;
    wxMenuBar* MenuBar1;
    wxMenuItem* MenuItem1;
    wxMenuItem* MenuItem2;

    Create(parent, wxID_ANY, _("My Stock Info"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_FRAME_STYLE, _T("wxID_ANY"));
    SetClientSize(wxSize(750,500));
    BoxSizer1 = new wxBoxSizer(wxHORIZONTAL);
    m_tabs = new wxNotebook(this, ID_NOTEBOOK1, wxDefaultPosition, wxDefaultSize, 0, _T("ID_NOTEBOOK1"));
    Panel7 = new wxPanel(m_tabs, ID_PANEL7, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL, _T("ID_PANEL7"));
    FlexGridSizer7 = new wxFlexGridSizer(0, 3, 0, 0);
    FlexGridSizer7->AddGrowableCol(0);
    FlexGridSizer7->AddGrowableRow(0);
    Panel8 = new wxPanel(Panel7, ID_PANEL8, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL, _T("ID_PANEL8"));
    FlexGridSizer8 = new wxFlexGridSizer(0, 3, 0, 0);
    FlexGridSizer8->AddGrowableCol(0);
    FlexGridSizer8->AddGrowableRow(0);
    m_brokers_list = new wxDataViewListCtrl(Panel8,ID_CUSTOM2,wxDefaultPosition,wxDefaultSize,wxDV_SINGLE|wxDV_ROW_LINES);
    FlexGridSizer8->Add(m_brokers_list, 1, wxALL|wxEXPAND, 5);
    Panel8->SetSizer(FlexGridSizer8);
    FlexGridSizer8->Fit(Panel8);
    FlexGridSizer8->SetSizeHints(Panel8);
    FlexGridSizer7->Add(Panel8, 1, wxALL|wxEXPAND, 5);
    Panel7->SetSizer(FlexGridSizer7);
    FlexGridSizer7->Fit(Panel7);
    FlexGridSizer7->SetSizeHints(Panel7);
    Panel1 = new wxPanel(m_tabs, ID_PANEL1, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL, _T("ID_PANEL1"));
    FlexGridSizer1 = new wxFlexGridSizer(0, 1, 0, 0);
    FlexGridSizer1->AddGrowableCol(0);
    FlexGridSizer1->AddGrowableRow(0);
    Panel4 = new wxPanel(Panel1, ID_PANEL4, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL, _T("ID_PANEL4"));
    FlexGridSizer4 = new wxFlexGridSizer(0, 1, 0, 0);
    FlexGridSizer4->AddGrowableCol(0);
    FlexGridSizer4->AddGrowableRow(0);
    m_stock_list = new wxDataViewListCtrl(Panel4,ID_CUSTOM1,wxDefaultPosition,wxDefaultSize,wxDV_SINGLE|wxDV_ROW_LINES);
    FlexGridSizer4->Add(m_stock_list, 1, wxALL|wxEXPAND, 5);
    Panel4->SetSizer(FlexGridSizer4);
    FlexGridSizer4->Fit(Panel4);
    FlexGridSizer4->SetSizeHints(Panel4);
    FlexGridSizer1->Add(Panel4, 1, wxALL|wxEXPAND, 5);
    Panel1->SetSizer(FlexGridSizer1);
    FlexGridSizer1->Fit(Panel1);
    FlexGridSizer1->SetSizeHints(Panel1);
    Panel2 = new wxPanel(m_tabs, ID_PANEL2, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL, _T("ID_PANEL2"));
    FlexGridSizer2 = new wxFlexGridSizer(0, 3, 0, 0);
    FlexGridSizer2->AddGrowableCol(0);
    FlexGridSizer2->AddGrowableRow(0);
    Panel5 = new wxPanel(Panel2, ID_PANEL5, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL, _T("ID_PANEL5"));
    FlexGridSizer5 = new wxFlexGridSizer(0, 3, 0, 0);
    FlexGridSizer5->AddGrowableCol(0);
    FlexGridSizer5->AddGrowableRow(0);
    m_calls_list = new wxDataViewListCtrl(Panel5,ID_CUSTOM3,wxDefaultPosition,wxDefaultSize,wxDV_SINGLE|wxDV_ROW_LINES,wxDefaultValidator);
    FlexGridSizer5->Add(m_calls_list, 1, wxALL|wxEXPAND, 5);
    Panel5->SetSizer(FlexGridSizer5);
    FlexGridSizer5->Fit(Panel5);
    FlexGridSizer5->SetSizeHints(Panel5);
    FlexGridSizer2->Add(Panel5, 1, wxALL|wxEXPAND, 5);
    Panel2->SetSizer(FlexGridSizer2);
    FlexGridSizer2->Fit(Panel2);
    FlexGridSizer2->SetSizeHints(Panel2);
    Panel3 = new wxPanel(m_tabs, ID_PANEL3, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL, _T("ID_PANEL3"));
    FlexGridSizer3 = new wxFlexGridSizer(0, 3, 0, 0);
    FlexGridSizer3->AddGrowableCol(0);
    FlexGridSizer3->AddGrowableRow(0);
    Panel6 = new wxPanel(Panel3, ID_PANEL6, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL, _T("ID_PANEL6"));
    FlexGridSizer6 = new wxFlexGridSizer(0, 3, 0, 0);
    FlexGridSizer6->AddGrowableCol(0);
    FlexGridSizer6->AddGrowableRow(0);
    m_puts_list = new wxDataViewListCtrl(Panel6,ID_CUSTOM4,wxDefaultPosition,wxDefaultSize,wxDV_SINGLE|wxDV_ROW_LINES,wxDefaultValidator);
    FlexGridSizer6->Add(m_puts_list, 1, wxALL|wxEXPAND, 5);
    Panel6->SetSizer(FlexGridSizer6);
    FlexGridSizer6->Fit(Panel6);
    FlexGridSizer6->SetSizeHints(Panel6);
    FlexGridSizer3->Add(Panel6, 1, wxALL|wxEXPAND, 5);
    Panel3->SetSizer(FlexGridSizer3);
    FlexGridSizer3->Fit(Panel3);
    FlexGridSizer3->SetSizeHints(Panel3);
    m_tabs->AddPage(Panel7, _("Brokers"), false);
    m_tabs->AddPage(Panel1, _("Stocks"), false);
    m_tabs->AddPage(Panel2, _("Calls"), false);
    m_tabs->AddPage(Panel3, _("Puts"), false);
    BoxSizer1->Add(m_tabs, 1, wxALL|wxEXPAND, 0);
    SetSizer(BoxSizer1);
    MenuBar1 = new wxMenuBar();
    Menu1 = new wxMenu();
    m_menu_refresh = new wxMenuItem(Menu1, idFileRefresh, _("Refresh\tF5"), _("Reload displayed data"), wxITEM_NORMAL);
    Menu1->Append(m_menu_refresh);
    MenuItem1 = new wxMenuItem(Menu1, idFileQuit, _("Quit\tCtrl-Q"), _("Quit the application"), wxITEM_NORMAL);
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
    Menu4 = new wxMenu();
    m_menu_brokers_show = new wxMenuItem(Menu4, idBrokersShow, _("Show Brokers\tF1"), wxEmptyString, wxITEM_NORMAL);
    Menu4->Append(m_menu_brokers_show);
    m_menu_brokers_select = new wxMenuItem(Menu4, idBrokerChoose, _("All Brokers"), _("Current Broker"), wxITEM_NORMAL);
    Menu4->Append(m_menu_brokers_select);
    m_menu_brokers_new = new wxMenuItem(Menu4, idBrokerNew, _("New Broker\tF9"), wxEmptyString, wxITEM_NORMAL);
    Menu4->Append(m_menu_brokers_new);
    m_menu_brokers_edit = new wxMenuItem(Menu4, idBrokerEdit, _("Edit Broker"), wxEmptyString, wxITEM_NORMAL);
    Menu4->Append(m_menu_brokers_edit);
    MenuBar1->Append(Menu4, _("Brokers"));
    Menu5 = new wxMenu();
    m_menu_stocks_show = new wxMenuItem(Menu5, idStocksShow, _("Show Stocks\tF2"), wxEmptyString, wxITEM_NORMAL);
    Menu5->Append(m_menu_stocks_show);
    m_menu_stocks_new = new wxMenuItem(Menu5, idStockNew, _("New Stock\tF10"), wxEmptyString, wxITEM_NORMAL);
    Menu5->Append(m_menu_stocks_new);
    m_menu_stocks_edit = new wxMenuItem(Menu5, idStockEdit, _("Edit Stock"), wxEmptyString, wxITEM_NORMAL);
    Menu5->Append(m_menu_stocks_edit);
    MenuBar1->Append(Menu5, _("Stocks"));
    Menu6 = new wxMenu();
    m_menu_calls_show = new wxMenuItem(Menu6, idCallsShow, _("Show Calls\tF3"), wxEmptyString, wxITEM_NORMAL);
    Menu6->Append(m_menu_calls_show);
    m_menu_calls_new = new wxMenuItem(Menu6, idCallNew, _("New Call\tF11"), wxEmptyString, wxITEM_NORMAL);
    Menu6->Append(m_menu_calls_new);
    m_menu_calls_edit = new wxMenuItem(Menu6, idCallEdit, _("Edit Call"), wxEmptyString, wxITEM_NORMAL);
    Menu6->Append(m_menu_calls_edit);
    MenuBar1->Append(Menu6, _("Calls"));
    Menu7 = new wxMenu();
    m_menu_puts_show = new wxMenuItem(Menu7, idPutsshow, _("Show Puts\tF4"), wxEmptyString, wxITEM_NORMAL);
    Menu7->Append(m_menu_puts_show);
    m_menu_puts_new = new wxMenuItem(Menu7, idPutNew, _("New Put\tF12"), wxEmptyString, wxITEM_NORMAL);
    Menu7->Append(m_menu_puts_new);
    m_menu_puts_edit = new wxMenuItem(Menu7, idPutEdit, _("Edit Put"), wxEmptyString, wxITEM_NORMAL);
    Menu7->Append(m_menu_puts_edit);
    MenuBar1->Append(Menu7, _("Puts"));
    Menu2 = new wxMenu();
    MenuItem2 = new wxMenuItem(Menu2, idMenuAbout, _("About"), _("Show info about this application"), wxITEM_NORMAL);
    Menu2->Append(MenuItem2);
    MenuBar1->Append(Menu2, _("Help"));
    SetMenuBar(MenuBar1);
    m_status_bar = new wxStatusBar(this, ID_STATUSBAR1, 0, _T("ID_STATUSBAR1"));
    int __wxStatusBarWidths_1[1] = { -1 };
    int __wxStatusBarStyles_1[1] = { wxSB_NORMAL };
    m_status_bar->SetFieldsCount(1,__wxStatusBarWidths_1);
    m_status_bar->SetStatusStyles(1,__wxStatusBarStyles_1);
    SetStatusBar(m_status_bar);
    SetSizer(BoxSizer1);
    Layout();

    Connect(ID_NOTEBOOK1,wxEVT_COMMAND_NOTEBOOK_PAGE_CHANGED,(wxObjectEventFunction)&scptFrame::On_tabsPageChanged);
    Connect(idFileRefresh,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&scptFrame::On_menu_refreshSelected);
    Connect(idFileQuit,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&scptFrame::OnQuit);
    Connect(idBrokersShow,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&scptFrame::On_menu_brokers_showSelected);
    Connect(idBrokerChoose,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&scptFrame::On_menu_brokers_selectSelected);
    Connect(idBrokerNew,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&scptFrame::On_menu_brokers_newSelected);
    Connect(idBrokerEdit,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&scptFrame::On_menu_brokers_editSelected);
    Connect(idStocksShow,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&scptFrame::On_menu_stocks_showSelected);
    Connect(idStockNew,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&scptFrame::On_menu_stocks_newSelected);
    Connect(idStockEdit,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&scptFrame::On_menu_stocks_editSelected);
    Connect(idCallsShow,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&scptFrame::On_menu_calls_showSelected);
    Connect(idCallNew,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&scptFrame::On_menu_calls_newSelected);
    Connect(idCallEdit,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&scptFrame::On_menu_calls_editSelected);
    Connect(idPutsshow,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&scptFrame::On_menu_puts_showSelected);
    Connect(idPutNew,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&scptFrame::On_menu_puts_newSelected);
    Connect(idPutEdit,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&scptFrame::On_menu_puts_editSelected);
    Connect(idMenuAbout,wxEVT_COMMAND_MENU_SELECTED,(wxObjectEventFunction)&scptFrame::OnAbout);
    //*)

    SetupDataviews();
    SetIcon(app_icon());

    prefs::ReadSettings();
    // fill caches - can't be done during app init
    cache::CacheBrokers.Refresh();
    cache::CacheStocks.Refresh();
    ActivateBroker(prefs::active_broker);

    UpdateData();
    m_status_timer = new wxTimer(this);
    Bind(wxEVT_TIMER, &scptFrame::ClearStatus, this);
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

void scptFrame::SetupDataviews()
{
    m_brokers_list->AppendTextColumn("Name");
    m_brokers_list->AppendTextColumn("Site");
//    m_brokers_list->Bind(wxEVT_DATAVIEW_SELECTION_CHANGED, &scptFrame::On_brokers_select_changed, this);
//    m_brokers_list->Bind(wxEVT_DATAVIEW_ITEM_ACTIVATED, &scptFrame::On_brokers_edit, this);
    m_brokers_list->Bind(wxEVT_DATAVIEW_ITEM_ACTIVATED, &scptFrame::On_brokers_activate, this);

    m_stock_list->AppendTextColumn("Ticker");
    m_stock_list->AppendTextColumn("Name");
    m_stock_list->AppendTextColumn("Market");
//    m_stock_list->Bind(wxEVT_DATAVIEW_SELECTION_CHANGED, &scptFrame::On_stock_select_changed, this);
//    m_stock_list->Bind(wxEVT_DATAVIEW_ITEM_ACTIVATED, &scptFrame::On_stock_edit, this);

    m_calls_list->AppendTextColumn("ID", wxDATAVIEW_CELL_INERT, wxCOL_WIDTH_DEFAULT, wxALIGN_LEFT, wxDATAVIEW_COL_HIDDEN);
    m_calls_list->AppendTextColumn("Ticker");
    m_calls_list->AppendTextColumn("Broker");
    m_calls_list->AppendTextColumn("Happened");
    m_calls_list->AppendTextColumn("Expire");
    m_calls_list->AppendTextColumn("Qty");
    m_calls_list->AppendTextColumn("Price");
//    m_calls_list->Bind(wxEVT_DATAVIEW_SELECTION_CHANGED, &scptFrame::On_calls_select_change, this);
//    m_calls_list->Bind(wxEVT_DATAVIEW_ITEM_ACTIVATED, &scptFrame::On_calls_edit, this);

    m_puts_list->AppendTextColumn("ID", wxDATAVIEW_CELL_INERT, wxCOL_WIDTH_DEFAULT, wxALIGN_LEFT, wxDATAVIEW_COL_HIDDEN);
    m_puts_list->AppendTextColumn("Ticker");
    m_puts_list->AppendTextColumn("Broker");
    m_puts_list->AppendTextColumn("Happened");
    m_puts_list->AppendTextColumn("Expire");
    m_puts_list->AppendTextColumn("Qty");
    m_puts_list->AppendTextColumn("Price");
//    m_puts_list->Bind(wxEVT_DATAVIEW_SELECTION_CHANGED, &scptFrame::On_puts_select_change, this);
//    m_puts_list->Bind(wxEVT_DATAVIEW_ITEM_ACTIVATED, &scptFrame::On_puts_edit, this);
}

void scptFrame::ClearStatus(wxTimerEvent& event)
{
    m_status_bar->SetStatusText("");
}

void scptFrame::UpdateData()
{
    // to allow dialogs to refresh list of inserted data
    wxNotebookEvent e;
    On_tabsPageChanged(e);
}

void scptFrame::On_tabsPageChanged(wxNotebookEvent& event)
{
    int cur_page{0};
    cur_page = m_tabs->GetSelection();
    wxYield();

    switch (cur_page) {
    case TAB_BROKERS:
        RefreshBrokers();
        break;
    case TAB_STOCKS:
        RefreshStocks();
        break;
    case TAB_CALLS:
        RefreshCalls();
        break;
    case TAB_PUTS:
        RefreshPuts();
        break;
    default:
        m_tabs->SetSelection(TAB_BROKERS);
//        wxPrintf("Error: changing to overview.\n");
        break;
    }
}

void scptFrame::OnAbout(wxCommandEvent& event)
{
    AboutBox ab(this);
    ab.ShowModal();
}

void scptFrame::On_menu_refreshSelected(wxCommandEvent& event)
{
    cache::CacheBrokers.Refresh();
    cache::CacheStocks.Refresh();
    UpdateData();
}

void scptFrame::On_menu_brokers_showSelected(wxCommandEvent& event)
{
    m_tabs->SetSelection(TAB_BROKERS);
}

void scptFrame::On_menu_brokers_selectSelected(wxCommandEvent& event)
{
    SelectBroker sb{this};
    if(sb.ShowModal() == wxID_OK) {
        int idx = sb.m_broker_select->GetSelection();
        ActivateBroker(cache::CacheBrokers.broker_from_list_index(idx).name());
    }
}

void scptFrame::On_menu_brokers_newSelected(wxCommandEvent& event)
{
    DetailBroker* db = new DetailBroker(this);
    db->Show();
}

void scptFrame::On_menu_brokers_editSelected(wxCommandEvent& event)
{
    EditBroker();
}

//void scptFrame::On_brokers_select_changed(wxDataViewEvent& event)
//{
//    int sel_row{m_brokers_list->ItemToRow(event.GetItem())};
//    string broker_name{m_brokers_list->GetTextValue(sel_row, BRK_COL_NAME)};
//    cout << "Selected: " << broker_name << endl;
//}

//void scptFrame::On_brokers_edit(wxDataViewEvent& event)
//{
//    EditBroker();
//}

void scptFrame::On_brokers_activate(wxDataViewEvent& event)
{
    int sel_row{m_brokers_list->ItemToRow(event.GetItem())};
    string broker_name{m_brokers_list->GetTextValue(sel_row, BRK_COL_NAME)};
    ActivateBroker(broker_name);
}

void scptFrame::ActivateBroker(string brokname)
{
    prefs::active_broker = brokname;
    m_menu_brokers_select->SetItemLabel(brokname);
    SetTitle(prefs::app_name + " : " + brokname);
    prefs::SaveSettings();
    if(m_status_timer != nullptr) {
        m_status_bar->SetStatusText("Active Broker: " + brokname);
        m_status_timer->StartOnce(2000);
    }
}

void scptFrame::EditBroker()
{
    if(!m_brokers_list->HasSelection()) return;

    string broker_name{m_brokers_list->GetTextValue(m_brokers_list->GetSelectedRow(), BRK_COL_NAME)};
    DetailBroker* db = new DetailBroker(this);
    db->SetBroker(cache::CacheBrokers.id(broker_name));
    db->Show();
}

void scptFrame::RefreshBrokers()
{
    if(m_brokers_list->GetItemCount() > 0) {
        m_brokers_list->DeleteAllItems();
    }
    for(data::Broker b : cache::CacheBrokers.brokers_list()) {
        wxVector<wxVariant> row;
        row.push_back(wxVariant(b.name()));
        row.push_back(wxVariant(b.site()));
        // TODO add cols for outstanding calls/puts
        m_brokers_list->AppendItem(row);
    }
}

//void scptFrame::On_stock_select_changed(wxDataViewEvent& event)
//{
//    int sel_row{m_stock_list->ItemToRow(event.GetItem())};
//    string stock_ticker{m_stock_list->GetTextValue(sel_row, STK_COL_TICKER)};
//    string stock_name{m_stock_list->GetTextValue(sel_row, STK_COL_NAME)};
////    cout << "Selected: " << stock_ticker << ": " << stock_name << endl;
//}

//void scptFrame::On_stock_edit(wxDataViewEvent& event)
//{
//    EditStock();
//}

void scptFrame::On_menu_stocks_showSelected(wxCommandEvent& event)
{
    m_tabs->SetSelection(TAB_STOCKS);
}

void scptFrame::On_menu_stocks_newSelected(wxCommandEvent& event)
{
    DetailStock* ds = new DetailStock(this);
    ds->Show();
}

void scptFrame::On_menu_stocks_editSelected(wxCommandEvent& event)
{
    EditStock();
}

void scptFrame::EditStock()
{
    if(!m_stock_list->HasSelection()) return;

    string stock_ticker{m_stock_list->GetTextValue(m_stock_list->GetSelectedRow(), STK_COL_TICKER)};
    DetailStock* ds = new DetailStock(this);
    ds->SetStock(cache::CacheStocks.id(stock_ticker));
    ds->Show();
}

void scptFrame::RefreshStocks()
{
    if(m_stock_list->GetItemCount() > 0) {
        m_stock_list->DeleteAllItems();
    }
    for(data::Stock s : cache::CacheStocks.stock_list()) {
        wxVector<wxVariant> row;
        row.push_back(wxVariant(s.ticker()));
        row.push_back(wxVariant(s.name()));
        row.push_back(wxVariant(s.market()));
        // TODO add cols for outstanding calls/puts
        m_stock_list->AppendItem(row);
    }
}

void scptFrame::On_menu_calls_showSelected(wxCommandEvent& event)
{
    m_tabs->SetSelection(TAB_CALLS);
}

void scptFrame::On_menu_calls_newSelected(wxCommandEvent& event)
{
    DetailCall* dc = new DetailCall(this);
    dc->Show();
}

void scptFrame::On_menu_calls_editSelected(wxCommandEvent& event)
{
    EditCall();
}

//void scptFrame::On_calls_edit(wxDataViewEvent& event)
//{
//    EditCall();
//}

void scptFrame::EditCall()
{
    if(!m_calls_list->HasSelection()) return;

    int c_id{stoi(m_calls_list->GetTextValue(m_calls_list->GetSelectedRow(), CAL_COL_ID).ToStdString())};
    DetailCall* dc = new DetailCall(this);
    dc->SetCall(c_id);
    dc->Show();
}

//void scptFrame::On_calls_select_change(wxDataViewEvent& event)
//{
//    int sel_row{m_calls_list->ItemToRow(event.GetItem())};
//    string call_ticker{m_calls_list->GetTextValue(sel_row, CAL_COL_TICKER)};
//    string call_expire{m_calls_list->GetTextValue(sel_row, CAL_COL_EXPIRE)};
////    cout << "Call selected: " << call_ticker << ": " << call_expire << endl;
//}

void scptFrame::RefreshCalls()
{
    data::DBConn db;

    if(m_calls_list->GetItemCount() > 0) {
        m_calls_list->DeleteAllItems();
    }
    for(data::Call c: db.get_call_list()) {
        wxVector<wxVariant> row;
        row.push_back(wxVariant(to_string(c.id())));
        row.push_back(wxVariant(c.ticker()));
        row.push_back(wxVariant(cache::CacheBrokers.name(c.broker_id())));
        row.push_back(wxVariant(c.happened().substr(0,11)));
        row.push_back(wxVariant(c.expire().substr(0,11)));
        row.push_back(wxVariant(to_string(c.qty())));
        row.push_back(oemstr::double_to_string(c.price(), true));
        m_calls_list->AppendItem(row);
    }
}

//void scptFrame::On_puts_select_change(wxDataViewEvent& event)
//{
//    int sel_row{m_puts_list->ItemToRow(event.GetItem())};
//    string put_ticker{m_puts_list->GetTextValue(sel_row, PUT_COL_TICKER)};
//    string put_expire{m_puts_list->GetTextValue(sel_row, PUT_COL_EXPIRE)};
////    cout << "Put selected: " << put_ticker << ": " << put_expire << endl;
//}

void scptFrame::On_menu_puts_showSelected(wxCommandEvent& event)
{
    m_tabs->SetSelection(TAB_PUTS);
}

void scptFrame::On_menu_puts_newSelected(wxCommandEvent& event)
{
    DetailPut* dp = new DetailPut(this);
    dp->Show();
}

void scptFrame::On_menu_puts_editSelected(wxCommandEvent& event)
{
    EditPut();
}

//void scptFrame::On_puts_edit(wxDataViewEvent& event)
//{
//    EditPut();
//}

void scptFrame::EditPut()
{
    if(!m_puts_list->HasSelection()) return;

    int p_id{stoi(m_puts_list->GetTextValue(m_puts_list->GetSelectedRow(), PUT_COL_ID).ToStdString())};
    DetailPut* dp = new DetailPut(this);
    dp->SetPut(p_id);
    dp->Show();
}

void scptFrame::RefreshPuts()
{
    data::DBConn db;

    if(m_puts_list->GetItemCount() > 0) {
        m_puts_list->DeleteAllItems();
    }
    for(data::Put p: db.get_put_list()) {
        wxVector<wxVariant> row;
        row.push_back(wxVariant(to_string(p.id())));
        row.push_back(wxVariant(p.ticker()));
        row.push_back(wxVariant(cache::CacheBrokers.name(p.broker_id())));
        row.push_back(wxVariant(p.happened().substr(0,11)));
        row.push_back(wxVariant(p.expire().substr(0,11)));
        row.push_back(wxVariant(to_string(p.qty())));
        row.push_back(wxVariant(oemstr::double_to_string(p.price(), true)));
        m_puts_list->AppendItem(row);
    }
}
