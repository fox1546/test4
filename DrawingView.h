#pragma once

class CDrawingView : public CView
{
protected:
    CDrawingView();
    DECLARE_DYNCREATE(CDrawingView)

public:
    CDrawingDoc* GetDocument() const;
    virtual void OnDraw(CDC* pDC);
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

protected:
    virtual ~CDrawingView();

    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    afx_msg void OnToolsPen();
    afx_msg void OnToolsEraser();
    afx_msg void OnToolsColor();
    afx_msg void OnToolsLineWidth();
    afx_msg void OnUpdateToolsPen(CCmdUI* pCmdUI);
    afx_msg void OnUpdateToolsEraser(CCmdUI* pCmdUI);

    DECLARE_MESSAGE_MAP()

public:
    enum ToolType { PEN, ERASER };

    void CreateNewImage(int nWidth, int nHeight);
    BOOL LoadImage(LPCTSTR lpszPathName);
    BOOL SaveImage(LPCTSTR lpszPathName);

#ifdef _DEBUG
    virtual void AssertValid() const;
    virtual void Dump(CDumpContext& dc) const;
#endif

protected:
    ToolType m_eCurrentTool;
    COLORREF m_crPenColor;
    int m_nLineWidth;
    BOOL m_bIsDrawing;
    CPoint m_ptLastPoint;
    CBitmap* m_pBitmap;
    int m_nImageWidth;
    int m_nImageHeight;
    CString m_strCurrentPath;
    BOOL m_bHasImage;

    void InitBitmap(int nWidth, int nHeight);
    void FreeBitmap();
    void DrawLine(CPoint ptFrom, CPoint ptTo);
    void SetDocumentModified();
    int GetEncoderClsid(const WCHAR* format, CLSID* pClsid);
    void SaveAsBmp(LPCTSTR lpszPathName);
    void SaveAsJpg(LPCTSTR lpszPathName);
    void SaveAsPng(LPCTSTR lpszPathName);
};

#ifndef _DEBUG
inline CDrawingDoc* CDrawingView::GetDocument() const
   { return reinterpret_cast<CDrawingDoc*>(m_pDocument); }
#endif
