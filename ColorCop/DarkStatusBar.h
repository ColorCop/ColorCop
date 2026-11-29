// Copyright (c) 2024 Jay Prall
// SPDX-License-Identifier: MIT

#pragma once

class CDarkStatusBar : public CStatusBarCtrl {
    DECLARE_DYNAMIC(CDarkStatusBar)
     public:
    void SetTheme(bool dark);

     protected:
    COLORREF m_clrBack = RGB(240, 240, 240);
    COLORREF m_clrText = RGB(0, 0, 0);

    afx_msg void OnPaint();
    DECLARE_MESSAGE_MAP()
};
