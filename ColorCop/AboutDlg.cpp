// Copyright (c) 2024 Jay Prall
// SPDX-License-Identifier: MIT
// AboutDlg.cpp : implementation file for the About dialog
//

#include "pch.h"
#include "AboutDlg.h"
#include "resource.h"

#include <shellapi.h>

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
    ON_NOTIFY(NM_CLICK, IDC_LINK, &CAboutDlg::OnLinkClicked)
    ON_NOTIFY(NM_RETURN, IDC_LINK, &CAboutDlg::OnLinkClicked)
    ON_NOTIFY(NM_CLICK, IDC_MAILLINK, &CAboutDlg::OnLinkClicked)
    ON_NOTIFY(NM_RETURN, IDC_MAILLINK, &CAboutDlg::OnLinkClicked)
END_MESSAGE_MAP()

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD) {
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX) {
    CDialog::DoDataExchange(pDX);
}

BOOL CAboutDlg::OnInitDialog() {
    CDialog::OnInitDialog();
    return TRUE;
}

// cppcheck-suppress constParameterPointer
void CAboutDlg::OnLinkClicked(NMHDR* pNMHDR, LRESULT* pResult) {
    const auto* pLink = reinterpret_cast<const NMLINK*>(pNMHDR);

    const CString url = pLink->item.szUrl;

    if (url.Left(8).CompareNoCase(L"https://") == 0 ||
        url.Left(7).CompareNoCase(L"mailto:") == 0) {
        ShellExecute(
            GetSafeHwnd(),
            L"open",
            url,
            nullptr,
            nullptr,
            SW_SHOWNORMAL);
    }

    *pResult = 0;
}
