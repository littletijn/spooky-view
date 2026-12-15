#include "stdafx.h"
#include "CMainWindow.h"
#include "SpookyView.h"
#include "Resource.h"
#include "CLimitSingleInstance.h"
#include "CSettingsDialog.h"
#include "CIntroDialog.h"
#include "Defines.h"
#include "UpdateResponse.h"
#include "ISettingsManager.h"
#include "WindowsEnum.h"
#include "CIncorrectVersionWarningDialog.h"
#ifdef UNICODE
#include "UnicodeConversion.h"
#endif //UNICODE

const int SINGLE_CLICK_TIMER = 1;

//Constructor
CMainWindow::CMainWindow(HINSTANCE hInstance) : CWindow(hInstance) 
{
	LoadString(hInstance, IDS_PAUSED, pausedString, ARRAYSIZE(pausedString));
};

BOOL CMainWindow::InitInstance()
{
	//Try to create window
	BOOL canInit = CWindow::InitInstance(0);
	if (canInit)
	{
		mainHwnd = this->hWnd;
	}
	return canInit;
}

BOOL CMainWindow::InitNotifyIcon()
{
	//try to create Notification Icon
	TCHAR appName[MAX_LOADSTRING];
	LoadString(hInstance, IDS_APP_TITLE, appName, ARRAYSIZE(appName));
	HICON notifyIcon = LoadIcon(this->hInstance, MAKEINTRESOURCE(IDI_SPOOKYVIEW));
	cNotifyIcon = std::make_unique<CNotifyIcon>(this->hWnd, notifyIcon, appName);
	BOOL canInit = cNotifyIcon->Init();
	notifyIconContextMenu = LoadMenu(hInstance, MAKEINTRESOURCE(IDC_SPOOKYVIEW));
	return canInit == TRUE && notifyIconContextMenu != NULL;
}

BOOL CMainWindow::InitHotKeys()
{
	RegisterHotKey(this->hWnd, 1, MOD_CONTROL | MOD_SHIFT, VK_INSERT);
	RegisterHotKey(this->hWnd, 2, MOD_CONTROL | MOD_SHIFT, VK_DELETE);
	RegisterHotKey(this->hWnd, 3, MOD_CONTROL | MOD_SHIFT, VK_NEXT);
	RegisterHotKey(this->hWnd, 4, MOD_CONTROL | MOD_SHIFT, VK_PRIOR);
	RegisterHotKey(this->hWnd, 5, MOD_CONTROL | MOD_SHIFT, VK_HOME);
	RegisterHotKey(this->hWnd, 6, MOD_CONTROL | MOD_SHIFT, VK_END);
	RegisterHotKey(this->hWnd, 7, MOD_CONTROL | MOD_SHIFT, VK_OEM_PLUS);
	return TRUE;
}

BOOL CMainWindow::RemoveHotKeys()
{
	UnregisterHotKey(this->hWnd, 1);
	UnregisterHotKey(this->hWnd, 2);
	UnregisterHotKey(this->hWnd, 3);
	UnregisterHotKey(this->hWnd, 4);
	UnregisterHotKey(this->hWnd, 5);
	UnregisterHotKey(this->hWnd, 6);
	UnregisterHotKey(this->hWnd, 7);
	return TRUE;
}

void CMainWindow::CloseWindow()
{
	DestroyMenu(notifyIconContextMenu);
	PostQuitMessage(0);
}

HMENU CMainWindow::GetContextMenu()
{
	return GetSubMenu(notifyIconContextMenu, 0);
}

HWND CMainWindow::GetHwnd()
{
	return this->hWnd;
}

//Message handler
LRESULT CALLBACK CMainWindow::WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
		case WM_MODELESS_DIALOG_DESTROYED:
			switch (wParam)
			{
			case IDD_SETTINGS:
				cSettingsDialog.reset();
				break;
			case IDD_SETUP:
				cSetupDialog.reset();
				break;
			case IDD_ABOUTBOX:
				cAboutDialog.reset();
				break;
			case IDD_INTRO:
				cIntroDialog.reset();
				break;
			}
			return FALSE;
