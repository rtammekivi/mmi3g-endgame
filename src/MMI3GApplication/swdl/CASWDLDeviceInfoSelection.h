#ifndef CASWDLDEVICEINFOSELECTION_H
#define CASWDLDEVICEINFOSELECTION_H

#pragma interface

#include "CASWDLFileCopyManager.h"
#include "IASWDLDeviceInfo.h"

class CASWDLDeviceInfoSelection : public IASWDLDeviceInfo {
public:
    CASWDLDeviceInfoSelection(CASWDLDeviceInfo *info);
    virtual ~CASWDLDeviceInfoSelection();
    virtual void requestGetDevices() __asm__("FUN_08650bf8");
    virtual void requestSetDevice(const unsigned char &index) __asm__("FUN_0864fc48");
    virtual void requestGetModules() __asm__("FUN_086510e8");
    virtual void requestGetLanguages() __asm__("FUN_0865093c");
    virtual void requestGetErrors() __asm__("FUN_0864f994");
    virtual void requestSetModule(const unsigned char &index) __asm__("FUN_08650354");
    virtual void requestIsDataModule() __asm__("FUN_0864f9d8");
    virtual void requestIsNoExclusiveBoloUpdate() __asm__("FUN_0864f9fc");
    virtual void requestGetVersions() __asm__("FUN_086507f4");
    virtual void requestGetTargetVersions() __asm__("FUN_0865068c");
    virtual void requestGetAdditionalInfo() __asm__("FUN_08650478");
    virtual void requestToggleSelection(const unsigned char &mode) __asm__("FUN_086501f0");
    virtual void requestGetFileNames() __asm__("FUN_0864fb28");
    virtual void requestGetFileDetails(const unsigned short &file) __asm__("FUN_0864fa80");
    virtual void requestGetInfoFilePath() __asm__("FUN_0864fe28");

private:
    int stateOf(const CHBString &module) const __asm__("FUN_0864fd90");
    bool isSelected(const CASWDLFileCopyInfo &info) const { return m_device == info.m_device && m_module == info.m_module; }

    CHBList<CHBString> m_devices;
    CHBList<CHBString> m_modules;
    CHBString m_device;
    CHBString m_module;
};

#endif
