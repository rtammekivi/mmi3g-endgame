/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN13CSwdlIdVectorD1Ev=0x0865bc1c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceNext __asm__("d_09ce4790");
extern const CHBTraceInfo traceResting __asm__("d_09ce47a8");
extern const CHBTraceInfo traceNecessary __asm__("d_09ce47e4");
extern const CSwdlString mmiName __asm__("d_09ce4e1c");
extern const char sGetNextDownloadDevice[] __asm__("s_095b8884");
extern const char sPrefix[] __asm__("s_095b7af0");
extern const char sFoundUpdateableDisconnectedDeviceAtIndex[] __asm__("s_095b88a0");
extern const char sFoundUpdateableDeviceAtIndex[] __asm__("s_095b88e0");
extern const char sNoUpdateableDevice[] __asm__("s_095b890c");
extern const char sSetRestingDevicesToError[] __asm__("s_095b8928");
extern const char sSetRestingDevicesToErrorReturningFalseMMIDVDFinished[] __asm__("s_095b8948");
extern const char sSetRestingDevicesToErrorIsNotInDLMode[] __asm__("s_095b898c");
extern const char sSetRestingDevicesToError2[] __asm__("s_095b89c4");
extern const char sCheckNecessaryDevicesInDownloadMode[] __asm__("s_095b8a30");
extern const char sCheckOnlyNavi[] __asm__("s_095b8a58");
extern const char sBUpdateOnlyMmiDVDFalse[] __asm__("s_095b8a74");
extern const char sBUpdateMmiDVDFinishedTrue[] __asm__("s_095b8a94");
extern const char sNonDVDDeviceIsAvailable[] __asm__("s_095b8b50");
extern const char sUpdateOnlyMMIDVD[] __asm__("s_095b8b74");
extern const char sOneNecessaryDeviceIsnTInDLMode[] __asm__("s_095b8ab8");
extern const char sOneNecessaryDeviceIsnTInDLMode2[] __asm__("s_095b8b04");
extern const char sAllNecessaryDevicesInDLmode[] __asm__("s_095b8b8c");

unsigned CASWDownloadCtrlDataContainer::newMmiId(int isLast)
{
    CHBTrace trace(&traceNext);
    CSwdlLock lock(&containerMutex);
    trace.info(sGetNextDownloadDevice, sPrefix);
    dumpDeviceTable();
    unsigned found = deviceIds()->mmiId();
    unsigned disconnected = deviceIds()->mmiId();
    unsigned disconnects = 0;
    unsigned count = m_deviceTable->count();
    for (unsigned i = 0; i < count; i++) {
        if (m_deviceTable->isIncomplete(i, 1, 0)) {
            const CSwdlDevice &device = (*m_deviceTable)[i];
            if (device.busId() != deviceIds()->mmiId() && !currentDevices()->isKeepAliveRunning(device.busId())) {
                if (isLast && deviceIds()->mmiAddress() == (device.busId() & 0xffff) && device.name() == mmiName)
                    continue;
                if (device.m_c0 > disconnects) {
                    disconnects = device.m_c0;
                    disconnected = device.busId();
                    trace.info(sFoundUpdateableDisconnectedDeviceAtIndex, sPrefix, disconnects, disconnected, i);
                } else if (deviceIds()->mmiId() == found) {
                    found = device.busId();
                    trace.info(sFoundUpdateableDeviceAtIndex, sPrefix, found, i);
                }
            }
        }
    }
    if (deviceIds()->mmiId() == found && deviceIds()->mmiId() == disconnected)
        trace.info(sNoUpdateableDevice, sPrefix);
    return disconnected != deviceIds()->mmiId() ? disconnected : found;
}