#ifdef UNICODE
		case WM_UPDATE_AVAILABLE:
		{
			auto versionNumber = string_to_wchar_t(updateResponse.version);
			if (!settingsManager->ShouldSkipVersion(versionNumber.get()))
			{
				auto message = string_to_wchar_t(updateResponse.message);
				auto downloadUrl = string_to_wchar_t(updateResponse.download_url);
				cUpdateAvailableDialog = std::make_unique<CUpdateAvailableDialog>(this->hInstance, this->hWnd);
				cUpdateAvailableDialog->SetMessage(message.get());
				cUpdateAvailableDialog->SetDownloadUrl(downloadUrl.get());
				cUpdateAvailableDialog->SetVersionNumber(versionNumber.get());
				cUpdateAvailableDialog->InitInstance();
			}
			return FALSE;
		}
#endif

		case WM_COPYDATA:
		{
			if (InSendMessage())
			{
				ReplyMessage(TRUE);
			}
			PCOPYDATASTRUCT dataCopy = (PCOPYDATASTRUCT)lParam;
			if (dataCopy->dwData == ALREADY_RUNNING_NOTIFY)
			{
				CHAR *message = (CHAR*)dataCopy->lpData;
				if (strrchr(message, *"Spooky View - already running"))
				{
					OpenSetupDialog();
				}
			}
		}
		return FALSE;

	case WM_TIMER:
		if (wParam == SINGLE_CLICK_TIMER)
		{
			KillTimer(hWnd, SINGLE_CLICK_TIMER);
			if (!hasDoubleClicked)
			{
				OpenContextMenu();
			}
			hasDoubleClicked = FALSE;
		}
		return FALSE;

	case WM_NOTIFYICON:
		//Handles the Notification Area Icon
		switch (lParam)
		{
		case WM_CONTEXTMENU:
		case WM_RBUTTONUP:
		case NIN_KEYSELECT:
			//Right click. Open Context menu
			GetCursorPos(&cursorPos);
			OpenContextMenu();
			return FALSE;
		case WM_LBUTTONDBLCLK:
			//Left double click. Open default option of Context menu
			GetCursorPos(&cursorPos);
			hasDoubleClicked = TRUE;
			KillTimer(hWnd, SINGLE_CLICK_TIMER);
			OpenSetupDialog();
			return FALSE;
		case WM_LBUTTONUP:
			//Left single click. Start timer to check if not a double click is made
			GetCursorPos(&cursorPos);
			SetTimer(hWnd, SINGLE_CLICK_TIMER, GetDoubleClickTime(), NULL);
			break;
			//return FALSE;
		}
		break;
	case WM_COMMAND:
		//Handles the Context Menu of the Notification Area Icon
		switch (LOWORD(wParam))
		{
			case IDM_SETTINGS:
				if (!cSettingsDialog)
				{
					cSettingsDialog = std::make_unique<CSettingsDialog>(this->hInstance, mainHwnd);
				}
				if (!cSettingsDialog->hasInitInstance())
				{
					cSettingsDialog->InitInstance();
				}
				else
				{
					cSettingsDialog->SetForeground();
				}
			return FALSE;

			case IDM_OPEN:
				OpenSetupDialog();
				return FALSE;

			case IDM_ABOUT:
			{
				if (!cAboutDialog)
				{
					cAboutDialog = std::make_unique<CAbout>(this->hInstance, this->hWnd);
					cAboutDialog->InitInstance();
				}
				else
				{
					cAboutDialog->SetForeground();
				}
			}
			return FALSE;

			case IDM_INTRO:
				if (!cIntroDialog)
				{
					cIntroDialog = std::make_unique<CIntroDialog>(this->hInstance, mainHwnd);
				}
				if (!cIntroDialog->hasInitInstance())
				{
					cIntroDialog->InitInstance();
				}
				else
				{
					cIntroDialog->SetForeground();
				}
				return false;

			case IDM_EXIT:
				DestroyWindow(this->hWnd);
				return FALSE;

			case IDM_PAUSE:
				UINT checkState = windowsEnum.IsPaused() ? MF_UNCHECKED : MF_CHECKED;
				if (CheckMenuItem(GetContextMenu(), IDM_PAUSE, checkState) != -1){
					DrawMenuBar(hWnd);
					windowsEnum.TogglePause();
					if (windowsEnum.IsPaused())
					{
						cNotifyIcon->SetTooltipText(pausedString);
					}
					else
					{
						cNotifyIcon->SetTooltipText(NULL);
					}

				}
				return FALSE;
		}
		break;
	case WM_DESTROY:
		this->CloseWindow();
		return FALSE;
	case WM_HOTKEY:
		switch (wParam)
		{
			case 1: // Ctrl + Shift + Insert
				windowsEnum.ToggleForegroundTransparencyActiveWindow();
				break;
			case 2: // Ctrl + Shift + Home
				windowsEnum.ToggleBackgroundTransparencyActiveWindow();
				break;
			case 3: // Ctrl + Shift + Page Down
				windowsEnum.DecreaseForegroundTransparencyActiveWindow();
				break;
			case 4: // Ctrl + Shift + Page Up
				windowsEnum.IncreaseForegroundTransparencyActiveWindow();
				break;
			case 5: // Ctrl + Shift + Home
				windowsEnum.IncreaseBackgroundTransparencyActiveWindow();
				break;
			case 6: // Ctrl + Shift + End
				windowsEnum.DecreaseBackgroundTransparencyActiveWindow();
				break;
			case 7: // Ctrl + Shift + =
				windowsEnum.ToggleAlwaysOnTopActiveWindow();
				break;
				
		}
		break;
	default:
		return DefWindowProc(hWnd, message, wParam, lParam);
	}
	return TRUE;
}

