#include "stdafx.h"
#include "DrawingBoard.h"
#include "NewImageDlg.h"

IMPLEMENT_DYNAMIC(CNewImageDlg, CDialogEx)

CNewImageDlg::CNewImageDlg(CWnd* pParent)
    : CDialogEx(CNewImageDlg::IDD, pParent)
    , m_nWidth(800)
    , m_nHeight(600)
{
}

CNewImageDlg::~CNewImageDlg()
{
}

void CNewImageDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_EDIT_WIDTH, m_nWidth);
    DDV_MinMaxInt(pDX, m_nWidth, 1, 10000);
    DDX_Text(pDX, IDC_EDIT_HEIGHT, m_nHeight);
    DDV_MinMaxInt(pDX, m_nHeight, 1, 10000);
}

BEGIN_MESSAGE_MAP(CNewImageDlg, CDialogEx)
END_MESSAGE_MAP()

BOOL CNewImageDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    return TRUE;
}
