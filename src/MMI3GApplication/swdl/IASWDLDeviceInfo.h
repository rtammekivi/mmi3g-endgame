#ifndef IASWDLDEVICEINFO_H
#define IASWDLDEVICEINFO_H

#pragma interface

#include "CASWDLFileCopyInfo.h"
#include "CSPHSwdlDeviceInfoStubDebug.h"

template <> CHBList<unsigned>::CHBList();
template <> void CHBList<unsigned>::append(const unsigned &value);
template <> CHBList<unsigned>::~CHBList();
template <> void CHBList<int>::append(const int &value);
template <> void CHBList<unsigned char>::append(const unsigned char &value);

class CASWDLDeviceInfo {
public:
    char m_0[0x14];
    CSPHSwdlDeviceInfoStubDebug m_stub;
};

enum CASWDLSummaryError {
    CASWDLErrorNone,
    CASWDLErrorGeneral,
    CASWDLErrorCancelled,
    CASWDLErrorInternal,
    CASWDLErrorTimeout,
    CASWDLErrorUnknown,
    CASWDLErrorNoDownloadMode
};

CASWDLSummaryError summaryErrorOf(int error) __asm__("FUN_0865169c");

class IASWDLDeviceInfo {
public:
    IASWDLDeviceInfo(CASWDLDeviceInfo *info);
    virtual ~IASWDLDeviceInfo();
    virtual void requestGetDevices() = 0;
    virtual void requestSetDevice(const unsigned char &index) = 0;
    virtual void requestGetModules() = 0;
    virtual void requestGetLanguages() = 0;
    virtual void requestGetErrors() = 0;
    virtual void requestSetModule(const unsigned char &index) = 0;
    virtual void requestIsDataModule() = 0;
    virtual void requestIsNoExclusiveBoloUpdate() = 0;
    virtual void requestGetVersions() = 0;
    virtual void requestGetTargetVersions() = 0;
    virtual void requestGetAdditionalInfo() = 0;
    virtual void requestToggleSelection(const unsigned char &mode) = 0;
    virtual void requestGetFileNames() = 0;
    virtual void requestGetFileDetails(const unsigned short &file) = 0;
    virtual void requestGetInfoFilePath() = 0;

protected:
    int summaryState(int result) const __asm__("FUN_086c4f20");
    int fileState(int result) const __asm__("FUN_086c4f52");

    CASWDLDeviceInfo *m_info;
};

#endif
