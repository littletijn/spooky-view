#include "stdafx.h"
#include "AppMain.h"
#include <uxtheme.h>
#include "CLimitSingleInstance.h"
#include "WindowsEnum.h"
#include "ISettingsManager.h"
#include "CRegistrySettingsManager.h"
#include "CMainWindow.h"
#include "SpookyView.h"
#ifdef UNICODE
#include "UpdateChecker.h"
#endif

int AppMain::Run()
{
	MSG msg;

	INITCOMMONCONTROLSEX init;
	init.dwSize = sizeof(INITCOMMONCONTROLSEX);
	init.dwICC = ICC_LISTVIEW_CLASSES;
	InitCommonControlsEx(&init);

	spookyIcon = LoadIcon(hInst, MAKEINTRESOURCE(IDI_SPOOKYVIEW));

	LoadFunctionAdresses();

	mainWindow = std::make_unique<CMainWindow>(hInst);
	mainWindow->RegisterWindowClass();

	// Perform application initialization:
	if (!mainWindow->InitInstance())
	{
		TCHAR title[80];
		TCHAR message[100];
		LoadString(hInst, IDS_ERROR_TITLE, title, ARRAYSIZE(title));
		LoadString(hInst, IDS_ERROR_CANNOT_CREATE_MAIN_WINDOW, message, ARRAYSIZE(message));
		MessageBox(NULL, message, title, MB_OK | MB_ICONERROR);
		return FALSE;
	}

	CLimitSingleInstance singleInstanceObj(_T("SpookyView"));
	if (singleInstanceObj.IsAnotherInstanceRunning())
	{
		SendAlreadyRunningNotify();
		return FALSE;
	}

	if (!mainWindow->InitNotifyIcon())
	{
		TCHAR title[80];
		TCHAR message[100];
		LoadString(hInst, IDS_ERROR_TITLE, title, ARRAYSIZE(title));
		LoadString(hInst, IDS_ERROR_CANNOT_CREATE_NOTIFICATION_AREA_ICON, message, ARRAYSIZE(message));
		MessageBox(NULL, message, title, MB_OK | MB_ICONERROR);
		return FALSE;
	}
	GetIsWindows8();
	windowsEnum.CreateHook();
	settingsManager = std::make_unique<CRegistrySettingsManager>();
	if (!settingsManager->Init())
	{
		TCHAR title[80];
		TCHAR message[200];
		LoadString(hInst, IDS_ERROR_TITLE, title, ARRAYSIZE(title));
		LoadString(hInst, IDS_ERROR_CANNOT_CREATE_REGISTRY_KEY, message, ARRAYSIZE(message));
		MessageBox(NULL, message, title, MB_OK | MB_ICONWARNING);
	}
	else
	{
		settingsManager->LoadSettings();
	}
	if (settingsManager->GetEnableHotkeys() == 1)
	{
		mainWindow->InitHotKeys();
	}
	windowsEnum.disableAutoSave = settingsManager->GetDisableHotkeyAutosave() == 1;
	windowsEnum.restoreOnPause = settingsManager->GetRestoreOnPause() == 1;
	windowsEnum.SetWindowsModifications();
	mainWindow->CheckIsFirstRun();
#ifdef UNICODE
	if (!settingsManager->GetDisableUpdateCheck())
	{
		CreateUpdateCheckerThread();
	}
#endif

#ifndef STORE
	//Compiled as non Microsoft Store version
	if (settingsManager->GetSkipIncorrectVersionCheck() != 1)
	{
		auto skipCheck = FALSE;
#ifndef _M_ARM64
		//Compiled as non ARM64 version
		//Show a warning message when this app is running on ARM64 hardware when version is the non ARM64 version
		skipCheck = mainWindow->CheckIsRunningOnARM64();
#endif
#ifdef _M_IX86
		//Compiled as x86 version
		//Show a warning message when this app is running on WOW64 (32-bits version on 64-bits OS)
		if (!skipCheck)
		{
			mainWindow->CheckIsRunningOnWow64();
		}
#endif
	}
#endif
	// Main message loop:
	while (GetMessage(&msg, NULL, 0, 0))
	{
		if ((hWndDialogCurrent == NULL || !IsDialogMessage(hWndDialogCurrent, &msg)))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}
	if (settingsManager->GetEnableHotkeys() == 1)
	{
		mainWindow->RemoveHotKeys();
	}
	//Remove event hooks
	windowsEnum.Unhook();
	//Restore windows to original state
	windowsEnum.RestoreWindows();

	return (int)msg.wParam;
}