void CMainWindow::OpenContextMenu()
{
	//We must set the owning window of this Context Menu on the foreground, otherwise the menu cannot be closed by clicking outside of the menu.
	SetForegroundWindow(hWnd);
	HMENU iconMenu = GetContextMenu();
	TrackPopupMenu(iconMenu, TPM_CENTERALIGN | TPM_BOTTOMALIGN, cursorPos.x, cursorPos.y, 0, hWnd, NULL);
}

void CMainWindow::OpenSetupDialog()
{
	if (!cSetupDialog)
	{
		cSetupDialog = std::make_unique<CSetupDialog>(this->hInstance, mainHwnd);
	}
	if (!cSetupDialog->hasInitInstance())
	{
		cSetupDialog->InitInstance();
	}
	else
	{
		cSetupDialog->SetForeground();
	}
}

void CMainWindow::CheckIsFirstRun()
{
	int skipValue = settingsManager->GetSkipWelcome();
	if (skipValue == 0 || skipValue == -1)
	{
		cIntroDialog = std::make_unique<CIntroDialog>(this->hInstance, this->hWnd);
		cIntroDialog->InitInstance();
	}
}

void CMainWindow::CheckIsRunningOnWow64()
{
	BOOL isWow64 = FALSE;
	if (isWow64Process)
	{
		if (isWow64Process(GetCurrentProcess(), &isWow64))
		{
			// The function did return a value without error
			if (isWow64)
			{
				cIncorrectVersionWarningDialog = std::make_unique<CIncorrectVersionWarningDialog>(this->hInstance, this->hWnd);
				cIncorrectVersionWarningDialog->correctType = VersionTypes::x64;
				cIncorrectVersionWarningDialog->InitInstance();
			}
		}
	}
}

BOOL CMainWindow::CheckIsRunningOnARM64()
{
	USHORT processMachine = 0;
	USHORT nativeMachine = 0;

	if (isWow64Process2)
	{
		if (isWow64Process2(GetCurrentProcess(), &processMachine, &nativeMachine))
		{
			// Check if running on ARM64
			if (nativeMachine == 0xAA64) // ARM64 Little-Endian
			{
				cIncorrectVersionWarningDialog = std::make_unique<CIncorrectVersionWarningDialog>(this->hInstance, this->hWnd);
				cIncorrectVersionWarningDialog->correctType = VersionTypes::ARM64;
				cIncorrectVersionWarningDialog->InitInstance();
				return TRUE;
			}
		}
	}
	return FALSE;
}