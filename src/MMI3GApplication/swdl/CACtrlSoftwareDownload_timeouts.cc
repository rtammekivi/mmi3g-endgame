/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceStatus __asm__("d_09ce3930");
extern const CHBTraceInfo traceDeadDevice __asm__("d_09ce3b70");
extern const CHBTraceInfo traceFlashTimeout __asm__("d_09ce3b88");
extern const CHBTraceInfo traceKeepAliveTimeout __asm__("d_09ce3a74");
extern const CHBTraceInfo traceOpenError __asm__("d_09ce3aa4");
extern const char sCACtrlSoftwareDownloadCpp[] __asm__("s_095b3bd4");
extern const char sSendDownloadStatusFor0xAbortedPCurrentDeviceDescriptionIs0[] __asm__("s_095b4980");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sSendDownloadStatusTo[] __asm__("s_095b49cc");
extern const char sWaitForReconnecting0x[] __asm__("s_095b49ec");
extern const char sEmpty[] __asm__("s_095b3bfc");
extern const char sTimeoutForTWAITFLASH0x[] __asm__("s_095b4a70");
extern const char sHandleFlashTimeoutForTheCaseThatA[] __asm__("s_095b4a94");
extern const char sStartTimerWaitForDevicesIsCalledNOW[] __asm__("s_095b4adc");
extern const char sUnhandledTimeoutTWAITFLASH[] __asm__("s_095b4b08");
extern const char sTimeoutForTWAITKEEPALIVE[] __asm__("s_095b4bc8");
extern const char sDeadDevice0x[] __asm__("s_095b4bec");
extern const char sUnhandledTimeoutTWAITKEEPALIVE[] __asm__("s_095b4c04");
extern const char sProcessOpenError[] __asm__("s_095b4c7c");
extern const char sRetryAfterCDErrorWhileReadingOpenFailedSend[] __asm__("s_095b4c94");

CSwdlDevice *CACtrlSoftwareDownload::currentDescription(unsigned id)
{
    int i = m_descriptions.find(id);
    if (i != -1)
        return m_descriptions.valueAt(i);
    hbAssertFailed(6028, sCACtrlSoftwareDownloadCpp);
    return 0;
}

void CACtrlSoftwareDownload::sendDownloadStatus(unsigned id)
{
    CHBTrace trace(&traceStatus);
    CSwdlDevice *device = currentDescription(id);
    if (!device) {
        hbAssertFailed(3665, sCACtrlSoftwareDownloadCpp);
        trace.info(sSendDownloadStatusFor0xAbortedPCurrentDeviceDescriptionIs0, sPrefix, id);
        return;
    }
    trace.info(sSendDownloadStatusTo, sPrefix, device->m_deviceType, id);
    m_stub->setDownloadStatus(device->m_deviceType, id);
    m_stub->sendDownloadStatus(id);
}

void CACtrlSoftwareDownload::reportDeadDevice(unsigned id)
{
    CHBTrace trace(&traceDeadDevice);
    if (!currentDevices()->isKeepAliveRequested(id)) {
        trace.info(sWaitForReconnecting0x, sPrefix, id);
        CSwdlDevice *device = currentDescription(id);
        if (device) {
            m_container->setFlashTimeout(0, id);
            device->m_c4 = 0;
        }
        m_container->logEvent(currentDevices()->uniqueName(id), 289, sEmpty, -1);
        currentDevices()->addPrevious(id, currentDevices()->name(id), currentDevices()->instanceOf(id));
        m_container->setDeviceLost(id);
    }
}

void CACtrlSoftwareDownload::processFlashTimeoutVoid(unsigned id)
{
    CHBTrace trace(&traceFlashTimeout);
    trace.info(sTimeoutForTWAITFLASH0x, sPrefix, id);
    m_timers->stopFlash(id);
    if (m_states.stateOf(id) == 6) {
        reportDeadDevice(id);
    } else if (currentDevices()->getCriticalUnlockDuringFlashTimeout(id)) {
        trace.info(sHandleFlashTimeoutForTheCaseThatA, sPrefix);
        currentDevices()->setCriticalUnlock(id, 0);
        CSwdlDevice *device = currentDescription(id);
        if (!device) {
            hbAssertFailed(3196, sCACtrlSoftwareDownloadCpp);
        } else {
            m_container->setFlashTimeout(0, id);
            device->setFlashing(0);
        }
        if (m_states.state() != 0) {
            m_timers->startWaitForDevices();
            trace.info(sStartTimerWaitForDevicesIsCalledNOW, sPrefix);
        }
    } else {
        trace.info(sUnhandledTimeoutTWAITFLASH, sPrefix);
    }
}

static inline int isOneOf(int state, int a, int b)
{
    return state == a || state == b;
}

void CACtrlSoftwareDownload::processKeepAliveTimeout(unsigned id)
{
    CHBTrace trace(&traceKeepAliveTimeout);
    trace.info(sTimeoutForTWAITKEEPALIVE, sPrefix);
    int state = m_states.stateOf(id);
    if (isOneOf(state, 5, 3) || isOneOf(state, 10, 9) || state == 6 || m_states.state() == 1 || state == 4) {
        trace.info(sDeadDevice0x, sPrefix, id);
        reportDeadDevice(id);
    } else {
        trace.info(sUnhandledTimeoutTWAITKEEPALIVE, sPrefix);
        m_states.continueUpdate();
    }
}

void CACtrlSoftwareDownload::processOpenError(int handle)
{
    CHBTrace trace(&traceOpenError);
    trace.info(sProcessOpenError, sPrefix);
    unsigned id = currentDevices()->idOfHandle(handle);
    CSwdlDevice *device = currentDescription(id);
    if (m_states.stateOf(id) != 5 || currentDevices()->transferState(id) != 1 || !device)
        return;
    device->m_updateState = 33;
    m_timers->stopFileProcessing(id);
    currentDevices()->clearTransfer(id);
    clearFile(id);
    if (!currentDevices()->isReadRetried(id)) {
        if (!currentDevices()->openMode(id))
            m_stub->setOpenFileError(id, 32, 33);
        else
            m_stub->setOpenSystemFileError(id, 32, 33);
    } else {
        trace.info(sRetryAfterCDErrorWhileReadingOpenFailedSend, sPrefix);
        sendGetBlockError(id, 35);
        currentDevices()->setReadRetried(id, 0);
    }
}
