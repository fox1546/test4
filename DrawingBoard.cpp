#include "stdafx.h"
#include "DrawingBoard.h"
#include "MainFrm.h"
#include "DrawingDoc.h"
#include "DrawingView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

BEGIN_MESSAGE_MAP(CDrawingBoardApp, CWinApp)
    ON_COMMAND(ID_APP_ABOUT, &CWinApp::OnAppAbout)
    ON_COMMAND(ID_FILE_NEW, &CWinApp::OnFileNew)
    ON_COMMAND(ID_FILE_OPEN, &CWinApp::OnFileOpen)
    ON_COMMAND(ID_FILE_PRINT_SETUP, &CWinApp::OnFilePrintSetup)
END_MESSAGE_MAP()

CDrawingBoardApp theApp;

CDrawingBoardApp::CDrawingBoardApp()
{
}

BOOL CDrawingBoardApp::InitInstance()
{
    Gdiplus::GdiplusStartup(&m_gdiplusToken, &m_gdiplusStartupInput, NULL);

    CWinApp::InitInstance();

    SetRegistryKey(_T("本地应用程序向导生成的本地应用程序"));
    LoadStdProfileSettings(4);

    CSingleDocTemplate* pDocTemplate;
    pDocTemplate = new CSingleDocTemplate(
        IDR_MAINFRAME,
        RUNTIME_CLASS(CDrawingDoc),
        RUNTIME_CLASS(CMainFrame),
        RUNTIME_CLASS(CDrawingView));
    if (!pDocTemplate)
        return FALSE;
    AddDocTemplate(pDocTemplate);

    EnableShellOpen();
    RegisterShellFileTypes(TRUE);

    CCommandLineInfo cmdInfo;
    ParseCommandLine(cmdInfo);

    if (!ProcessShellCommand(cmdInfo))
        return FALSE;

    m_pMainWnd->ShowWindow(SW_SHOW);
    m_pMainWnd->UpdateWindow();

    return TRUE;
}

int CDrawingBoardApp::ExitInstance()
{
    Gdiplus::GdiplusShutdown(m_gdiplusToken);
    return CWinApp::ExitInstance();
}
