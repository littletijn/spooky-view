#ifndef CINCORRECT_VERSION_WARNING_DIALOG_H
#define CINCORRECT_VERSION_WARNING_DIALOG_H

#include "CModelessDialog.h"

class CIncorrectVersionWarningDialog: public CModelessDialog
{
public:
	CIncorrectVersionWarningDialog(HINSTANCE hInstance, HWND hParent);
	INT_PTR CALLBACK DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
protected:
	BOOL SetupDialog();
	void SetupWindow(HWND hDlg);
	void ApplyChoice();
};

#endif