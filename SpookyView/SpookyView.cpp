// SpookyView.cpp : Defines the entry point for the application.
//
#include "stdafx.h"
#include "SpookyView.h"
#include "AppMain.h"
#include "CMainWindow.h"
#include "ISettingsManager.h"
#include "UpdateResponse.h"
#include "WindowsEnum.h"
#include "CIncorrectVersionWarningDialog.h"

// Global Variables:
HINSTANCE hInst; // current instance
HWND mainHwnd; // Main window hwnd
HWND hWndDialogCurrent = NULL; // Current active dialog hwnd
HICON spookyIcon;
PGNSI isImmersive;
LPFN_ISWOW64PROCESS isWow64Process;
LPFN_ISWOW64PROCESS2 isWow64Process2;
std::unique_ptr<CMainWindow> mainWindow;
std::unique_ptr<CSettingsDialog> cSettingsDialog;
std::unique_ptr<CSetupDialog> cSetupDialog;
std::unique_ptr<CIntroDialog> cIntroDialog;
std::unique_ptr<ISettingsManager> settingsManager;
std::unique_ptr<CIncorrectVersionWarningDialog> cIncorrectVersionWarningDialog;
UpdateResponse updateResponse;
WindowsEnum windowsEnum;
bool isWindows8;

int APIENTRY _tWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPTSTR lpCmdLine, _In_ int nCmdShow)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);

	hInst = hInstance;
	AppMain appMain;
	return appMain.Run();
}
