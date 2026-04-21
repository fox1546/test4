#pragma once

#ifndef __AFXWIN_H__
    #error "在包含此文件之前包含 'stdafx.h' 以生成 PCH"
#endif

#include "resource.h"

class CDrawingBoardApp : public CWinApp
{
public:
    CDrawingBoardApp();

public:
    virtual BOOL InitInstance();
    virtual int ExitInstance();

    DECLARE_MESSAGE_MAP()

protected:
    ULONG_PTR m_gdiplusToken;
    Gdiplus::GdiplusStartupInput m_gdiplusStartupInput;
};

extern CDrawingBoardApp theApp;
