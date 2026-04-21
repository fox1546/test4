#include "stdafx.h"
#include "DrawingBoard.h"
#include "NewImageDlg.h"

IMPLEMENT_DYNAMIC(CNewImageDlg, CDialog)

CNewImageDlg::CNewImageDlg(CWnd* pParent)
    : CDialog(CNewImageDlg::IDD, pParent)
    , m_nWidth(800)
    , m_nHeight(600)
{
}

CNewImageDlg::~CNewImageDlg()
{
}

void CNewImageDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_EDIT_WIDTH, m_nWidth);
    DDV_MinMaxInt(pDX, m_nWidth, 1, 10000);
    DDX_Text(pDX, IDC_EDIT_HEIGHT, m_nHeight);
    DDV_MinMaxInt(pDX, m_nHeight, 1, 10000);
}

BEGIN_MESSAGE_MAP(CNewImageDlg, CDialog)
END_MESSAGE_MAP()

BOOL CNewImageDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    return TRUE;
}
