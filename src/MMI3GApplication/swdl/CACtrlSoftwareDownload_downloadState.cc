/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceState __asm__("d_09ce3a14");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sLateDownloadState[] __asm__("s_095b5754");
extern const char sDownloadState[] __asm__("s_095b57c0");
extern const char sAllNecessaryDevicesAreInDownloadMode[] __asm__("s_095b54b0");
extern const char sSomeDevicesAreNotInDownloadMode[] __asm__("s_095b54f4");
extern const char sAllNecessaryDevicesReady[] __asm__("s_095b5818");
extern const char sSomeDevicesNotReady[] __asm__("s_095b5848");

void CACtrlSoftwareDownload::processDeviceSetsDownloadState(CSwdlDevice *const device, int isLate, const CSwdlString &name, int state,
                                                            unsigned id)
{
    CHBTrace trace(&traceState);
    if (isLate) {
        trace.info(sLateDownloadState, sPrefix, id);
        device->m_updateState = 0;
    } else {
        trace.info(sDownloadState, sPrefix, id);
    }
    device->m_deviceType = state;
    if (m_container->updateDevice(1, device))
        m_monitor.update(device, 0);
    m_stub->setDownloadStatus(state, id);
    m_stub->sendDownloadStatus(id);
    if (stateOf(id) == 8 && name.compare(m_currentName, 1) == 0 && device->hardware() == m_currentInstance)
        processWaitForEachDeviceAfterSendDlModeTimeout();
    int isUnlocked = 0;
    int &unlocked = isUnlocked;
    if (currentDevices()->getUnexpectedUnlockOccuredDuringDownload(id) && currentDevices()->isKeepAliveRunning(id))
        unlocked = 1;
    unsigned instance = 0;
    int isRebooting = currentDevices()->isRebooting(id);
    if (isRebooting || isUnlocked)
        instance = currentDevices()->instanceOf(id);
    if (m_container->checkNecessaryDevices(isRebooting || isUnlocked, name, instance)) {
        if (stateOf(id) != 3 && stateOf(id) != 5 && stateOf(id) != 10 && stateOf(id) != 6) {
            if (isLate) {
                trace.info(sAllNecessaryDevicesAreInDownloadMode, sPrefix);
                m_container->setAllDevicesReady();
            } else {
                trace.info(sAllNecessaryDevicesReady, sPrefix);
            }
            if (isUnlocked)
                continueDownloadAfterUnexpectedUnlock(id);
            else
                processNextDevice(isRebooting ? id : 0);
        }
    } else {
        if (isLate)
            trace.info(sSomeDevicesAreNotInDownloadMode, sPrefix);
        else
            trace.info(sSomeDevicesNotReady, sPrefix);
    }
}
