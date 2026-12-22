/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceFinished __asm__("d_09ce3a08");
extern const CHBTraceInfo traceState __asm__("d_09ce3a14");
extern const char sFinishedDownloadNameFileType[] __asm__("s_095b56f0");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sCACtrlSoftwareDownloadCpp[] __asm__("s_095b3bd4");
extern const char sDeviceFinishedDownloadProceedWithNext[] __asm__("s_095b5720");
extern const char sEmpty[] __asm__("s_095b3bfc");
extern const char sAllNecessaryDevicesAreInDownloadMode[] __asm__("s_095b54b0");
extern const char sSomeDevicesAreNotInDownloadMode[] __asm__("s_095b54f4");

void CACtrlSoftwareDownload::processDeviceFinishedDownload(CSwdlDevice *device, int state)
{
    CHBTrace trace(&traceFinished);
    unsigned id = device->busId();
    trace.info(sFinishedDownloadNameFileType, sPrefix, id, device->name().c_str(), currentDevices()->openMode(id));
    currentDevices()->clearTransfer(id);
    clearFile(id);
    m_container->closeFile(id);
    CSwdlDevice *description = currentDescription(id);
    if (!description) {
        hbAssertFailed(4368, sCACtrlSoftwareDownloadCpp);
    } else {
        description->m_isExcluded = 1;
        m_container->mmiControl()->notify(39, 0, description->name(), description->hardware());
    }
    trace.info(sDeviceFinishedDownloadProceedWithNext, sPrefix, id);
    m_timers->stopWaitForDevice(id);
    m_timers->stopKeepAlive(id, 1);
    device->m_deviceType = state;
    if (m_container->updateDevice(1, device))
        m_monitor.update(device, 0);
    m_container->setDeviceFinished(id);
    sendDownloadStatus(id);
    removeDevice(id);
    currentDevices()->removePrevious(id);
    currentDevices()->removeAvailable(id);
    if (m_container->downloadState().isFinished()) {
        finishDownload(0);
    } else {
        if (m_container->checkNecessaryDevices(0, sEmpty, 0)) {
            trace.info(sAllNecessaryDevicesAreInDownloadMode, sPrefix);
            processNextDevice(0);
        } else {
            trace.info(sSomeDevicesAreNotInDownloadMode, sPrefix);
            m_container->checkMissing(0, sEmpty);
            m_container->reportMissing();
            m_states.setState(2);
        }
    }
}
