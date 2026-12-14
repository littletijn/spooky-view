#include "stdafx.h"
#include "CWow64WarningDialog.h"
#include <WindowsX.h>
#include "ISettingsManager.h"
#include "SpookyView.h"

CWow64WarningDialog::CWow64WarningDialog(HINSTANCE hInstance, HWND hParent) : CModelessDialog(hInstance, hParent)
{
};

BOOL CWow64WarningDialog::SetupDialog()
{
	key = IDD_WOW64_WARNING;
	this->dialogResource = MAKEINTRESOURCE(IDD_WOW64_WARNING);
	return TRUE;
}

INT_PTR CALLBACK CWow64WarningDialog::DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
	case WM_INITDIALOG:
		SetupWindow(hDlg);
		return TRUE;
	case WM_COMMAND:
		switch (LOWORD(wParam)) {
		case IDCLOSE:
			ApplyChoice();
			DestroyWindow(hDlg);
			return TRUE;
		}
	}
	return FALSE;
}

void CWow64WarningDialog::SetupWindow(HWND hDlg)
{
	HICON questionIcon = LoadIcon(NULL, IDI_WARNING);
	SendDlgItemMessage(hDlg, IDC_WARNING_ICON, STM_SETICON, (WPARAM)questionIcon, 0);
}

void CWow64WarningDialog::ApplyChoice()
{
	HWND skipWow64Checkbox = GetDlgItem(hWnd, IDC_SKIP_WOW64_CHECK);
	settingsManager->SetSkipWow64Check(Button_GetCheck(skipWow64Checkbox));
}