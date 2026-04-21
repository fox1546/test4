#include "stdafx.h"
#include "DrawingBoard.h"
#include "DrawingDoc.h"
#include "DrawingView.h"
#include "LineWidthDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

IMPLEMENT_DYNCREATE(CDrawingView, CView)

BEGIN_MESSAGE_MAP(CDrawingView, CView)
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONUP()
    ON_WM_MOUSEMOVE()
    ON_WM_ERASEBKGND()
    ON_COMMAND(ID_TOOLS_PEN, &CDrawingView::OnToolsPen)
    ON_COMMAND(ID_TOOLS_ERASER, &CDrawingView::OnToolsEraser)
    ON_COMMAND(ID_TOOLS_COLOR, &CDrawingView::OnToolsColor)
    ON_COMMAND(ID_TOOLS_LINE_WIDTH, &CDrawingView::OnToolsLineWidth)
    ON_UPDATE_COMMAND_UI(ID_TOOLS_PEN, &CDrawingView::OnUpdateToolsPen)
    ON_UPDATE_COMMAND_UI(ID_TOOLS_ERASER, &CDrawingView::OnUpdateToolsEraser)
END_MESSAGE_MAP()

CDrawingView::CDrawingView()
{
    m_eCurrentTool = PEN;
    m_crPenColor = RGB(0, 0, 0);
    m_nLineWidth = 3;
    m_bIsDrawing = FALSE;
    m_pBitmap = NULL;
    m_nImageWidth = 0;
    m_nImageHeight = 0;
    m_bHasImage = FALSE;
}

CDrawingView::~CDrawingView()
{
    FreeBitmap();
}

void CDrawingView::FreeBitmap()
{
    if (m_pBitmap != NULL)
    {
        delete m_pBitmap;
        m_pBitmap = NULL;
    }
}

void CDrawingView::InitBitmap(int nWidth, int nHeight)
{
    FreeBitmap();

    m_nImageWidth = nWidth;
    m_nImageHeight = nHeight;
    m_bHasImage = TRUE;

    m_pBitmap = new CBitmap();

    CWindowDC dc(this);
    m_pBitmap->CreateCompatibleBitmap(&dc, nWidth, nHeight);

    CDC memDC;
    memDC.CreateCompatibleDC(&dc);
    CBitmap* pOldBitmap = memDC.SelectObject(m_pBitmap);

    memDC.FillSolidRect(0, 0, nWidth, nHeight, RGB(255, 255, 255));

    memDC.SelectObject(pOldBitmap);
}

void CDrawingView::CreateNewImage(int nWidth, int nHeight)
{
    InitBitmap(nWidth, nHeight);
    m_strCurrentPath = _T("");
    Invalidate();
}

BOOL CDrawingView::LoadImage(LPCTSTR lpszPathName)
{
    FreeBitmap();

    Gdiplus::Bitmap* pGdiBitmap = Gdiplus::Bitmap::FromFile(lpszPathName);
    if (pGdiBitmap == NULL)
        return FALSE;

    if (pGdiBitmap->GetLastStatus() != Gdiplus::Ok)
    {
        delete pGdiBitmap;
        return FALSE;
    }

    m_nImageWidth = pGdiBitmap->GetWidth();
    m_nImageHeight = pGdiBitmap->GetHeight();
    m_bHasImage = TRUE;

    CWindowDC dc(this);
    m_pBitmap = new CBitmap();
    m_pBitmap->CreateCompatibleBitmap(&dc, m_nImageWidth, m_nImageHeight);

    CDC memDC;
    memDC.CreateCompatibleDC(&dc);
    CBitmap* pOldBitmap = memDC.SelectObject(m_pBitmap);

    Gdiplus::Graphics graphics(memDC.m_hDC);
    graphics.DrawImage(pGdiBitmap, 0, 0, m_nImageWidth, m_nImageHeight);

    memDC.SelectObject(pOldBitmap);

    delete pGdiBitmap;
    m_strCurrentPath = lpszPathName;
    Invalidate();

    return TRUE;
}

