#ifndef ISETTINGMANAGER_H
#define ISETTINGMANAGER_H

#include "CSettings.h"
#include "Unicode.h"
#include "CSetupDialog.h"
class ISettingsManager
{

public:
	//A virtual implemented destructor is required. Otherwise the destructor of a derived class will not be called when a reference via a base class is delete-d.
	//Also this destructor will be called
	virtual ~ISettingsManager() { /* Empty implementation */ }
	virtual BOOL Init() = 0;
	virtual CSettings* GetSettings() = 0;
	virtual void LoadSettings() = 0;
	virtual bool SaveSettings() = 0;
	virtual CProgramSetting* AddProgramSettings(TCHAR* programName) = 0;
	virtual bool SaveModificationSettings(CModificationSettings* modificationSettings, TCHAR* processFileName, TCHAR* windowClassName, HotkeyType type) = 0;
	virtual void ApplyNewSettings(CSettings* newSettings) = 0;
	virtual void AddSkipVersionKey(tstring versionNumber) = 0;
	virtual BOOL ShouldSkipVersion(tstring versionNumber) = 0;
	virtual BOOL GetDisableUpdateCheck() = 0;
	virtual void SetDisableUpdateCheck(BOOL state) = 0;
	virtual BOOL GetSkipWelcome() = 0;
	virtual void SetSkipWelcome(BOOL state) = 0;
	virtual int GetEnableHotkeys() = 0;
	virtual void SetEnableHotkeys(BOOL state) = 0;
	virtual int GetEnableFullTransparent() = 0;
	virtual void SetEnableFullTransparent(BOOL state) = 0;
	virtual int GetDisableHotkeyAutosave() = 0;
	virtual void SetDisableHotkeyAutosave(BOOL state) = 0;
	virtual int GetRestoreOnPause() = 0;
	virtual void SetRestoreOnPause(BOOL state) = 0;
	virtual int GetSkipIncorrectVersionCheck() = 0;
	virtual void SetSkipIncorrectVersionCheck(BOOL state) = 0;
};

#endif