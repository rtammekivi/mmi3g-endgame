/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceStatus __asm__("d_09ce3990");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sMmi[] __asm__("s_095b3bfc");
extern const char sUnknownDevice[] __asm__("s_095b5874");
extern const char sFinishedInNormalMode[] __asm__("s_095b5894");
extern const char sSendError[] __asm__("s_095b58d8");
extern const char sLateStatusAfterFinish[] __asm__("s_095b5914");
extern const char sStatusNotAllowed[] __asm__("s_095b595c");
extern const char sDownloadStarted[] __asm__("s_095b5994");
extern const char sRebootRequested[] __asm__("s_095b59d8");
extern const char sStatusAfterFinish[] __asm__("s_095b59f8");
extern const char sNaviDownload[] __asm__("s_095b5a2c");
extern const char sStartedAfterReboot[] __asm__("s_095b5a68");
extern const char sDeviceAborted[] __asm__("s_095b5ad4");
extern const char sStatusWhileFinishing[] __asm__("s_095b5b18");
extern const char sStatusOfRebootingDevice[] __asm__("s_095b5b60");
extern const char sUnexpectedStatus[] __asm__("s_095b5ba4");

void CACtrlSoftwareDownload::processDownloadStatusSetGet(const CSwdlString &name, int state, unsigned id)
{
    CHBTrace trace(&traceStatus);
    CSwdlDevice *device = m_container->deviceTable().findByBusId(id, name);
    if (device == 0) {
        trace.info(sUnknownDevice, sPrefix, name.c_str(), id);
        if (state == 6 && !isNormalMode()) {
            trace.info(sFinishedInNormalMode, sPrefix);
            trace.info(sSendError, sPrefix);
            m_stub->setDownloadStatusError(id, 32, 2);
            return;
        }
    } else {
        device->setFlashing(0);
        m_container->setFlashTimeout(0, id);
        CSwdlString deviceName = device->name();
        unsigned char hardware = device->hardware();
        if (device->m_deviceType == 0xf0 && !isNormalMode()) {
            if (device->m_updateState == 0x50) {
                if (!m_container->isFinished()
                    && (stateOf(id) == 2 || stateOf(id) == 8 || stateOf(id) == 3 || stateOf(id) == 5 || stateOf(id) == 10
                        || stateOf(id) == 6)
                    && (state == 1 || state == 2)) {
                    processDeviceSetsDownloadState(device, 1, deviceName, state, id);
                    return;
                }
                if (m_container->isFinished()
                    && (stateOf(id) == 4 || stateOf(id) == 9 || stateOf(id) == 5 || stateOf(id) == 8 || stateOf(id) == 10
                        || stateOf(id) == 6)
                    && (state == 1 || state == 2)) {
                    trace.info(sLateStatusAfterFinish, sPrefix);
                    device->m_deviceType = state;
                    device->m_updateState = 0;
                    if (m_container->updateDevice(1, device))
                        m_monitor.update(device, 0);
                    m_stub->setDownloadStatus(state, id);
                    m_stub->sendDownloadStatus(id);
                    if (stateOf(id) == 8 && deviceName.compare(m_currentName, 1) == 0 && device->hardware() == m_currentInstance)
                        processWaitForEachDeviceAfterSendDlModeTimeout();
                    if (m_container->checkNecessaryDevices(1, deviceName, hardware) && stateOf(id) != 4)
                        processWaitForDevicesTimeout();
                    return;
                }
            }
            trace.info(sStatusNotAllowed, sPrefix);
            m_stub->setDownloadStatusError(id, 32, 64);
            return;
        }
        if (currentDevices()->isKeepAliveRunning(id) && stateOf(id) == 3 && state == 3) {
            trace.info(sDownloadStarted, sPrefix, state);
            setStateOf(5, id);
            m_timers->stopWaitForDevice(id);
            m_timers->startKeepAlive(id);
            device->m_deviceType = state;
            if (m_container->updateDevice(1, device))
                m_monitor.update(device, 0);
            sendDownloadStatus(id);
            currentDevices()->setHardware(id, 0, 1);
            return;
        }
        if (currentDevices()->isKeepAliveRunning(id) && (stateOf(id) == 3 || stateOf(id) == 5) && state == 5) {
            trace.info(sRebootRequested, sPrefix, id);
            m_ids->mmiAddress();
            m_isRebootExpected = 1;
            currentDevices()->setRebooting(id, 1);
            setStateOf(10, id);
            m_timers->stopWaitForDevice(id);
            m_timers->stopKeepAlive(id, 1);
            device->m_deviceType = state;
            if (m_container->updateDevice(1, device))
                m_monitor.update(device, 0);
            sendDownloadStatus(id);
            if (!m_container->isFinished())
                currentDevices()->setEvent(id, 6, 1);
            m_timers->startWaitForReboot(id);
            return;
        }
        if (currentDevices()->isKeepAliveRunning(id) && stateOf(id) == 3 && state == 6) {
            processDeviceFinishedDownload(device, state);
            return;
        }
        if (!m_container->isFinished()
            && (stateOf(id) == 2 || stateOf(id) == 8 || stateOf(id) == 3 || stateOf(id) == 5 || stateOf(id) == 10
                || stateOf(id) == 6)) {
            if ((state == 1 || state == 2 || state == 0xf0) != 0) {
                if (stateOf(id) != 2 || ((state != 1 && state != 0xf0) != 0) || !currentDevices()->isRebooting(id)) {
                    processDeviceSetsDownloadState(device, 0, deviceName, state, id);
                    return;
                }
            }
        }
        if (m_container->isFinished()
            && (stateOf(id) == 4 || stateOf(id) == 9 || stateOf(id) == 5 || stateOf(id) == 8 || stateOf(id) == 10
                || stateOf(id) == 6)
            && ((state == 1 || state == 2 || state == 0xf0) != 0)) {
            trace.info(sStatusAfterFinish, sPrefix);
            device->m_deviceType = state;
            if (m_container->updateDevice(1, device))
                m_monitor.update(device, 0);
            m_stub->setDownloadStatus(state, id);
            m_stub->sendDownloadStatus(id);
            if (stateOf(id) == 8 && deviceName.compare(m_currentName, 1) == 0 && device->hardware() == m_currentInstance)
                processWaitForEachDeviceAfterSendDlModeTimeout();
            if (stateOf(id) != 9 && m_container->checkNecessaryDevices(1, deviceName, hardware))
                processWaitForDevicesTimeout();
            return;
        }
        if (CSwdlStateManager::state() == 1 && state == 8) {
            trace.info(sNaviDownload, sPrefix);
            device->m_deviceType = state;
            if (m_container->updateDevice(1, device))
                m_monitor.update(device, 0);
            currentDevices()->add(id, deviceName, hardware, 0);
            startNaviDownload();
            device->m_isLanguageOutdated = 1;
            return;
        }
        if (stateOf(id) == 9 && state == 3) {
            trace.info(sStartedAfterReboot, sPrefix, id, id);
            m_timers->stopWaitForDevice(id);
            m_timers->startKeepAlive(id);
            device->m_deviceType = state;
            if (m_container->updateDevice(1, device))
                m_monitor.update(device, 0);
            CSwdlDevice *mmi = m_container->deviceTable().findByBusId(id, CSwdlString(sMmi));
            setDescription(id, mmi);
            currentDevices()->setHardware(id, 0, 1);
            sendDownloadStatus(id);
            setStateOf(5, id);
            return;
        }
        if (currentDevices()->isKeepAliveRunning(id) && state == 7) {
            trace.info(sDeviceAborted, sPrefix);
            m_timers->stopKeepAlive(id, 1);
            device->m_deviceType = state;
            if (m_container->updateDevice(1, device))
                m_monitor.update(device, 0);
            sendDownloadStatus(id);
            m_timers->removeDeviceAborted(id);
            processTimerDeviceAborted(id);
            return;
        }
        if (currentDevices()->isKeepAliveRunning(id) && stateOf(id) == 5 && state == 6) {
            processDeviceFinishedDownload(device, state);
            return;
        }
        if (CSwdlStateManager::state() == 7 && ((state == 0 || state == 2 || state == 0xf0) != 0)) {
            trace.info(sStatusWhileFinishing, sPrefix);
            device->m_deviceType = state;
            if (m_container->updateDevice(1, device))
                m_monitor.update(device, 0);
            m_stub->setDownloadStatus(state, id);
            m_stub->sendDownloadStatus(id);
            return;
        }
        if ((stateOf(id) == 10 || CSwdlStateManager::state() == 1 || CSwdlStateManager::state() == 7)
            && ((state == 0 || state == 2 || state == 0xf0) != 0)) {
            trace.info(sStatusOfRebootingDevice, sPrefix, id, state);
            device->m_deviceType = state;
            if (m_container->updateDevice(1, device))
                m_monitor.update(device, 0);
            m_stub->setDownloadStatus(state, id);
            m_stub->sendDownloadStatus(id);
            if (currentDevices()->isRebooting(id)) {
                if (currentDevices()->contains(deviceName, hardware)) {
                    currentDevices()->setRebooting(id, 0);
                    continueDownload(id);
                }
            }
            return;
        }
    }
    trace.info(sUnexpectedStatus, sPrefix, state, name.c_str(), id, stateOf(id));
    setAborted(id);
    m_stub->setDownloadStatusError(id, 32, 1);
}
