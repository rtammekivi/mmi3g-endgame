/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceConnected __asm__("d_09ce3828");
extern const CHBTraceInfo traceContinue __asm__("d_09ce3834");
extern const CHBTraceInfo traceAborted __asm__("d_09ce3870");
extern const char sEmpty[] __asm__("s_095b3bfc");
extern const char sCACtrlSoftwareDownloadCpp[] __asm__("s_095b3bd4");
extern const char sContinueDownloadWithConnectedDevicesRemove0xFromCurrentDevices[] __asm__("s_095b5584");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sContinueDownloadWithConnectedDevicesKeep0xAsCurrentDevice[] __asm__("s_095b55d0");
extern const char sContinueDownloadWithConnectedDevicesCallProcessNextDevice0[] __asm__("s_095b5620");
extern const char sContinueDownload0xContinueWith0x[] __asm__("s_095b5664");
extern const char sContinueDownload0xContinueWithNextDevice[] __asm__("s_095b5694");
extern const char sProcessTimerDeviceAborted0x[] __asm__("s_095b56cc");
extern const char sAllNecessaryDevicesAreInDownloadMode[] __asm__("s_095b54b0");
extern const char sSomeDevicesAreNotInDownloadMode[] __asm__("s_095b54f4");

static inline int isOneOf(int state, int a, int b)
{
    return state == a || state == b;
}

void CACtrlSoftwareDownload::removeDevice(unsigned id)
{
    currentDevices()->remove(id);
    int i = m_blockSizes.find(id);
    m_blockSizes.remove(i, i);
    i = m_descriptions.find(id);
    m_descriptions.remove(i, i);
    if (currentDevices()->openRequest(id)->m_handle != -1) {
        unsigned instance = currentDevices()->idOfInstance(id);
        m_container->continueOpen(id, instance);
        currentDevices()->removeInstance(instance);
        currentDevices()->removeOpenRequest(id);
    }
    currentDevices()->clear(id);
}

void CACtrlSoftwareDownload::continueDownloadWithConnectedDevices()
{
    CHBTrace trace(&traceConnected);
    int removed = 0;
    for (int i = currentDevices()->count() - 1; i >= 0; i++) {
        unsigned id = currentDevices()->idAt(i);
        CSwdlDevice *device = m_container->deviceTable().findByBusId(id, sEmpty);
        if (!device)
            hbAssertFailed(5247, sCACtrlSoftwareDownloadCpp);
        if (device->m_isExcluded || device->m_deviceType == 240 || device->m_updateState == 80) {
            trace.info(sContinueDownloadWithConnectedDevicesRemove0xFromCurrentDevices, sPrefix, id);
            currentDevices()->remove(id);
            removed++;
        } else {
            trace.info(sContinueDownloadWithConnectedDevicesKeep0xAsCurrentDevice, sPrefix, id, device->isExcluded(), device->deviceType(), device->updateStatus());
        }
    }
    for (int i = 0; i < removed; i++) {
        trace.info(sContinueDownloadWithConnectedDevicesCallProcessNextDevice0, sPrefix);
        processNextDevice(0);
    }
    if (removed == 0)
        processNextDevice(0);
}

void CACtrlSoftwareDownload::continueDownload(unsigned id)
{
    CHBTrace trace(&traceContinue);
    if (m_container->downloadState().isFinished()) {
        unsigned device = currentDevices()->idAt(0);
        int state = m_states.stateOf(device);
        if (isOneOf(state, 4, 9) || state == 8) {
            int isUnlocked = currentDevices()->getUnexpectedUnlockOccuredDuringDownload(id);
            if (isUnlocked) {
                continueNaviDownloadAfterUnexpectedUnlock(id);
            } else {
                CSwdlDevice *entry = m_container->deviceTable().findByName(currentDevices()->missingDevices(0),
                                                                           currentDevices()->hwInstanceAt(0));
                if (entry)
                    currentDevices()->add(device, entry->name(), entry->hardware(), isUnlocked);
                m_states.setFinalState(9);
                sendDownloadControlStartDownload(device);
                m_timers->startWaitForDevice(device);
            }
        }
    } else {
        for (int i = 0; i < m_states.m_devices.count(); i++) {
            unsigned device = m_states.m_devices.at(i).m_id;
            if (device == id || m_ids->mmiId() == id) {
                int state = m_states.stateOf(device);
                if ((state == 2 || state == 3 || state == 8) != 0) {
                    if (currentDevices()->getUnexpectedUnlockOccuredDuringDownload(device)) {
                        trace.info(sContinueDownload0xContinueWith0x, sPrefix, id, device);
                        continueDownloadAfterUnexpectedUnlock(device);
                    } else {
                        trace.info(sContinueDownload0xContinueWithNextDevice, sPrefix, id);
                        processNextDevice(0);
                    }
                    if (m_ids->mmiId() != id)
                        break;
                }
            }
        }
    }
}

void CACtrlSoftwareDownload::processTimerDeviceAborted(unsigned id)
{
    CHBTrace trace(&traceAborted);
    trace.info(sProcessTimerDeviceAborted0x, sPrefix, id);
    m_timers->removeDeviceAborted(id);
    if (m_container->isEndRequested())
        return;
    if (m_container->downloadState().isFinished() || m_isAbortedByUser) {
        m_isAbortedByUser = 0;
        finishDownload(0);
    } else {
        CSwdlDevice *device = m_container->deviceTable().findByBusId(id, sEmpty);
        if (device)
            device->m_deviceType = 7;
        else
            m_container->setOneDisconnectedDeviceToError();
        removeDevice(id);
        if (m_container->checkNecessaryDevices(0, sEmpty, 0)) {
            trace.info(sAllNecessaryDevicesAreInDownloadMode, sPrefix);
            processNextDevice(0);
        } else {
            trace.info(sSomeDevicesAreNotInDownloadMode, sPrefix);
            currentDevices()->removePrevious(id);
            currentDevices()->removeAvailable(id);
            CSwdlString missing;
            if (m_container->downloadState().isFinished())
                missing = currentDevices()->missingDevices(0);
            CASWDownloadCtrlDataContainer *container = m_container;
            container->checkMissing(container->downloadState().isFinished(), missing);
            m_container->reportMissing();
            m_states.setState(2);
        }
    }
}