int CASWDownloadCtrlDataContainer::checkMissing(int isFinished, const CSwdlString &missing)
{
    int i = 0;
    CHBTrace trace(&traceResting);
    CSwdlLock lock(&containerMutex);
    trace.info(sSetRestingDevicesToError, sPrefix);
    dumpDeviceTable();
    int isMissing = 0;
    int count = m_deviceTable->count();
    for (i = 0; i < count; i++) {
        const CSwdlDevice &device = (*m_deviceTable)[i];
        if ((deviceIds()->mmiAddress() == (device.busId() & 0xffff) && device.name() == mmiName && device.m_isExcluded) != 0) {
            trace.info(sSetRestingDevicesToErrorReturningFalseMMIDVDFinished, sPrefix);
            return 0;
        }
    }
    for (i = 0; i < count; i++) {
        CSwdlDevice &device = (*m_deviceTable)[i];
        if (isFinished) {
            if ((missing.compare(device.name(), 1) == 0 &&
                 ((device.deviceType() != 1 && device.deviceType() != 2) || deviceIds()->mmiId() == device.busId())) != 0) {
                isMissing = 1;
                break;
            }
        } else if (m_deviceTable->isIncomplete(i, 0, 0)) {
            if ((device.deviceType() != 1 && device.deviceType() != 2 && device.deviceType() != 3) ||
                deviceIds()->mmiId() == device.busId()) {
                if (device.deviceType() != 240 && device.m_c4 == 0) {
                    isMissing = 1;
                    device.m_updateState = 80;
                    device.m_deviceType = 240;
                    device.m_c0++;
                    trace.info(sSetRestingDevicesToErrorIsNotInDLMode, sPrefix, device.name().c_str(), device.hardware());
                }
            }
        }
    }
    currentDevices()->removeObsoleteDevices();
    dumpDeviceTable();
    trace.info(sSetRestingDevicesToError2, sPrefix, isMissing);
    return isMissing;
}

int CASWDownloadCtrlDataContainer::checkNecessaryDevices(int isUnlocked, const CSwdlString &name, unsigned instance)
{
    CHBTrace trace(&traceNecessary);
    CSwdlLock lock(&containerMutex);
    trace.info(sCheckNecessaryDevicesInDownloadMode, sPrefix);
    dumpDeviceTable();
    if (isUnlocked) {
        trace.info(sCheckOnlyNavi, sPrefix, name.c_str(), instance);
        CSwdlDevice *device = m_deviceTable->findByName(name, instance);
        if (device)
            return (device->deviceType() == 3 || device->deviceType() == 1 || device->deviceType() == 2) &&
                   device->busId() != deviceIds()->mmiId();
        return 0;
    }
    int isMmiOnly = 1;
    int i = 0;
    int isMmiFinished = 0;
    int count = m_deviceTable->count();
    for (i = 0; i < count; i++) {
        const CSwdlDevice &device = (*m_deviceTable)[i];
        if (!device.m_isExcluded && m_deviceTable->isIncomplete(i, 0, 0)) {
            if (deviceIds()->mmiAddress() != (device.busId() & 0xffff) || device.name() != mmiName) {
                trace.info(sBUpdateOnlyMmiDVDFalse, sPrefix);
                isMmiOnly = 0;
            }
        }
        if ((deviceIds()->mmiAddress() == (device.busId() & 0xffff) && device.name() == mmiName && device.m_isExcluded) != 0) {
            trace.info(sBUpdateMmiDVDFinishedTrue, sPrefix);
            isMmiFinished = 1;
        }
    }
    int isMissing = 0;
    for (i = 0; i < count; i++) {
        const CSwdlDevice &device = (*m_deviceTable)[i];
        if ((device.deviceType() == 3 || device.deviceType() == 1 || device.deviceType() == 2) && !device.m_isExcluded &&
            m_deviceTable->isIncomplete(i, 0, 0) && device.busId() != deviceIds()->mmiId()) {
            if (device.name() != mmiName) {
                trace.info(sNonDVDDeviceIsAvailable, sPrefix, device.name().c_str());
                return 1;
            }
            if ((deviceIds()->mmiAddress() == (device.busId() & 0xffff) && device.name() == mmiName && isMmiOnly) != 0) {
                trace.info(sUpdateOnlyMMIDVD, sPrefix);
                return 1;
            }
        }
        if (!device.m_isExcluded && m_deviceTable->isIncomplete(i, 0, 0) && device.deviceType() != 3 &&
            device.deviceType() != 1 && device.deviceType() != 2)
            isMissing = 1;
    }
    if (isMissing) {
        if (isMmiFinished) {
            trace.info(sOneNecessaryDeviceIsnTInDLMode, sPrefix);
            return 1;
        }
        trace.info(sOneNecessaryDeviceIsnTInDLMode2, sPrefix);
        return 0;
    }
    trace.info(sAllNecessaryDevicesInDLmode, sPrefix);
    return 1;
}
