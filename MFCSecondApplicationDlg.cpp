
// MFCSecondApplicationDlg.cpp : implementation file
//

#include "pch.h"
#include "framework.h"
#include "MFCSecondApplication.h"
#include "MFCSecondApplicationDlg.h"
#include "CEmployeeDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CAboutDlg dialog used for App About

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CMFCSecondApplicationDlg dialog



CMFCSecondApplicationDlg::CMFCSecondApplicationDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_MFCSECONDAPPLICATION_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CMFCSecondApplicationDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_EMPLOYEES, m_listCtrlEmployees);
}

BEGIN_MESSAGE_MAP(CMFCSecondApplicationDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_ADD, &CMFCSecondApplicationDlg::OnBnClickedAdd)
	ON_BN_CLICKED(IDC_EDIT, &CMFCSecondApplicationDlg::OnBnClickedEdit)
	ON_BN_CLICKED(IDC_DELETE, &CMFCSecondApplicationDlg::OnBnClickedDelete)
	//ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_EMPLOYEES, &CMFCSecondApplicationDlg::OnLvnItemchangedListEmployees)
END_MESSAGE_MAP()


// CMFCSecondApplicationDlg message handlers

BOOL CMFCSecondApplicationDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	// TODO: Add extra initialization here

	// 1. Add gridlines and enable full row selection for a modern look
	m_listCtrlEmployees.SetExtendedStyle(m_listCtrlEmployees.GetExtendedStyle() | LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

	// 2. Insert Columns (Index, Title, Format, Width)
	m_listCtrlEmployees.InsertColumn(0, _T("Emp ID"), LVCFMT_LEFT, 80);
	m_listCtrlEmployees.InsertColumn(1, _T("Employee Name"), LVCFMT_LEFT, 150);
	m_listCtrlEmployees.InsertColumn(2, _T("Department"), LVCFMT_LEFT, 120);
	m_listCtrlEmployees.InsertColumn(3, _T("Status"), LVCFMT_LEFT, 80);

	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CMFCSecondApplicationDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CMFCSecondApplicationDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CMFCSecondApplicationDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CMFCSecondApplicationDlg::OnBnClickedAdd()
{
	// TODO: Add your control notification handler code here
	CEmployeeDlg dlg;

	// Optional: You can set default values BEFORE showing the dialog!
	// dlg.m_strDept = _T("IT"); 
	// dlg.m_bIsFullTime = TRUE;

	// 2. Show the dialog as a modal window and pause execution here
	if (dlg.DoModal() == IDOK)
	{
		// 3. User clicked OK! DDX automatically pulled the text from the 
		//    text boxes and populated our dlg variables.

		// Create a new data object
		CEmployee newEmp;
		newEmp.strID = dlg.m_strEmpID;
		newEmp.strName = dlg.m_strName;
		newEmp.strDepartment = dlg.m_strDept;
		newEmp.bIsFullTime = dlg.m_bIsFullTime;

		// 4. Save it to our memory array (our "database")
		m_employeeArray.Add(newEmp);

		// 5. Add it to the visual List Control so the user can see it
		int nRowIndex = m_listCtrlEmployees.GetItemCount(); // Get the next empty row number

		// Insert the row and set Column 0 (ID)
		m_listCtrlEmployees.InsertItem(nRowIndex, newEmp.strID);

		// Set Column 1 (Name)
		m_listCtrlEmployees.SetItemText(nRowIndex, 1, newEmp.strName);

		// Set Column 2 (Department)
		m_listCtrlEmployees.SetItemText(nRowIndex, 2, newEmp.strDepartment);

		// Set Column 3 (Status)
		CString strStatus = newEmp.bIsFullTime ? _T("Full-Time") : _T("Part-Time");
		m_listCtrlEmployees.SetItemText(nRowIndex, 3, strStatus);
	}
	// If DoModal() returns IDCANCEL, we do nothing and the form just closes.
}

void CMFCSecondApplicationDlg::OnBnClickedEdit()
{
	// TODO: Add your control notification handler code here

	// 1. Get the currently selected row in the List Control
	POSITION pos = m_listCtrlEmployees.GetFirstSelectedItemPosition();
	if (pos == NULL)
	{
		AfxMessageBox(_T("Please select an employee to edit."));
		return; // Exit if nothing is selected
	}

	// Get the actual integer index of the selected row
	int nItem = m_listCtrlEmployees.GetNextSelectedItem(pos);

	// 2. Load the data from our memory array into the dialog BEFORE showing it
	CEmployeeDlg dlg;
	dlg.m_strEmpID = m_employeeArray[nItem].strID;
	dlg.m_strName = m_employeeArray[nItem].strName;
	dlg.m_strDept = m_employeeArray[nItem].strDepartment;
	dlg.m_bIsFullTime = m_employeeArray[nItem].bIsFullTime;

	// 3. Show the dialog
	if (dlg.DoModal() == IDOK)
	{
		// 4. Update the memory array with the newly edited data
		m_employeeArray[nItem].strID = dlg.m_strEmpID;
		m_employeeArray[nItem].strName = dlg.m_strName;
		m_employeeArray[nItem].strDepartment = dlg.m_strDept;
		m_employeeArray[nItem].bIsFullTime = dlg.m_bIsFullTime;

		// 5. Update the visual List Control to reflect changes
		m_listCtrlEmployees.SetItemText(nItem, 0, dlg.m_strEmpID);
		m_listCtrlEmployees.SetItemText(nItem, 1, dlg.m_strName);
		m_listCtrlEmployees.SetItemText(nItem, 2, dlg.m_strDept);

		CString strStatus = dlg.m_bIsFullTime ? _T("Full-Time") : _T("Part-Time");
		m_listCtrlEmployees.SetItemText(nItem, 3, strStatus);
	}
}

void CMFCSecondApplicationDlg::OnBnClickedDelete()
{
	// 1. Get the currently selected row
	POSITION pos = m_listCtrlEmployees.GetFirstSelectedItemPosition();
	if (pos == NULL)
	{
		AfxMessageBox(_T("Please select an employee to delete."));
		return;
	}
	int nItem = m_listCtrlEmployees.GetNextSelectedItem(pos);

	// 2. Ask the user for confirmation using a MessageBox
	int nResponse = AfxMessageBox(_T("Are you sure you want to delete this employee?"), MB_YESNO | MB_ICONWARNING);

	if (nResponse == IDYES)
	{
		// 3. Remove from the visual List Control
		m_listCtrlEmployees.DeleteItem(nItem);

		// 4. Remove from our background CArray
		m_employeeArray.RemoveAt(nItem);
	}
}

//void CMFCSecondApplicationDlg::OnLvnItemchangedListEmployees(NMHDR* pNMHDR, LRESULT* pResult)
//{
//	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
//	// TODO: Add your control notification handler code here
//	*pResult = 0;
//}
