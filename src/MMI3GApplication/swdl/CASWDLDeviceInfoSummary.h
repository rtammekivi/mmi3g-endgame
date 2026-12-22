#ifndef CASWDLDEVICEINFOSUMMARY_H
#define CASWDLDEVICEINFOSUMMARY_H

#pragma interface

#include "CASWDLFileCopyManager.h"
#include "IASWDLDeviceInfo.h"

class CASWDLDeviceInfoSummary : public IASWDLDeviceInfo {
public:
    CASWDLDeviceInfoSummary(CASWDLDeviceInfo *info);
    virtual ~CASWDLDeviceInfoSummary();
    virtual void requestGetDevices() __asm__("FUN_086539cc");
    virtual void requestSetDevice(const unsigned char &index) __asm__("FUN_08652328");
    virtual void requestGetModules() __asm__("FUN_0865350c");
    virtual void requestGetLanguages() __asm__("FUN_08652754");
    virtual void requestGetErrors() __asm__("FUN_08652560");
    virtual void requestSetModule(const unsigned char &index) __asm__("FUN_08651890");
    virtual void requestIsDataModule() __asm__("FUN_08651574");
    virtual void requestIsNoExclusiveBoloUpdate() __asm__("FUN_08651598");
    virtual void requestGetVersions() __asm__("FUN_08653198");
    virtual void requestGetTargetVersions() __asm__("FUN_08652e24");
    virtual void requestGetAdditionalInfo() __asm__("FUN_08652a6c");
    virtual void requestToggleSelection(const unsigned char &mode) __asm__("FUN_086515a6");
    virtual void requestGetFileNames() __asm__("FUN_086515b4");
    virtual void requestGetFileDetails(const unsigned short &file) __asm__("FUN_08651e38");
    virtual void requestGetInfoFilePath() __asm__("FUN_086519fc");

private:
    void splitDevice(const CSwdlString &entry, CSwdlString &device, int &index) __asm__("FUN_08651474");
    int fileResult(const CASWDLFileCopyInfo &info) __asm__("FUN_086515c4");
    int hasModule(const CSwdlString &module) const __asm__("FUN_0865244c");
    void addModule(const CSwdlString &module) __asm__("FUN_08652a3c");
    int hasDevice(const CSwdlString &device) const __asm__("FUN_086524b0");
    void addDevice(const CSwdlString &device) __asm__("FUN_08652a54");
    int hasFile(const CSwdlString &file) const __asm__("FUN_08651dd4");

    CSwdlStringVector m_devices;
    CHBList<CHBString> m_copyDevices;
    CHBList<CHBString> m_copyModules;
    CHBString m_device;
    CHBString m_module;
    CSwdlStringVector m_modules;
    CSwdlStringVector m_files;
};

#endif
