/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceNext __asm__("d_09ce3a20");
extern const CHBTraceInfo traceUnlock __asm__("d_09ce39fc");
extern const char sContinueDownloadAfterUnexpectedUnlockCurrentDeviceIDs[] __asm__("s_095b537c");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sContinueDownloadAfterUnexpectedUnlockCurrentDeviceNames[] __asm__("s_095b53c4");
extern const char sContinueDownloadAfterUnexpectedUnlockCurrentHwInstances[] __asm__("s_095b5408");
extern const char sPEntryIs0[] __asm__("s_095b544c");
extern const char sPEntryGetIdIsInvalid[] __asm__("s_095b5460");
extern const char sPEntryGetDownloadStateIsSetToError[] __asm__("s_095b5480");
extern const char sEmpty[] __asm__("s_095b3bfc");
extern const char sAllNecessaryDevicesAreInDownloadMode[] __asm__("s_095b54b0");
extern const char sSomeDevicesAreNotInDownloadMode[] __asm__("s_095b54f4");
extern const char sContinueDownloadWithDevice0xAndBlocksize[] __asm__("s_095b5534");

void CACtrlSoftwareDownload::continueDownloadAfterUnexpectedUnlock(unsigned id)
{
    CHBTrace trace(&traceUnlock);
    currentDevices()->setUnlocked(id, 0);
    trace.info(sContinueDownloadAfterUnexpectedUnlockCurrentDeviceIDs, sPrefix, id, currentDevices()->dumpIds().c_str());
    trace.info(sContinueDownloadAfterUnexpectedUnlockCurrentDeviceNames, sPrefix, currentDevices()->dumpNames().c_str());
    trace.info(sContinueDownloadAfterUnexpectedUnlockCurrentHwInstances, sPrefix, currentDevices()->dumpHwInstances().c_str());
    CSwdlDevice *device = 0;
    for (signed char i = 0; i < currentDevices()->count(); i++) {
        device = m_container->deviceTable().findByName(currentDevices()->nameAt(i), currentDevices()->hwInstanceAt(i));
        if (device && (m_ids->mmiId() == id || device->busId() == id))
            break;
    }
    if (!device || m_ids->mmiId() == device->busId() || device->deviceType() == 240) {
        if (!device) {
            trace.info(sPEntryIs0, sPrefix);
        } else if (m_ids->mmiId() == device->busId()) {
            trace.info(sPEntryGetIdIsInvalid, sPrefix);
        } else if (device->deviceType() == 240) {
            trace.info(sPEntryGetDownloadStateIsSetToError, sPrefix);
        }
        if (m_container->checkNecessaryDevices(0, CSwdlString(sEmpty), 0)) {
            trace.info(sAllNecessaryDevicesAreInDownloadMode, sPrefix);
            processNextDevice(0);
        } else {
            trace.info(sSomeDevicesAreNotInDownloadMode, sPrefix);
            currentDevices()->clearKeepAlives();
            currentDevices()->clearModes();
            CSwdlString missing;
            if (m_container->downloadState().isFinished())
                missing = currentDevices()->nameAt(0);
            CASWDownloadCtrlDataContainer *container = m_container;
            container->checkMissing(container->downloadState().isFinished(), missing);
            m_container->reportMissing();
            m_states.setState(2);
        }
    } else {
        for (signed char i = 0; i < currentDevices()->count(); i++) {
            CSwdlDevice *current = currentDevices()->descriptionAt(i);
            unsigned currentId = currentDevices()->idAt(i);
            if (m_ids->mmiId() == id || id == currentId) {
                setDescription(currentId, current);
                if (current) {
                    m_blockSizes.set(currentId, current->m_30);
                    trace.info(sContinueDownloadWithDevice0xAndBlocksize, sPrefix, currentId, current->m_30);
                    m_states.setStateOf(3, currentId);
                    if (sendDownloadControlAvailable(currentId, 1)) {
                        if (!m_container->downloadState().isFinished())
                            currentDevices()->setEvent(currentId, 9, 1);
                        currentDevices()->removeAvailable(currentId);
                        m_timers->startWaitForDevice(currentId);
                    }
                }
            }
        }
    }
}
