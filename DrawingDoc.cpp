#include "stdafx.h"
#include "DrawingBoard.h"
#include "DrawingDoc.h"
#include "DrawingView.h"
#include "NewImageDlg.h"
#include <gdiplus.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

IMPLEMENT_DYNCREATE(CDrawingDoc, CDocument)

BEGIN_MESSAGE_MAP(CDrawingDoc, CDocument)
END_MESSAGE_MAP()

CDrawingDoc::CDrawingDoc()
{
}

CDrawingDoc::~CDrawingDoc()
{
}

BOOL CDrawingDoc::OnNewDocument()
{
    if (!CDocument::OnNewDocument())
        return FALSE;

    CNewImageDlg dlg;
    if (dlg.DoModal() != IDOK)
        return FALSE;

    POSITION pos = GetFirstViewPosition();
    if (pos != NULL)
    {
        CDrawingView* pView = (CDrawingView*)GetNextView(pos);
        pView->CreateNewImage(dlg.m_nWidth, dlg.m_nHeight);
    }

    SetModifiedFlag(FALSE);
    return TRUE;
}

BOOL CDrawingDoc::OnOpenDocument(LPCTSTR lpszPathName)
{
    if (!CDocument::OnOpenDocument(lpszPathName))
        return FALSE;

    POSITION pos = GetFirstViewPosition();
    if (pos != NULL)
    {
        CDrawingView* pView = (CDrawingView*)GetNextView(pos);
        if (!pView->LoadImage(lpszPathName))
            return FALSE;
    }

    SetModifiedFlag(FALSE);
    SetPathName(lpszPathName, FALSE);
    return TRUE;
}

BOOL CDrawingDoc::OnSaveDocument(LPCTSTR lpszPathName)
{
    POSITION pos = GetFirstViewPosition();
    if (pos != NULL)
    {
        CDrawingView* pView = (CDrawingView*)GetNextView(pos);
        if (!pView->SaveImage(lpszPathName))
            return FALSE;
    }

    SetModifiedFlag(FALSE);
    return TRUE;
}

BOOL CDrawingDoc::SaveModified()
{
    if (!IsModified())
        return TRUE;

    CString strPathName = GetPathName();
    if (strPathName.IsEmpty())
    {
        CString strFilter;
        strFilter = _T("Bitmap Files (*.bmp)|*.bmp|")
                    _T("JPEG Files (*.jpg)|*.jpg|")
                    _T("PNG Files (*.png)|*.png|")
                    _T("All Files (*.*)|*.*||");

        CFileDialog dlg(FALSE, _T("bmp"), NULL,
            OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
            strFilter, NULL);

        if (dlg.DoModal() != IDOK)
            return FALSE;

        strPathName = dlg.GetPathName();
    }

    return OnSaveDocument(strPathName);
}

void CDrawingDoc::Serialize(CArchive& ar)
{
    if (ar.IsStoring())
    {
    }
    else
    {
    }
}

#ifdef _DEBUG
void CDrawingDoc::AssertValid() const
{
    CDocument::AssertValid();
}

void CDrawingDoc::Dump(CDumpContext& dc) const
{
    CDocument::Dump(dc);
}
#endif
