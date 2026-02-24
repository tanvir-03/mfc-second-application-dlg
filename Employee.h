#pragma once
#include <afx.h>

class CEmployee
{
public:
	CString strID;
	CString strName;
	CString strDepartment;
	BOOL bIsFullTime;

	CEmployee() : bIsFullTime(TRUE) {}
};