#include "stdafx.h"
#include "DrawingBoard.h"
#include "LineWidthDlg.h"

IMPLEMENT_DYNAMIC(CLineWidthDlg, CDialogEx)

CLineWidthDlg::CLineWidthDlg(CWnd* pParent)
    : CDialogEx(CLineWidthDlg::IDD, pParent)
    , m_nLineWidth(3)
{
}

CLineWidthDlg::~CLineWidthDlg()
{
}

void CLineWidthDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_EDIT_LINE_WIDTH, m_nLineWidth);
    DDV_MinMaxInt(pDX, m_nLineWidth, 1, 100);
}

BEGIN_MESSAGE_MAP(CLineWidthDlg, CDialogEx)
END_MESSAGE_MAP()

BOOL CLineWidthDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    return TRUE;
}
