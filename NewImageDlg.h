#pragma once

#include "resource.h"

class CNewImageDlg : public CDialog
{
    DECLARE_DYNAMIC(CNewImageDlg)

public:
    CNewImageDlg(CWnd* pParent = NULL);
    virtual ~CNewImageDlg();

    enum { IDD = IDD_NEW_IMAGE };

    int m_nWidth;
    int m_nHeight;

protected:
    virtual void DoDataExchange(CDataExchange* pDX);

    DECLARE_MESSAGE_MAP()
public:
    virtual BOOL OnInitDialog();
};
