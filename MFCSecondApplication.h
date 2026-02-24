
// MFCSecondApplication.h : main header file for the PROJECT_NAME application
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols


// CMFCSecondApplicationApp:
// See MFCSecondApplication.cpp for the implementation of this class
//

class CMFCSecondApplicationApp : public CWinApp
{
public:
	CMFCSecondApplicationApp();

// Overrides
public:
	virtual BOOL InitInstance();

// Implementation

	DECLARE_MESSAGE_MAP()
};

extern CMFCSecondApplicationApp theApp;
