/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls -fno-defer-pop */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceErrorInfo __asm__("d_09ce3900");
extern const char sEmpty[] __asm__("s_095b3bfc");
extern const char sContinuingDownloadDeviceAfterError[] __asm__("s_095b5c04");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sAllNecessaryDevicesAreInDownloadMode[] __asm__("s_095b54b0");
extern const char sSomeDevicesAreNotInDownloadMode[] __asm__("s_095b54f4");

void CACtrlSoftwareDownload::continueAfterErrorInfo(int isRetry, unsigned id)
{
    CHBTrace trace(&traceErrorInfo);
    if (m_ids->mmiId() == id)
        return;
    CSwdlDevice *device = m_container->deviceTable().findByBusId(id, CSwdlString(sEmpty));
    if (isRetry) {
        m_container->logEvent(currentDevices()->uniqueName(id), 259, CSwdlString(sEmpty), -1);
        setDescription(id, device);
        currentDevices()->clearTransfer(id);
        clearFile(id);
        m_container->closeFile(id);
        trace.info(sContinuingDownloadDeviceAfterError, sPrefix, id);
        if (device)
            m_blockSizes.set(id, device->m_30);
        m_states.setStateOf(3, id);
        if (sendDownloadControlAvailable(id, 1)) {
            if (!m_container->downloadState().isFinished())
                currentDevices()->setEvent(id, 9, 1);
            currentDevices()->removeAvailable(id);
            m_timers->startWaitForDevice(id);
        }
    } else {
        m_container->logEvent(currentDevices()->uniqueName(id), 258, CSwdlString(sEmpty), -1);
        if (device) {
            device->m_deviceType = 240;
            unsigned char index = device->index();
            m_container->mmiControl()->notify(39, 0, device->name(), index);
        }
        currentDevices()->clearTransfer(id);
        clearFile(id);
        m_container->closeFile(id);
        removeDevice(id);
        if (m_container->checkNecessaryDevices(0, CSwdlString(sEmpty), 0)) {
            trace.info(sAllNecessaryDevicesAreInDownloadMode, sPrefix);
            processNextDevice(0);
        } else {
            trace.info(sSomeDevicesAreNotInDownloadMode, sPrefix);
            currentDevices()->removePrevious(id);
            currentDevices()->removeAvailable(id);
            CSwdlString missing;
            if (m_container->downloadState().isFinished())
                missing = currentDevices()->name(id);
            CASWDownloadCtrlDataContainer *container = m_container;
            container->checkMissing(container->downloadState().isFinished(), missing);
            m_container->reportMissing();
            m_states.setState(2);
        }
    }
}
