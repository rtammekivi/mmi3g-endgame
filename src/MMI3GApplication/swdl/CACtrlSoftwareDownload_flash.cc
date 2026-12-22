/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceFlashStart __asm__("d_09ce3ae0");
extern const CHBTraceInfo traceCloseFile __asm__("d_09ce3b34");
extern const char sNotAllowedForDevice[] __asm__("s_095b4d58");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sProcessFlashTimeoutStartResultFor0x[] __asm__("s_095b4d7c");
extern const char sCACtrlSoftwareDownloadCpp[] __asm__("s_095b3bd4");
extern const char sProcessFlashTimeoutStartResult2For0x[] __asm__("s_095b4db0");
extern const char sText[] __asm__("s_095b3c40");
extern const char sProcessFlashTimeoutStartResult[] __asm__("s_095b4de4");
extern const char sFunctionCallToContainerCloseFileFailed[] __asm__("s_095b4e08");
extern const char sSendingCloseFileSuccessToDevice[] __asm__("s_095b4e38");
extern const char sProcessCloseFileStartResult[] __asm__("s_095b4e6c");

void CACtrlSoftwareDownload::processFlashTimeoutStartResult(int timeout, unsigned id)
{
    CHBTrace trace(&traceFlashStart);
    if (!currentDevices()->isKeepAliveRunning(id) || (m_states.stateOf(id) != 6 && m_states.stateOf(id) != 5)) {
        trace.info(sNotAllowedForDevice, sPrefix, id);
        m_states.setAborted(id);
        m_stub->setFlashTimeoutError(id, 32, 1);
        return;
    }
    CSwdlDevice *device = currentDescription(id);
    if (m_states.stateOf(id) == 5) {
        trace.info(sProcessFlashTimeoutStartResultFor0x, sPrefix, timeout, id);
        if (timeout) {
            m_timers->stopKeepAlive(id, 1);
            m_timers->startFlash(timeout, id);
            m_container->setFlashTimeout(timeout, id);
            m_states.setStateOf(6, id);
            if (!device)
                hbAssertFailed(2461, sCACtrlSoftwareDownloadCpp);
            else
                device->setFlashing(1);
            currentDevices()->setCriticalUnlock(id, 0);
            m_container->setPhase(id, 0);
        }
    } else if (m_states.stateOf(id) == 6) {
        trace.info(sProcessFlashTimeoutStartResult2For0x, sPrefix, timeout, id);
        m_container->setFlashTimeout(timeout, id);
        if (timeout) {
            m_timers->stopKeepAlive(id, 1);
            m_timers->startFlash(timeout, id);
        } else {
            if (device)
                device->setFlashing(0);
            m_timers->stopWaitForDevice(id);
            m_states.setStateOf(5, id);
            m_timers->startKeepAlive(id);
        }
    }
    m_stub->setFlashTimeoutResult(id, timeout);
    trace.info(sText, sPrefix, sProcessFlashTimeoutStartResult);
}

void CACtrlSoftwareDownload::processCloseFileStartResult(int handle, unsigned id)
{
    CHBTrace trace(&traceCloseFile);
    if (!currentDevices()->isKeepAliveRunning(id)) {
        m_stub->setCloseFileError(id, 32, 1);
        return;
    }
    if (currentDevices()->transferState(id) == 2) {
        unsigned instance = currentDevices()->idOfInstance(id);
        if (currentDevices()->handleOf(id) != handle) {
            m_stub->setCloseFileError(id, 32, 38);
            return;
        }
        if (!m_container->continueOpen(id, instance)) {
            trace.info(sFunctionCallToContainerCloseFileFailed, sPrefix);
            m_stub->setCloseFileError(id, 32, 34);
            currentDevices()->removeInstance(instance);
            return;
        }
        currentDevices()->removeInstance(instance);
    }
    CSwdlDevice *device = currentDescription(id);
    if (device && currentDevices()->openMode(id) == 2)
        device->m_bc = 1;
    currentDevices()->setEvent(id, 7, 1);
    currentDevices()->clearTransfer(id);
    clearFile(id);
    trace.info(sSendingCloseFileSuccessToDevice, sPrefix, 1);
    m_stub->setCloseFileResult(id, 1);
    trace.info(sText, sPrefix, sProcessCloseFileStartResult);
}

void CACtrlSoftwareDownload::processMetaInfoGet(const CSwdlString &device, const CSwdlString &module, int hardware,
                                                const CSwdlString &variant, const CSwdlString &key, unsigned id)
{
    CSwdlDevice *description = currentDescription(id);
    if (m_states.stateOf(id) != 5 || !currentDevices()->isKeepAliveRunning(id) || !description) {
        m_stub->setMetaInfoError(id, 32, 1);
        return;
    }
    CSwdlString value;
    int language = description->m_language;
    if (!m_container->metaInfo()->findValue(device, module, hardware, language, variant.c_str(), key.c_str(),
                                            value)) {
        m_stub->setMetaInfoError(id, 32, 32);
        return;
    }
    m_stub->setMetaInfo(value, id);
    m_stub->sendMetaInfo(id);
}
