#ifndef CINCORRECT_VERSION_WARNING_DIALOG_H
#define CINCORRECT_VERSION_WARNING_DIALOG_H

#include "CModelessDialog.h"

enum VersionTypes
{
	Unknown,
	x64,
	ARM64
};

class CIncorrectVersionWarningDialog: public CModelessDialog
{
public:
	CIncorrectVersionWarningDialog(HINSTANCE hInstance, HWND hParent);
	INT_PTR CALLBACK DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
	VersionTypes correctType = VersionTypes::Unknown;
protected:
	BOOL SetupDialog();
	void SetupWindow(HWND hDlg);
	void ApplyChoice();
};

#endif