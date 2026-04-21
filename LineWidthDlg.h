#pragma once

#include "resource.h"

class CLineWidthDlg : public CDialog
{
    DECLARE_DYNAMIC(CLineWidthDlg)

public:
    CLineWidthDlg(CWnd* pParent = NULL);
    virtual ~CLineWidthDlg();

    enum { IDD = IDD_LINE_WIDTH };

    int m_nLineWidth;

protected:
    virtual void DoDataExchange(CDataExchange* pDX);

    DECLARE_MESSAGE_MAP()
public:
    virtual BOOL OnInitDialog();
};
