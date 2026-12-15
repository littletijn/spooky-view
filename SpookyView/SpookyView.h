#ifndef SPOOKYVIEW_H
#define SPOOKYVIEW_H

#include "CMainWindow.h"
#include "WindowsEnum.h"
#include "ISettingsManager.h"
#include "UpdateResponse.h"
#include "CIncorrectVersionWarningDialog.h"

extern HICON spookyIcon;
extern HINSTANCE hInst;
extern HWND mainHwnd;
extern HWND hWndDialogCurrent;
extern std::unique_ptr<ISettingsManager> settingsManager;
extern std::unique_ptr<CMainWindow> mainWindow;
extern std::unique_ptr<CSettingsDialog> cSettingsDialog;
extern std::unique_ptr<CSetupDialog> cSetupDialog;
extern std::unique_ptr<CIntroDialog> cIntroDialog;
extern std::unique_ptr<CIncorrectVersionWarningDialog> cIncorrectVersionWarningDialog;
extern WindowsEnum windowsEnum;
extern PGNSI isImmersive;
extern LPFN_ISWOW64PROCESS isWow64Process;
extern LPFN_ISWOW64PROCESS2 isWow64Process2;
extern bool isWindows8;
extern UpdateResponse updateResponse;

#endif