int CDrawingView::GetEncoderClsid(const WCHAR* format, CLSID* pClsid)
{
    UINT num = 0;
    UINT size = 0;

    Gdiplus::ImageCodecInfo* pImageCodecInfo = NULL;

    Gdiplus::GetImageEncodersSize(&num, &size);
    if (size == 0)
        return -1;

    pImageCodecInfo = (Gdiplus::ImageCodecInfo*)(malloc(size));
    if (pImageCodecInfo == NULL)
        return -1;

    GetImageEncoders(num, size, pImageCodecInfo);

    for (UINT j = 0; j < num; ++j)
    {
        if (wcscmp(pImageCodecInfo[j].MimeType, format) == 0)
        {
            *pClsid = pImageCodecInfo[j].Clsid;
            free(pImageCodecInfo);
            return j;
        }
    }

    free(pImageCodecInfo);
    return -1;
}

void CDrawingView::SaveAsBmp(LPCTSTR lpszPathName)
{
    if (m_pBitmap == NULL)
        return;

    CWindowDC dc(this);
    CDC memDC;
    memDC.CreateCompatibleDC(&dc);
    CBitmap* pOldBitmap = memDC.SelectObject(m_pBitmap);

    BITMAP bmpInfo;
    m_pBitmap->GetBitmap(&bmpInfo);

    BITMAPINFOHEADER bi = { 0 };
    bi.biSize = sizeof(BITMAPINFOHEADER);
    bi.biWidth = m_nImageWidth;
    bi.biHeight = -m_nImageHeight;
    bi.biPlanes = 1;
    bi.biBitCount = 24;
    bi.biCompression = BI_RGB;

    DWORD dwBitmapSize = ((m_nImageWidth * 3 + 3) & ~3) * m_nImageHeight;

    BITMAPFILEHEADER bf = { 0 };
    bf.bfType = 0x4D42;
    bf.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
    bf.bfSize = bf.bfOffBits + dwBitmapSize;

    HGLOBAL hGlobal = GlobalAlloc(GMEM_MOVEABLE, dwBitmapSize);
    LPVOID pBits = GlobalLock(hGlobal);

    GetDIBits(memDC.m_hDC, (HBITMAP)*m_pBitmap, 0, m_nImageHeight, pBits,
        (BITMAPINFO*)&bi, DIB_RGB_COLORS);

    CFile file;
    if (file.Open(lpszPathName, CFile::modeCreate | CFile::modeWrite))
    {
        file.Write(&bf, sizeof(BITMAPFILEHEADER));
        file.Write(&bi, sizeof(BITMAPINFOHEADER));
        file.Write(pBits, dwBitmapSize);
        file.Close();
    }

    GlobalUnlock(hGlobal);
    GlobalFree(hGlobal);

    memDC.SelectObject(pOldBitmap);
}

void CDrawingView::SaveAsJpg(LPCTSTR lpszPathName)
{
    if (m_pBitmap == NULL)
        return;

    CWindowDC dc(this);
    CDC memDC;
    memDC.CreateCompatibleDC(&dc);
    CBitmap* pOldBitmap = memDC.SelectObject(m_pBitmap);

    BITMAP bm;
    m_pBitmap->GetBitmap(&bm);
    
    BITMAPINFOHEADER bi = {0};
    bi.biSize = sizeof(BITMAPINFOHEADER);
    bi.biWidth = m_nImageWidth;
    bi.biHeight = -m_nImageHeight;
    bi.biPlanes = 1;
    bi.biBitCount = 32;
    bi.biCompression = BI_RGB;

    DWORD dwSize = ((m_nImageWidth * 4 + 3) & ~3) * m_nImageHeight;
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, dwSize);
    LPVOID pBits = GlobalLock(hMem);
    
    GetDIBits(memDC.m_hDC, (HBITMAP)*m_pBitmap, 0, m_nImageHeight, pBits, (BITMAPINFO*)&bi, DIB_RGB_COLORS);

    Gdiplus::Bitmap bitmap(m_nImageWidth, m_nImageHeight, m_nImageWidth * 4, PixelFormat32bppARGB, (BYTE*)pBits);
    CLSID clsid;
    GetEncoderClsid(L"image/jpeg", &clsid);

    CStringW strPath(lpszPathName);
    bitmap.Save(strPath, &clsid, NULL);

    GlobalUnlock(hMem);
    GlobalFree(hMem);
    memDC.SelectObject(pOldBitmap);
}

