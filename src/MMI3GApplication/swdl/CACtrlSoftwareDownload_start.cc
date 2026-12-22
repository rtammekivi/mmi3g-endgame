/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN13CSwdlIdVectorD1Ev=0x0865bc1c _ZN7CHBListIjED1Ev=0x080728e0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CSwdlLogC1Ev=0x086cb308 _ZdaPv=0x0807e79c _Znwj=0x0807e738 */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceUserInfo __asm__("d_09ce3b04");
extern const CHBTraceInfo traceOpenFile __asm__("d_09ce3b4c");
extern const CHBTraceInfo traceInitAfterStart __asm__("d_09ce39b4");
extern const CHBTraceInfo traceStartNavi __asm__("d_09ce3bdc");
extern const CHBTraceInfo traceStartDownload __asm__("d_09ce3be8");
extern const CHBTraceInfo traceStop __asm__("d_09ce3bf4");
extern const CHBTraceInfo traceStart __asm__("d_09ce3c00");
CSwdlString shortFileName(const CSwdlString &path) __asm__("FUN_086df184");
void *operator new(unsigned size) throw();
extern const char sErrorProcessUserInfoSetWrongDeviceExpected[] __asm__("s_095b4268");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sErrorProcessUserInfoSetWrongStateExpected[] __asm__("s_095b42a4");
extern const char sText[] __asm__("s_095b3c40");
extern const char sProcessUserInfoSet[] __asm__("s_095b42dc");
extern const char sCurrentHandle[] __asm__("s_095b43b4");
extern const char sProcessOpenFileStartResult[] __asm__("s_095b43f8");
extern const char sStartNaviDownload[] __asm__("s_095b4418");
extern const char sBROADCAST[] __asm__("s_095b3cf0");
extern const char sStartDownload[] __asm__("s_095b4434");
extern const char sFinishDLWrongMode[] __asm__("s_095b444c");
extern const char sNoRebootMmiAfterDownload[] __asm__("s_095b4468");
extern const char sFinishDLNothingTodo[] __asm__("s_095b4484");
extern const char sExternalEventStopDeviceDriver[] __asm__("s_095b44a4");
extern const char sStopDetectedCriticalUnlockDuringFlashTimeout[] __asm__("s_095b44cc");
extern const char sATTENTIONDetectedUnexpectedUnlock[] __asm__("s_095b4508");
extern const char sExternalEventStartDeviceDriver[] __asm__("s_095b4538");
extern const char sCurrentlyInDownloadMode[] __asm__("s_095b4560");
extern const char sStartDonTCallStartTimerWaitForDevicesNow[] __asm__("s_095b4580");
extern const char sCurrentlyInNormalMode[] __asm__("s_095b45b8");
extern const char sFakeBoloVersion[] __asm__("s_095b45d8");

void CACtrlSoftwareDownload::processUserInfoSet(int state, const CSwdlString &text, unsigned id)
{
    CHBTrace trace(&traceUserInfo);
    if (state == 225)
        return;
    if (state == 253 || state == 254) {
        if (!m_container->downloadState().isStarted() || !m_container->downloadState().isSelected()) {
            m_stub->setUserInfoError(id, 32, m_container->downloadState().isFinished() ? 5 : 4);
            return;
        }
        return;
    }
    keepAliveProcessing(id);
    if (!currentDevices()->isKeepAliveRunning(id) || m_states.stateOf(id) != 5) {
        if (!currentDevices()->isKeepAliveRunning(id))
            trace.info(sErrorProcessUserInfoSetWrongDeviceExpected, sPrefix, id, currentDevices()->dumpIds().c_str());
        if (m_states.stateOf(id) != 5) {
            trace.info(sErrorProcessUserInfoSetWrongStateExpected, sPrefix, 5);
            m_states.setAborted(id);
        }
        m_stub->setUserInfoError(id, 32, 1);
        return;
    }
    if (!currentDevices()->setUserInfo(id, state, text)) {
        m_stub->setUserInfoError(id, 32, 41);
        return;
    }
    trace.info(sText, sPrefix, sProcessUserInfoSet);
}

