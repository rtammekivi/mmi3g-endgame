#ifndef CASWDLSUMMARYCONTAINER_H
#define CASWDLSUMMARYCONTAINER_H

#pragma interface

#include "CASWDLUpdateResult.h"
#include "CASWDownloadCtrlDataContainer.h"
#include "CHBTrace.h"

class CSwdlMutex;

class CSwdlLock {
public:
    CSwdlLock(CSwdlMutex *mutex);
    ~CSwdlLock();

private:
    void *m_vtable;
    CSwdlMutex *m_mutex;
};

class CASWDLDownloadState {
public:
    void notify(int event, const CSwdlString &device) __asm__("FUN_0868a0b8");
    int isStarted() const __asm__("FUN_08689f58");
    int isCancelled() const __asm__("FUN_0868a0fc");
    int isFinished() const __asm__("FUN_0868a084");
};

class CASWDLSummaryContainer {
public:
    void checkDevices(CASWDLDownloadState *state, const CSwdlDeviceVector &devices) __asm__("FUN_08656258");
    int isVersionForOneDeviceNOK() __asm__("FUN_08656500");
    CASWDLUpdateResult *find(const CSwdlString &device, const CSwdlString &module, int deviceIndex, int isApplication)
        __asm__("FUN_08656670");
    void setModuleToError(CASWDLDownloadState *state, const CSwdlString &device, const CSwdlString &module, int deviceIndex,
                          unsigned char hardware, int isApplication, int error, int detail) __asm__("FUN_08656b44");
    void updateSummary(CASWDLDownloadState *state, const CSwdlDeviceVector &devices, const CSwdlString &name, int isForced)
        __asm__("FUN_08656d1c");
    void addSkipped(CASWDLDownloadState *state, const CSwdlString &device, const CSwdlString &module, int deviceIndex,
                    unsigned char hardware, int isApplication) __asm__("FUN_0865729c");
    void clear() __asm__("FUN_08657620");
    void initSummary(const CHBList<CHBString> &entries) __asm__("FUN_08657668");
    void skipModule(CASWDLDownloadState *state, const CSwdlString &device, const CSwdlString &module, int deviceIndex,
                    unsigned char hardware) __asm__("FUN_08657aa4");

private:
    int m_0;
    CASWDLUpdateResultVector m_results;
    CSwdlMutex *m_mutex;
};

#endif
