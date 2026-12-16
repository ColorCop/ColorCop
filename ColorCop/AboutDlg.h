// Copyright (c) 2024 Jay Prall
// SPDX-License-Identifier: MIT
// AboutDlg.h : header file for the About dialog
//
#pragma once

#include "pch.h"
#include "resource.h"

class CAboutDlg : public CDialog {
     public:
    CAboutDlg();

    enum { IDD = IDD_ABOUTBOX };

     protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();

    afx_msg void OnLinkClicked(NMHDR* pNMHDR, LRESULT* pResult);

    DECLARE_MESSAGE_MAP()
};