void CACtrlSoftwareDownload::processOpenFileStartResult(const CSwdlString &device, const CSwdlString &name, int mode,
                                                        const CSwdlString &path, unsigned id)
{
    CHBTrace trace(&traceOpenFile);
    if (!currentDevices()->isKeepAliveRunning(id) || m_states.stateOf(id) != 5) {
        m_stub->setOpenFileError(id, 32, 1);
        return;
    }
    if (currentDevices()->transferState(id) != 0) {
        m_stub->setOpenFileError(id, 32, 36);
        return;
    }
    currentDevices()->setFilePath(id, path);
    m_processingCount = 0;
    int handle = m_container->openFile(id, path, 1);
    if (!handle) {
        currentDevices()->setInstance(0, id);
        m_stub->setOpenFileError(id, 32, 33);
        return;
    }
    currentDevices()->setHandle(handle, id);
    setFile(id, name, shortFileName(path));
    trace.info(sCurrentHandle, sPrefix, handle);
    currentDevices()->setTransferState(id, 1);
    m_timers->startOpenFile(id);
    currentDevices()->setOpenMode(id, 0);
    trace.info(sText, sPrefix, sProcessOpenFileStartResult);
}

void CACtrlSoftwareDownload::initAfterStartDownload()
{
    CHBTrace trace(&traceInitAfterStart);
    currentDevices()->clearTransfers();
    currentDevices()->clearKeepAlives();
    m_container->closeFiles();
    m_container->clearErrors();
    currentDevices()->setUnexpectedUnlockOccuredDuringDownload(1);
    m_unexpectedUnlocks = 0;
    m_isAbortedByUser = 0;
    m_container->setDevicesLogged(0);
    m_container->setErrorsLogged(0);
    updateMmiAsLastDevice(m_ids->mmiId(), 1);
}

void CACtrlSoftwareDownload::startNaviDownload()
{
    CHBTrace trace(&traceStartNavi);
    trace.info(sStartNaviDownload, sPrefix);
    if (m_states.state() != 1)
        return;
    m_container->downloadState().setFinished(1);
    initAfterStartDownload();
    setDownloadActiveState(0);
    currentDevices()->clearKeepAlives();
    currentDevices()->clearModes();
    m_timers->startWaitForDevices();
    unsigned id = currentDevices()->idAt(0);
    m_stub->setDownloadControl(sBROADCAST, 0xfff, 1, id);
    m_stub->sendDownloadControl(id);
    m_states.setStateOf(4, id);
}

void CACtrlSoftwareDownload::startDownload()
{
    CHBTrace trace(&traceStartDownload);
    trace.info(sStartDownload, sPrefix);
    if (m_states.state() != 1 && m_states.state() != 0) {
        trace.info(sFinishDLWrongMode, sPrefix);
        m_states.continueUpdate();
        m_container->notifyFinished();
        return;
    }
    initAfterStartDownload();
    m_container->downloadState().setFinished(0);
    setDownloadActiveState(0);
    currentDevices()->setEvent(m_ids->mmiId(), 5, 1);
    currentDevices()->clearKeepAlives();
    m_container->setPhase(1, 0);
    if (m_container->isMmiRebootRequired()) {
        int isAllowed = m_container->metaInfo()->isSet(sNoRebootMmiAfterDownload) ^ 1;
        if (isAllowed)
            m_container->prepareMmiReboot();
    }
    currentDevices()->clearErrors();
    if (prepareDownload()) {
        m_timers->startWaitForDevices();
        m_container->initRepeatCounter();
        if (m_log) {
            delete m_log;
            m_log = 0;
        }
        m_log = new CSwdlLog;
    } else {
        m_container->dumpDeviceTable();
        trace.info(sFinishDLNothingTodo, sPrefix);
        setDownloadActiveState(1);
        currentDevices()->setEvent(m_ids->mmiId(), 12, 1);
        currentDevices()->clearModes();
        m_timers->stopDeviceAborted(0xffff);
        m_states.setNormalMode(1);
        m_container->notifyFinished();
    }
}

