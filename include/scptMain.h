/*
 * scptMain.h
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

#ifndef SCPT_MAIN_H
#define SCPT_MAIN_H

#include <wx/dataview.h>
#include <wx/timer.h>

//(*Headers(scptFrame)
#include <wx/dataview.h>
#include <wx/frame.h>
#include <wx/menu.h>
#include <wx/notebook.h>
#include <wx/panel.h>
#include <wx/sizer.h>
#include <wx/statusbr.h>
//*)

enum TabID {
    TAB_BROKERS,
    TAB_STOCKS,
    TAB_CALLS,
    TAB_PUTS
    };

enum ColumnsBroker {
    BRK_COL_NAME,
    BRK_COL_SITE
};

enum ColumnsStock {
    STK_COL_TICKER,
    STK_COL_NAME,
    STK_COL_MARKET
};

enum ColumnsCalls {
    CAL_COL_ID,
    CAL_COL_TICKER,
    CAL_COL_BROKER,
    CAL_COL_HAPPENED,
    CAL_COL_EXPIRE,
    CAL_COL_QTY,
    CAL_COL_PRICE
};

enum ColumnsPuts {
    PUT_COL_ID,
    PUT_COL_TICKER,
    PUT_COL_BROKER,
    PUT_COL_HAPPENED,
    PUT_COL_EXPIRE,
    PUT_COL_QTY,
    PUT_COL_PRICE
};


using namespace std;

class scptFrame: public wxFrame
{
    public:

        scptFrame(const wxString& title);
        scptFrame(wxWindow* parent,wxWindowID id = -1, const wxPoint& pos=wxDefaultPosition,const wxSize& size=wxDefaultSize);
        virtual ~scptFrame();

        void UpdateData();
        void ClearStatus(wxTimerEvent& event);

    private:
        wxTimer* m_status_timer{nullptr};
        string m_active_broker;
        string m_active_stock;

        void SetupDataviews();

        void ActivateBroker(string brokname);
        void RefreshBrokers();
//        void On_brokers_select_changed(wxDataViewEvent& event);
//        void On_brokers_edit(wxDataViewEvent& event);
        void On_brokers_activate(wxDataViewEvent& event);
        void EditBroker();
        void RefreshStocks();
//        void On_stock_select_changed(wxDataViewEvent& event);
//        void On_stock_edit(wxDataViewEvent& event);
        void EditStock();
        void RefreshCalls();
//        void On_calls_select_change(wxDataViewEvent& event);
//        void On_calls_edit(wxDataViewEvent& event);
        void EditCall();
        void RefreshPuts();
//        void On_puts_select_change(wxDataViewEvent& event);
//        void On_puts_edit(wxDataViewEvent& event);
        void EditPut();

        //(*Handlers(scptFrame)
        void OnQuit(wxCommandEvent& event);
        void OnAbout(wxCommandEvent& event);
        void On_menu_refreshSelected(wxCommandEvent& event);
        void On_tabsPageChanged(wxNotebookEvent& event);
        void On_menu_brokers_showSelected(wxCommandEvent& event);
        void On_menu_brokers_newSelected(wxCommandEvent& event);
        void On_menu_stocks_showSelected(wxCommandEvent& event);
        void On_menu_stocks_newSelected(wxCommandEvent& event);
        void On_menu_calls_showSelected(wxCommandEvent& event);
        void On_menu_calls_newSelected(wxCommandEvent& event);
        void On_menu_puts_showSelected(wxCommandEvent& event);
        void On_menu_puts_newSelected(wxCommandEvent& event);
        void On_menu_brokers_selectSelected(wxCommandEvent& event);
        void On_menu_brokers_editSelected(wxCommandEvent& event);
        void On_menu_stocks_editSelected(wxCommandEvent& event);
        void On_menu_calls_editSelected(wxCommandEvent& event);
        void On_menu_puts_editSelected(wxCommandEvent& event);
        //*)

        //(*Identifiers(scptFrame)
        static const long ID_CUSTOM2;
        static const long ID_PANEL8;
        static const long ID_PANEL7;
        static const long ID_CUSTOM1;
        static const long ID_PANEL4;
        static const long ID_PANEL1;
        static const long ID_CUSTOM3;
        static const long ID_PANEL5;
        static const long ID_PANEL2;
        static const long ID_CUSTOM4;
        static const long ID_PANEL6;
        static const long ID_PANEL3;
        static const long ID_NOTEBOOK1;
        static const long idFileRefresh;
        static const long idFileQuit;
        static const long idEditUndo;
        static const long idEditCut;
        static const long idEditCopy;
        static const long idEditPaste;
        static const long idEditPrefs;
        static const long idBrokersShow;
        static const long idBrokerChoose;
        static const long idBrokerNew;
        static const long idBrokerEdit;
        static const long idStocksShow;
        static const long idStockNew;
        static const long idStockEdit;
        static const long idCallsShow;
        static const long idCallNew;
        static const long idCallEdit;
        static const long idPutsshow;
        static const long idPutNew;
        static const long idPutEdit;
        static const long idMenuAbout;
        static const long ID_STATUSBAR1;
        //*)

        //(*Declarations(scptFrame)
        wxDataViewListCtrl* m_brokers_list;
        wxDataViewListCtrl* m_calls_list;
        wxDataViewListCtrl* m_puts_list;
        wxDataViewListCtrl* m_stock_list;
        wxMenu* Menu3;
        wxMenu* Menu4;
        wxMenu* Menu5;
        wxMenu* Menu6;
        wxMenu* Menu7;
        wxMenuItem* MenuItem3;
        wxMenuItem* MenuItem4;
        wxMenuItem* MenuItem5;
        wxMenuItem* MenuItem6;
        wxMenuItem* MenuItem7;
        wxMenuItem* m_menu_brokers_edit;
        wxMenuItem* m_menu_brokers_new;
        wxMenuItem* m_menu_brokers_select;
        wxMenuItem* m_menu_brokers_show;
        wxMenuItem* m_menu_calls_edit;
        wxMenuItem* m_menu_calls_new;
        wxMenuItem* m_menu_calls_show;
        wxMenuItem* m_menu_puts_edit;
        wxMenuItem* m_menu_puts_new;
        wxMenuItem* m_menu_puts_show;
        wxMenuItem* m_menu_refresh;
        wxMenuItem* m_menu_stocks_edit;
        wxMenuItem* m_menu_stocks_new;
        wxMenuItem* m_menu_stocks_show;
        wxNotebook* m_tabs;
        wxPanel* Panel1;
        wxPanel* Panel2;
        wxPanel* Panel3;
        wxPanel* Panel4;
        wxPanel* Panel5;
        wxPanel* Panel6;
        wxPanel* Panel7;
        wxPanel* Panel8;
        wxStatusBar* m_status_bar;
        //*)

        DECLARE_EVENT_TABLE()
};

#endif // SCPT_MAIN_H