/*
Load addresses of function that do not exist on certain version of Windows
*/
void AppMain::LoadFunctionAdresses()
{
	isImmersive = (PGNSI)GetProcAddress(GetModuleHandle(_T("user32.dll")), "IsImmersiveProcess");
	isWow64Process = (LPFN_ISWOW64PROCESS)GetProcAddress(GetModuleHandle(_T("kernel32")), "IsWow64Process");
	isWow64Process2 = (LPFN_ISWOW64PROCESS2)GetProcAddress(GetModuleHandle(_T("kernel32")), "IsWow64Process2");
}

void AppMain::SendAlreadyRunningNotify()
{
	TCHAR windowTitle[MAX_LOADSTRING], windowClosingTitle[MAX_LOADSTRING];
	CHAR message[] = "Spooky View - already running";

	LoadString(hInst, IDS_APP_CLOSING_TITLE, windowClosingTitle, sizeof(windowClosingTitle) / sizeof(TCHAR));
	LoadString(hInst, IDS_APP_TITLE, windowTitle, MAX_LOADSTRING);

	SetWindowText(mainWindow->GetHwnd(), windowClosingTitle);

	HWND otherHwnd = FindWindow(_T("SpookyViewMainClass"), windowTitle);
	if (otherHwnd != NULL)
	{
		COPYDATASTRUCT dataCopy;
		dataCopy.dwData = ALREADY_RUNNING_NOTIFY;
		dataCopy.cbData = sizeof(message);
		dataCopy.lpData = message;
		if (!SendMessage(otherHwnd, WM_COPYDATA, (WPARAM)mainWindow->GetHwnd(), (LPARAM)&dataCopy))
		{
			DWORD error = GetLastError();
		}
	}
}

void AppMain::GetIsWindows8()
{
	OSVERSIONINFOEX osvi;
	DWORDLONG dwlConditionMask = 0;

	// Initialize the OSVERSIONINFOEX structure.

	ZeroMemory(&osvi, sizeof(OSVERSIONINFOEX));
	osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEX);
	osvi.dwMajorVersion = 6;
	osvi.dwMinorVersion = 2;
	osvi.wServicePackMajor = 0;
	osvi.wServicePackMinor = 0;

	// Initialize the condition mask.

	VER_SET_CONDITION(dwlConditionMask, VER_MAJORVERSION, VER_EQUAL);
	VER_SET_CONDITION(dwlConditionMask, VER_MINORVERSION, VER_GREATER_EQUAL);
	VER_SET_CONDITION(dwlConditionMask, VER_SERVICEPACKMAJOR, VER_GREATER_EQUAL);
	VER_SET_CONDITION(dwlConditionMask, VER_SERVICEPACKMINOR, VER_GREATER_EQUAL);

	// Perform the test.

	isWindows8 = VerifyVersionInfo(
		&osvi,
		VER_MAJORVERSION | VER_MINORVERSION |
		VER_SERVICEPACKMAJOR | VER_SERVICEPACKMINOR,
		dwlConditionMask
	);
#ifdef _DEBUG
	OutputDebugString(isWindows8 ? _T("Running on Windows 8 or 8.1\r\n") : _T("Not running on Windows 8 or 8.1\r\n"));
#endif
}
