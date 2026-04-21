#pragma once

#ifndef __AFXWIN_H__
    #error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"

class CDrawingBoardApp : public CWinApp
{
public:
    CDrawingBoardApp();

public:
    virtual BOOL InitInstance();
    virtual int ExitInstance();
    afx_msg void OnAppAbout();

    DECLARE_MESSAGE_MAP()

protected:
    ULONG_PTR m_gdiplusToken;
    Gdiplus::GdiplusStartupInput m_gdiplusStartupInput;
};

extern CDrawingBoardApp theApp;
