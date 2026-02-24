
// MFCSecondApplicationDlg.h : header file
//

#pragma once
#include <afxtempl.h>
#include "Employee.h"


// CMFCSecondApplicationDlg dialog
class CMFCSecondApplicationDlg : public CDialogEx
{
// Construction
public:
	CMFCSecondApplicationDlg(CWnd* pParent = nullptr);	// standard constructor

	CArray<CEmployee, CEmployee&> m_employeeArray;

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MFCSECONDAPPLICATION_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedAdd();
	afx_msg void OnBnClickedEdit();
	afx_msg void OnBnClickedDelete();
	//afx_msg void OnLvnItemchangedListEmployees(NMHDR* pNMHDR, LRESULT* pResult);
	CListCtrl m_listCtrlEmployees;
};