void CDrawingView::SaveAsPng(LPCTSTR lpszPathName)
{
    if (m_pBitmap == NULL)
        return;

    CWindowDC dc(this);
    CDC memDC;
    memDC.CreateCompatibleDC(&dc);
    CBitmap* pOldBitmap = memDC.SelectObject(m_pBitmap);

    BITMAPINFOHEADER bi = {0};
    bi.biSize = sizeof(BITMAPINFOHEADER);
    bi.biWidth = m_nImageWidth;
    bi.biHeight = -m_nImageHeight;
    bi.biPlanes = 1;
    bi.biBitCount = 32;
    bi.biCompression = BI_RGB;

    DWORD dwSize = ((m_nImageWidth * 4 + 3) & ~3) * m_nImageHeight;
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, dwSize);
    LPVOID pBits = GlobalLock(hMem);
    
    GetDIBits(memDC.m_hDC, (HBITMAP)*m_pBitmap, 0, m_nImageHeight, pBits, (BITMAPINFO*)&bi, DIB_RGB_COLORS);

    Gdiplus::Bitmap bitmap(m_nImageWidth, m_nImageHeight, m_nImageWidth * 4, PixelFormat32bppARGB, (BYTE*)pBits);
    CLSID clsid;
    GetEncoderClsid(L"image/png", &clsid);

    CStringW strPath(lpszPathName);
    bitmap.Save(strPath, &clsid, NULL);

    GlobalUnlock(hMem);
    GlobalFree(hMem);
    memDC.SelectObject(pOldBitmap);
}

BOOL CDrawingView::SaveImage(LPCTSTR lpszPathName)
{
    if (m_pBitmap == NULL)
        return FALSE;

    CString strPath = lpszPathName;
    strPath.MakeLower();

    if (strPath.Right(4) == _T(".jpg") || strPath.Right(4) == _T(".jpeg"))
    {
        SaveAsJpg(lpszPathName);
    }
    else if (strPath.Right(4) == _T(".png"))
    {
        SaveAsPng(lpszPathName);
    }
    else
    {
        SaveAsBmp(lpszPathName);
    }

    m_strCurrentPath = lpszPathName;
    return TRUE;
}

void CDrawingView::OnDraw(CDC* pDC)
{
    if (m_pBitmap == NULL || !m_bHasImage)
        return;

    CDC memDC;
    memDC.CreateCompatibleDC(pDC);
    CBitmap* pOldBitmap = memDC.SelectObject(m_pBitmap);

    pDC->BitBlt(0, 0, m_nImageWidth, m_nImageHeight, &memDC, 0, 0, SRCCOPY);

    memDC.SelectObject(pOldBitmap);
}

BOOL CDrawingView::PreCreateWindow(CREATESTRUCT& cs)
{
    return CView::PreCreateWindow(cs);
}

CDrawingDoc* CDrawingView::GetDocument() const
{
    ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CDrawingDoc)));
    return (CDrawingDoc*)m_pDocument;
}

void CDrawingView::OnLButtonDown(UINT nFlags, CPoint point)
{
    if (!m_bHasImage || m_pBitmap == NULL)
    {
        CView::OnLButtonDown(nFlags, point);
        return;
    }

    if (point.x < 0 || point.x >= m_nImageWidth ||
        point.y < 0 || point.y >= m_nImageHeight)
    {
        CView::OnLButtonDown(nFlags, point);
        return;
    }

    m_bIsDrawing = TRUE;
    m_ptLastPoint = point;
    SetCapture();

    CView::OnLButtonDown(nFlags, point);
}

