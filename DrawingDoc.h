#pragma once

class CDrawingDoc : public CDocument
{
protected:
    CDrawingDoc();
    DECLARE_DYNCREATE(CDrawingDoc)

public:
    virtual BOOL OnNewDocument();
    virtual void Serialize(CArchive& ar);
    virtual BOOL OnSaveDocument(LPCTSTR lpszPathName);
    virtual BOOL OnOpenDocument(LPCTSTR lpszPathName);
    virtual BOOL SaveModified();

#ifdef _DEBUG
    virtual void AssertValid() const;
    virtual void Dump(CDumpContext& dc) const;
#endif

protected:
    virtual ~CDrawingDoc();

    DECLARE_MESSAGE_MAP()
};
