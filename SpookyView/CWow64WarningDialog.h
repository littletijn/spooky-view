#ifndef CWOW64_WARNING_DIALOG_H
#define CWOW64_WARNING_DIALOG_H

#include "CModelessDialog.h"

class CWow64WarningDialog: public CModelessDialog
{
public:
	CWow64WarningDialog(HINSTANCE hInstance, HWND hParent);
	INT_PTR CALLBACK DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
protected:
	BOOL SetupDialog();
	void SetupWindow(HWND hDlg);
	void ApplyChoice();
};

#endif