void CDrawingView::OnLButtonUp(UINT nFlags, CPoint point)
{
    if (m_bIsDrawing)
    {
        m_bIsDrawing = FALSE;
        ReleaseCapture();
        SetDocumentModified();
    }

    CView::OnLButtonUp(nFlags, point);
}

void CDrawingView::OnMouseMove(UINT nFlags, CPoint point)
{
    if (m_bIsDrawing && m_pBitmap != NULL)
    {
        if (m_eCurrentTool == PEN)
        {
            if (point.x >= 0 && point.x < m_nImageWidth &&
                point.y >= 0 && point.y < m_nImageHeight)
            {
                DrawLine(m_ptLastPoint, point);
                m_ptLastPoint = point;
            }
        }
        else if (m_eCurrentTool == ERASER)
        {
            CWindowDC dc(this);
            CDC memDC;
            memDC.CreateCompatibleDC(&dc);
            CBitmap* pOldBitmap = memDC.SelectObject(m_pBitmap);

            int nHalfSize = m_nLineWidth / 2;
            CRect rect(point.x - nHalfSize, point.y - nHalfSize,
                        point.x + nHalfSize, point.y + nHalfSize);
            memDC.FillSolidRect(&rect, RGB(255, 255, 255));

            memDC.SelectObject(pOldBitmap);

            Invalidate();
        }
    }

    CView::OnMouseMove(nFlags, point);
}

void CDrawingView::DrawLine(CPoint ptFrom, CPoint ptTo)
{
    if (m_pBitmap == NULL)
        return;

    CWindowDC dc(this);
    CDC memDC;
    memDC.CreateCompatibleDC(&dc);
    CBitmap* pOldBitmap = memDC.SelectObject(m_pBitmap);

    CPen pen(PS_SOLID, m_nLineWidth, m_crPenColor);
    CPen* pOldPen = memDC.SelectObject(&pen);

    memDC.MoveTo(ptFrom);
    memDC.LineTo(ptTo);

    memDC.SelectObject(pOldPen);
    memDC.SelectObject(pOldBitmap);

    CRect rect;
    rect.SetRectEmpty();
    rect.UnionRect(rect, CRect(ptFrom.x - m_nLineWidth, ptFrom.y - m_nLineWidth,
                                ptFrom.x + m_nLineWidth, ptFrom.y + m_nLineWidth));
    rect.UnionRect(rect, CRect(ptTo.x - m_nLineWidth, ptTo.y - m_nLineWidth,
                                ptTo.x + m_nLineWidth, ptTo.y + m_nLineWidth));
    InvalidateRect(&rect);
}

BOOL CDrawingView::OnEraseBkgnd(CDC* pDC)
{
    return TRUE;
}

void CDrawingView::OnToolsPen()
{
    m_eCurrentTool = PEN;
}

void CDrawingView::OnToolsEraser()
{
    m_eCurrentTool = ERASER;
}

void CDrawingView::OnUpdateToolsPen(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(m_eCurrentTool == PEN);
}

void CDrawingView::OnUpdateToolsEraser(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(m_eCurrentTool == ERASER);
}

void CDrawingView::OnToolsColor()
{
    CColorDialog dlg(m_crPenColor);
    if (dlg.DoModal() == IDOK)
    {
        m_crPenColor = dlg.GetColor();
    }
}

void CDrawingView::OnToolsLineWidth()
{
    CLineWidthDlg dlg;
    dlg.m_nLineWidth = m_nLineWidth;
    if (dlg.DoModal() == IDOK)
    {
        m_nLineWidth = dlg.m_nLineWidth;
        if (m_nLineWidth < 1)
            m_nLineWidth = 1;
        if (m_nLineWidth > 100)
            m_nLineWidth = 100;
    }
}

void CDrawingView::SetDocumentModified()
{
    CDrawingDoc* pDoc = GetDocument();
    if (pDoc != NULL)
    {
        pDoc->SetModifiedFlag(TRUE);
    }
}

#ifdef _DEBUG
void CDrawingView::AssertValid() const
{
    CView::AssertValid();
}

void CDrawingView::Dump(CDumpContext& dc) const
{
    CView::Dump(dc);
}
#endif
