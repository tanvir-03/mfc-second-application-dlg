// CEmployeeDlg.cpp : implementation file
//

#include "pch.h"
#include "MFCSecondApplication.h"
#include "afxdialogex.h"
#include "CEmployeeDlg.h"


// CEmployeeDlg dialog

IMPLEMENT_DYNAMIC(CEmployeeDlg, CDialogEx)

CEmployeeDlg::CEmployeeDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_EMPLOYEE, pParent)
	, m_strEmpID(_T(""))
	, m_strName(_T(""))
	, m_strDept(_T(""))
	, m_bIsFullTime(FALSE)
{

}

CEmployeeDlg::~CEmployeeDlg()
{
}

void CEmployeeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_EMPID, m_strEmpID);
	DDV_MaxChars(pDX, m_strEmpID, 10);

	DDX_Text(pDX, IDC_EDIT_NAME, m_strName);
	DDV_MaxChars(pDX, m_strName, 50);

	DDX_CBString(pDX, IDC_COMBO_DEPT, m_strDept);
	DDX_Check(pDX, IDC_CHECK_FULLTIME, m_bIsFullTime);

    if (pDX->m_bSaveAndValidate)
    {
        if (m_strEmpID.IsEmpty())
        {
            AfxMessageBox(_T("Employee ID cannot be empty."));
            pDX->PrepareEditCtrl(IDC_EDIT_EMPID); // Set focus to the ID box
            pDX->Fail(); // Stop the dialog from closing
        }

        if (m_strName.IsEmpty())
        {
            AfxMessageBox(_T("Name cannot be empty."));
            pDX->PrepareEditCtrl(IDC_EDIT_NAME); // Set focus to the Name box
            pDX->Fail();
        }

        if (m_strDept.IsEmpty())
        {
            AfxMessageBox(_T("Please select a Department."));
            pDX->PrepareCtrl(IDC_COMBO_DEPT); // Note: PrepareCtrl (not PrepareEditCtrl) for Combo Boxes
            pDX->Fail();
        }
    }
}


BEGIN_MESSAGE_MAP(CEmployeeDlg, CDialogEx)
END_MESSAGE_MAP()


// CEmployeeDlg message handlers
