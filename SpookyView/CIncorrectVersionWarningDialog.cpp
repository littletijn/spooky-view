#include "stdafx.h"
#include "CIncorrectVersionWarningDialog.h"
#include <WindowsX.h>
#include "ISettingsManager.h"
#include "SpookyView.h"

CIncorrectVersionWarningDialog::CIncorrectVersionWarningDialog(HINSTANCE hInstance, HWND hParent) : CModelessDialog(hInstance, hParent)
{
};

BOOL CIncorrectVersionWarningDialog::SetupDialog()
{
	key = IDD_INVALID_VERSION_WARNING;
	this->dialogResource = MAKEINTRESOURCE(IDD_INVALID_VERSION_WARNING);
	return TRUE;
}

INT_PTR CALLBACK CIncorrectVersionWarningDialog::DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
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

void CIncorrectVersionWarningDialog::SetupWindow(HWND hDlg)
{
	HICON questionIcon = LoadIcon(NULL, IDI_WARNING);
	SendDlgItemMessage(hDlg, IDC_WARNING_ICON, STM_SETICON, (WPARAM)questionIcon, 0);
	switch (correctType)
	{
	case VersionTypes::x64:
		SetDlgItemText(this->hWnd, IDC_CORRECT_VERSION_TYPE, _T("x64"));
		break;
	case VersionTypes::ARM64:
		SetDlgItemText(this->hWnd, IDC_CORRECT_VERSION_TYPE, _T("ARM64"));
		break;
	}
}

void CIncorrectVersionWarningDialog::ApplyChoice()
{
	HWND skipIncorrectVersionCheckbox = GetDlgItem(hWnd, IDC_SKIP_INCORRECT_VERSION_CHECK);
	auto isChecked = Button_GetCheck(skipIncorrectVersionCheckbox);
	if (isChecked)
	{
		settingsManager->SetSkipIncorrectVersionCheck(isChecked);
	}
}