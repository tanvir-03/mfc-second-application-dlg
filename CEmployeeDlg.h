#pragma once
#include "afxdialogex.h"


// CEmployeeDlg dialog

class CEmployeeDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CEmployeeDlg)

public:
	CEmployeeDlg(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CEmployeeDlg();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_EMPLOYEE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CString m_strEmpID;
	CString m_strName;
	CString m_strDept;
	BOOL m_bIsFullTime;
};