void CACtrlSoftwareDownload::stop()
{
    CHBTrace trace(&traceStop);
    trace.info(sExternalEventStopDeviceDriver, sPrefix);
    m_states.continueUpdate();
    currentDevices()->stop();
    m_container->resetDeviceId();
    m_container->downloadState().setStarted(0);
    m_container->saveState();
    if (!m_states.allReached(6) || currentDevices()->hasCriticalUnlockDuringFlashTimeout()) {
        currentDevices()->setCriticalUnlockDuringFlashTimeout(m_states.idsInState(6));
        trace.info(sStopDetectedCriticalUnlockDuringFlashTimeout, sPrefix);
    } else {
        m_timers->stopWait(m_ids->mmiId());
    }
    m_timers->stopWaitAfterStartApplication(1);
    if (!isNormalMode()) {
        currentDevices()->checkUnexpectedUnlocks(m_isRebootExpected);
        if (!m_isRebootExpected) {
            trace.info(sATTENTIONDetectedUnexpectedUnlock, sPrefix);
            m_timers->stopKeepAlive(m_ids->mmiId(), 1);
            m_timers->stopFileProcessing(m_ids->mmiId());
            m_stub->unblockOpenFile();
            m_stub->unblockOpenSystemFile();
            m_stub->unblockGetBlock();
            m_stub->unblockGetBlockEx();
            m_unexpectedUnlocks++;
            if (!m_container->downloadState().isFinished())
                currentDevices()->setEvent(m_ids->mmiId(), 3, 1);
        }
        currentDevices()->clearTransfers();
        clearFile(m_ids->mmiId());
        m_container->closeFiles();
    }
    if (m_states.state() != 7) {
        m_states.setFinalState(0);
        if (!m_container->isMonitorDisabled())
            m_monitor.stop();
    } else {
        m_isStartupPending = 1;
        m_timers->stopWaitForDevices(1);
    }
}

void CACtrlSoftwareDownload::notifyStart()
{
    int event = 1;
    if (currentDevices()->hasCriticalUnlockDuringFlashTimeout()) {
        event = 2;
        CSwdlIdVector ids = currentDevices()->idsWithCriticalUnlock();
        for (int i = 0; i < ids.count(); i++)
            currentDevices()->setEvent(ids[i], 2, 1);
    }
    if (!m_container->downloadState().isFinished())
        currentDevices()->setEvent(m_ids->mmiId(), event, 1);
}

void CACtrlSoftwareDownload::start()
{
    CHBTrace trace(&traceStart);
    trace.info(sExternalEventStartDeviceDriver, sPrefix);
    m_states.continueUpdate();
    switch (m_states.state()) {
    case 0:
        if (!isNormalMode()) {
            trace.info(sCurrentlyInDownloadMode, sPrefix);
            m_isRebootExpected = 0;
            if (currentDevices()->getUnexpectedUnlockOccuredDuringDownload(m_ids->mmiId()))
                notifyStart();
            if (!currentDevices()->hasCriticalUnlockDuringFlashTimeout())
                m_timers->startWaitForDevices();
            else
                trace.info(sStartDonTCallStartTimerWaitForDevicesNow, sPrefix);
            if (m_container->downloadState().isFinished())
                m_states.setFinalState(4);
            else
                m_states.setFinalState(2);
        } else {
            trace.info(sCurrentlyInNormalMode, sPrefix);
            m_states.setNormalMode(1);
        }
        break;
    case 7:
        m_timers->startWaitAfterStartApplication();
        break;
    }
    if (!m_container->isMonitorDisabled())
        m_monitor.start();
}

int CACtrlSoftwareDownload::isFakeBoloVersion(const CSwdlDevice &device, int module)
{
    const CSwdlModule &entry = device.modules()[module];
    return m_container->metaInfo()->isSet(sFakeBoloVersion) && m_container->isNoExclusiveBoloUpdate(device.name()) &&
           entry.m_bootloader == entry.m_targetBootloader;
}
