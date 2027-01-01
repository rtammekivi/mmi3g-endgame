/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffDevCtrl.h"
#include "keyless.h"

extern const CHBTraceInfo traceTimerEvent __asm__("d_09ce2d64");
extern const CHBTraceInfo traceFinalShutdown __asm__("d_09ce2d4c");
extern const CHBTraceInfo traceDisplayOn __asm__("d_09ce2cc8");
extern const CHBTraceInfo traceBiosCtrlMode __asm__("d_09ce2c74");
extern const CHBTraceInfo traceTerminateIOC __asm__("d_09ce2bf0");
extern const CHBTraceInfo traceDimLevel __asm__("d_09ce2ba8");
extern const CHBTraceInfo traceSystemWatchdog __asm__("d_09ce2bcc");
extern const char sTimerEvent[] __asm__("s_0959cda4");
extern const char sFinalShutdownReq[] __asm__("s_0959ce04");
extern const char sFinalShutdownInvalid[] __asm__("s_0959ce50");
extern const char sDisplayOn[] __asm__("s_0959d5a0");
extern const char sBiosCtrlMode[] __asm__("s_0959d5c8");
extern const char sResetReq[] __asm__("s_0959d5f8");
extern const char sTerminateIOC[] __asm__("s_0959d998");
extern const char sSendShutDown[] __asm__("s_0959d40c");
extern const char sWatchdogClampS[] __asm__("s_0959d9c8");
extern const char sWatchdogOff[] __asm__("s_0959da0c");
extern const char sWatchdogOn[] __asm__("s_0959da4c");
extern const CHBTraceInfo traceBEMShutDown __asm__("d_09ce2c08");
extern const CHBTraceInfo traceTemprShutDown __asm__("d_09ce2bfc");
extern const char sBEMShutDown[] __asm__("s_0959d434");
extern const char sSendToIOPU[] __asm__("s_0959d3dc");
extern const char sReasonQCritical[] __asm__("s_0959d458");
extern const char sReasonBEMTransport[] __asm__("s_0959d494");
extern const char sReasonBEMVoltage[] __asm__("s_0959d4d4");
extern const char sTemprShutDown[] __asm__("s_0959d514");
extern const char sReasonOvertemp[] __asm__("s_0959d53c");
void ipcShutdownNotify(unsigned char reason, int a, int b) __asm__("FUN_090278a4");
void hbLog(int module, int level, const char *fmt, ...) __asm__("FUN_08082e60");
extern const CHBTraceInfo traceMostShutDownState __asm__("d_09ce2cf8");
extern const CHBTraceInfo traceSWDLMode __asm__("d_09ce2c44");
extern const CHBTraceInfo traceCustomerDLMode __asm__("d_09ce2c38");
extern const CHBTraceInfo traceMMIState __asm__("d_09ce2c8c");
extern const char sSWDLMode[] __asm__("s_0959d62c");
extern const char sSWDLModeReq[] __asm__("s_0959d654");
extern const char sSWDLModeOffReq[] __asm__("s_0959d6a0");
extern const char sCustomerDLMode[] __asm__("s_0959d6f0");
extern const char sCustomerDLModeReq[] __asm__("s_0959d724");
extern const char sCustomerDLModeOffReq[] __asm__("s_0959d784");
extern const char sMMIState[] __asm__("s_0959d86c");
void ipcLogOldMMIState(unsigned char reason, int a, int b) __asm__("FUN_09027724");
void ipcLogMMIState(int reason, int a, int b) __asm__("FUN_090277a4");
extern const CHBTraceInfo traceBoardVoltage __asm__("d_09ce2d04");
extern const CHBTraceInfo traceMostLight __asm__("d_09ce2d1c");
extern const char sCritVoltageStdby[] __asm__("s_0959c3e8");
extern const char sCritVoltageOff[] __asm__("s_0959c434");
extern const char sCritVoltageNormal[] __asm__("s_0959c47c");
extern const char sInvalidBoardVoltage[] __asm__("s_0959c4c8");
extern const char sLightOffReq[] __asm__("s_0959caa8");
extern const char sLightOnReq[] __asm__("s_0959caec");
extern const char sLightCriticalUnlock[] __asm__("s_0959cb30");
extern const char sInvalidMostLight[] __asm__("s_0959cb70");
extern const CHBTraceInfo traceShutDownRequest __asm__("d_09ce2d10");
extern const CHBTraceInfo traceReset __asm__("d_09ce2cbc");
extern const char sOffIOCReq[] __asm__("s_0959c1c0");
extern const char sResetReqState[] __asm__("s_0959c204");
extern const char sFastResetReq[] __asm__("s_0959c244");
extern const char sLowVoltageResetReq[] __asm__("s_0959c28c");
extern const char sLowVoltageShutdownReq[] __asm__("s_0959c2d8");
extern const char sFastShutdownReq[] __asm__("s_0959c328");
extern const char sCritTempr[] __asm__("s_0959c370");
extern const char sInvalidShutDownRequest[] __asm__("s_0959c3b4");
extern const char sReset[] __asm__("s_0959d270");
extern const char sResetUpdate[] __asm__("s_0959d290");
extern const char sResetBolo[] __asm__("s_0959d2e0");
extern const char sResetFromSH4[] __asm__("s_0959d32c");
extern const CHBTraceInfo traceLogFileEvent __asm__("d_09ce2cec");
extern const CHBTraceInfo traceSendIPCData __asm__("d_09ce2cd4");
extern const char sMostStableLock[] __asm__("s_0959c500");
extern const char sMostNoStableLock[] __asm__("s_0959c548");
extern const char sReasonMostLockFailed[] __asm__("s_0959c594");
extern const char sReasonErrorShutdown[] __asm__("s_0959c5d8");
extern const char sIPCData[] __asm__("s_0959c618");
extern const char sIPCWrite[] __asm__("s_0959c700");
extern const char sIPCDevice[] __asm__("s_0959c738");
extern const char sIPCOpened[] __asm__("s_0959c75c");
extern const char sIPCFirstWrite[] __asm__("s_0959c794");
void ipcLogFileEvent(int event, int a, int b) __asm__("FUN_0902874c");
extern const CHBTraceInfo traceTerminalStatus __asm__("d_09ce2d28");
extern const char sTermSOn[] __asm__("s_0959c7d0");
extern const char sTermSOff[] __asm__("s_0959c814");
extern const char sTerm15On[] __asm__("s_0959c85c");
extern const char sTerm15Off[] __asm__("s_0959c8a4");
extern const char sInvalidTerminal[] __asm__("s_0959c8ec");
void ipcTerminalState(unsigned char flags, int a, int b) __asm__("FUN_09027824");
extern const CHBTraceInfo traceKey __asm__("d_09ce2d40");
extern const char sOnReq[] __asm__("s_0959c920");
extern const char sOffStbyReq[] __asm__("s_0959c960");
extern const char sSWDLModeIOCReq[] __asm__("s_0959c9a4");
extern const char sDisplayKeyReq[] __asm__("s_0959c9ec");
extern const char sDiagModeReq[] __asm__("s_0959ca34");
extern const char sInvalidKey[] __asm__("s_0959ca78");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09ce2d58");
extern const char sReceivedIPCData[] __asm__("s_0959ce88");
extern const char sUnknownVersion[] __asm__("s_0959cf40");
extern const char sHardwareChange[] __asm__("s_0959cf8c");
extern const char sFinalShutdownChange[] __asm__("s_0959cff0");
extern const char sSpecialModeChange[] __asm__("s_0959d038");
extern const char sMostLightChange[] __asm__("s_0959d07c");
extern const char sKeyboardChange[] __asm__("s_0959d0c4");
extern const char sTerminalChange[] __asm__("s_0959d108");
extern const char sShutDownChange[] __asm__("s_0959d150");
extern const char sVoltageChange[] __asm__("s_0959d198");
extern const char sMostShutDownChange[] __asm__("s_0959d1e4");
extern const char sLogFileChange[] __asm__("s_0959d22c");
extern int onOffSpecialResult __asm__("d_09a383c8");
extern unsigned char onOffHardwareHigh __asm__("d_09a383c5");
extern unsigned char onOffHardwareLow __asm__("d_09a383c4");
void ipcLogChange(unsigned char code, int a, int b) __asm__("FUN_090276e4");
extern const char sIPCThread[] __asm__("s_0959da90");
void onOffBaseCtor(char *p) __asm__("FUN_08075388");
void onOffSinkCtor(char *p) __asm__("FUN_0876a488");
void onOffF8Ctor(char *p) __asm__("FUN_0808581c");
void onOff108Ctor(char *p) __asm__("FUN_085ffd0c");
void hbTimerCtor(CHBTimer *t, char *owner) __asm__("FUN_08094968");
void hbFileCtor(CHBFile *f) __asm__("FUN_0807ff34");
void onOff108Init(char *p) __asm__("FUN_085fd744");
unsigned short onOffCreateThread(const char *name) __asm__("FUN_085ffd7c");
void onOffSinkInit(char *p, int v) __asm__("FUN_0876ad38");
void onOffSinkSetState(char *p, const int &v) __asm__("FUN_0876adf0");
void onOffCtor(COnOffDevCtrl *self) __asm__("FUN_085ffd9c");
void operator delete(void *);
void onOffDeletingDtor(COnOffDevCtrl *self) __asm__("FUN_085ffb28");

inline void COnOffDevCtrl::setHardware(unsigned char lo, unsigned char hi)
{
    m_hardwareLow = lo;
    onOffHardwareHigh = hi;
}

void COnOffDevCtrl::sendShutDownRequest(unsigned char v)
{
    if (m_shutDownRequest != v) {
        if (m_ipcState.dirty)
            sendIPCData();
        m_shutDownRequest = v;
        m_ipcState.dirty = 1;
    }
}

void COnOffDevCtrl::sendSpecialMode(int v)
{
    if (m_specialMode != v) {
        if (m_ipcState.dirty)
            sendIPCData();
        m_specialMode = v;
        m_ipcState.dirty = 1;
    }
}

void COnOffDevCtrl::sendFinalShutdownFlag(int v)
{
    if (m_finalShutdownFlag != v) {
        if (m_ipcState.dirty)
            sendIPCData();
        m_finalShutdownFlag = v;
        m_ipcState.dirty = 1;
    }
}

void onOffCtor(COnOffDevCtrl *self) __asm__("FUN_085ffd9c");
int hbCancelThread(unsigned short id) __asm__("FUN_080836a4");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

void COnOffDevCtrl::processTimerEvent(STimerEvent *e)
{
    CHBTrace trace(&traceTimerEvent);
    if (trace.isEnabled(8))
        trace.info(sTimerEvent);
    if (*e->timer == m_timer) {
        m_timer.stop();
        sendIPCData();
    }
    m_timer.start(500, 1);
}

void COnOffDevCtrl::processFinalShutdown(const SOnOffIPCData *d)
{
    CHBTrace trace(&traceFinalShutdown);
    if (d->finalShutdownFlag == 1) {
        flushIrcFiles();
        trace.info(sFinalShutdownReq);
        setSystemState(10);
    } else {
        trace.info(sFinalShutdownInvalid);
    }
    m_lastFinalShutdownFlag = d->finalShutdownFlag;
}

void COnOffDevCtrl::requestDisplayOn(const int &on)
{
    CHBTrace trace(&traceDisplayOn);
    trace.info(sDisplayOn, on);
    if (on)
        sendDisplayStatus(2);
    else
        sendDisplayStatus(1);
    displayOn(on);
}

void COnOffDevCtrl::requestSetBiosCtrlModeResult(const int &result)
{
    CHBTrace trace(&traceBiosCtrlMode);
    trace.info(sBiosCtrlMode, result);
    if (result) {
        sendResponse(2);
        trace.info(sResetReq);
        setSystemState(9);
    } else {
        sendResponse(1);
    }
}

void COnOffDevCtrl::requestTerminateIOCCommunication()
{
    CHBTrace trace(&traceTerminateIOC);
    trace.info(sTerminateIOC);
    trace.info(sSendShutDown, 22);
    sendShutDownRequest(22);
    sendIPCData();
    if (!hbCancelThread(m_ipcThread))
        hbAssertFailed(1335, sOnOffFile);
    m_ipcThread = 0x7fff;
    m_timer.stop();
}

void COnOffDevCtrl::requestSetDimLevel(const unsigned char &v)
{
    CHBTrace trace(&traceDimLevel);
    if (v <= 100)
        setDimLevel(v);
    else
        setDimLevel(100);
}

void COnOffDevCtrl::requestSetSystemWatchdog(const int &mode)
{
    CHBTrace trace(&traceSystemWatchdog);
    switch (mode) {
    case 0:
        trace.info(sWatchdogClampS);
        sendResponse(3);
        break;
    case 1:
        trace.info(sWatchdogOff);
        sendResponse(4);
        break;
    case 2:
        if (trace.isEnabled(64))
            trace.debug(sWatchdogOn, m_watchdogMinutes);
        sendResponse(m_watchdogMinutes + 5);
        break;
    }
}

void COnOffDevCtrl::requestBEMShutDown()
{
    CHBTrace trace(&traceBEMShutDown);
    trace.info(sBEMShutDown);
    ipcShutdownNotify(16, 0, 0);
    hbLog(0, 5, sSendToIOPU);
    m_shutdownRequested = 1;
    if (m_specialMode == 11) {
        trace.info(sReasonQCritical);
        setShutdownReason(8);
    } else if (m_specialMode == 9) {
        trace.info(sReasonBEMTransport);
        setShutdownReason(6);
    } else {
        trace.info(sReasonBEMVoltage);
        setShutdownReason(5);
    }
    trace.info(sSendShutDown, 16);
    sendShutDownRequest(16);
}

void COnOffDevCtrl::requestTemprShutDown()
{
    CHBTrace trace(&traceTemprShutDown);
    trace.info(sTemprShutDown);
    setShutdownPending(1);
    ipcShutdownNotify(18, 0, 0);
    m_shutdownRequested = 1;
    trace.info(sReasonOvertemp);
    setShutdownReason(7);
    hbLog(0, 5, sSendToIOPU);
    trace.info(sSendShutDown, 18);
    sendShutDownRequest(18);
}

void COnOffDevCtrl::processMostShutDownState(const SOnOffIPCData *d)
{
    CHBTrace trace(&traceMostShutDownState);
    switch (d->mostShutDownState) {
    case 0:
        setMostShutDownState(0);
        break;
    case 1:
        setMostShutDownState(1);
        break;
    case 2:
        setMostShutDownState(2);
        break;
    case 3:
        setMostShutDownState(3);
        break;
    case 4:
        setMostShutDownState(4);
        break;
    }
    m_lastMostShutDownState = d->mostShutDownState;
}

void COnOffDevCtrl::requestSetSWDLMode(const int &on)
{
    CHBTrace trace(&traceSWDLMode);
    trace.info(sSWDLMode, on);
    if (on) {
        trace.info(sSWDLModeReq);
        setSystemState(13);
        setShutdownPending(2);
        sendSpecialMode(7);
    } else {
        trace.info(sSWDLModeOffReq);
        setSystemState(14);
        setShutdownPending(0);
        sendSpecialMode(8);
    }
}

void COnOffDevCtrl::requestSetCustomerDownloadMode(const int &on)
{
    CHBTrace trace(&traceCustomerDLMode);
    trace.info(sCustomerDLMode, on);
    if (on) {
        trace.info(sCustomerDLModeReq);
        setSystemState(37);
        setShutdownPending(3);
    } else {
        trace.info(sCustomerDLModeOffReq);
        setSystemState(38);
        setShutdownPending(0);
    }
}

void COnOffDevCtrl::requestSetMMIState(const int &reason)
{
    CHBTrace trace(&traceMMIState);
    trace.info(sMMIState, reason);
    int r = 0;
    switch (reason) {
    case 0:
        r = 0;
        break;
    case 1:
        r = 1;
        break;
    case 2:
        r = 2;
        break;
    case 3:
        r = 3;
        break;
    case 4:
        r = 4;
        break;
    case 5:
        r = 5;
        break;
    case 6:
        r = 6;
        break;
    case 7:
        r = 7;
        break;
    case 8:
        r = 8;
        break;
    case 9:
        r = 9;
        break;
    case 10:
        r = 10;
        break;
    }
    ipcLogOldMMIState(m_mainCPUStatus, 0, 0);
    ipcLogMMIState(r, 0, 0);
    sendMainCPUStatus(r);
    shutdownReasonChanged(reason);
}

void COnOffDevCtrl::processBoardVoltage(const SOnOffIPCData *d)
{
    CHBTrace trace(&traceBoardVoltage);
    switch (d->voltageStatus) {
    case 1:
        setSystemState(25);
        trace.info(sCritVoltageStdby);
        break;
    case 2:
        setSystemState(26);
        trace.info(sCritVoltageOff);
        break;
    case 0:
        setSystemState(27);
        trace.info(sCritVoltageNormal);
        break;
    default:
        trace.error(sInvalidBoardVoltage);
        break;
    }
    m_lastVoltageStatus = d->voltageStatus;
}

void COnOffDevCtrl::processMostLight(const SOnOffIPCData *d)
{
    CHBTrace trace(&traceMostLight);
    switch (d->mostLightStatus) {
    case 0:
        trace.info(sLightOffReq);
        setSystemState(19);
        sendRequestMostOnOff(m_mostOnOffMode);
        break;
    case 1:
        trace.info(sLightOnReq);
        setSystemState(20);
        if (!m_shutdownRequested)
            sendShutDownRequest(0);
        break;
    case 2:
        trace.info(sLightCriticalUnlock);
        break;
    default:
        trace.info(sInvalidMostLight);
        break;
    }
    m_lastMostLightStatus = d->mostLightStatus;
}

void COnOffDevCtrl::processShutDownRequest(const SOnOffIPCData *d)
{
    CHBTrace trace(&traceShutDownRequest);
    switch (d->shutDownRequest) {
    case 14:
        trace.info(sOffIOCReq);
        setSystemState(23);
        break;
    case 13:
        trace.info(sResetReqState);
        setSystemState(9);
        break;
    case 11:
        trace.info(sFastResetReq);
        setSystemState(3);
        break;
    case 19:
        trace.info(sLowVoltageResetReq);
        setSystemState(41);
        break;
    case 20:
        trace.info(sLowVoltageShutdownReq);
        setSystemState(42);
        break;
    case 21:
        trace.info(sFastShutdownReq);
        setSystemState(43);
        break;
    case 15:
        trace.info(sCritTempr);
        setSystemState(39);
        break;
    default:
        trace.error(sInvalidShutDownRequest);
        break;
    }
    m_lastShutDownRequest = d->shutDownRequest;
}

void COnOffDevCtrl::requestReset(const int &reason)
{
    CHBTrace trace(&traceReset);
    trace.info(sReset);
    switch (reason) {
    case 1:
        m_resetReason = 3;
        trace.info(sResetUpdate);
        setSystemState(9);
        break;
    case 2:
        m_resetReason = 4;
        trace.info(sResetBolo);
        setSystemState(9);
        break;
    case 5:
        m_resetReason = 17;
        trace.info(sResetFromSH4);
        setSystemState(9);
        break;
    case 3:
        m_resetReason = 12;
        break;
    case 4:
        m_resetReason = 17;
        break;
    case 6:
        m_resetReason = 17;
        break;
    default:
        m_resetReason = 0;
        break;
    }
}

void COnOffDevCtrl::processLogFileEvent(const SOnOffIPCData *d)
{
    CHBTrace trace(&traceLogFileEvent);
    switch (d->logFileEvent) {
    case 1:
        ipcLogFileEvent(0, 0, 0);
        break;
    case 2:
        ipcLogFileEvent(1, 0, 0);
        break;
    case 3:
        ipcLogFileEvent(2, 0, 0);
        break;
    case 4:
        ipcLogFileEvent(3, 0, 0);
        setSystemState(35);
        trace.info(sMostStableLock);
        break;
    case 6:
        ipcLogFileEvent(5, 0, 0);
        setSystemState(36);
        trace.info(sMostNoStableLock);
        trace.info(sReasonMostLockFailed);
        setShutdownReason(4);
        break;
    case 9:
        ipcLogFileEvent(4, 0, 0);
        trace.info(sReasonErrorShutdown);
        setShutdownReason(3);
        break;
    }
    m_lastLogFileEvent = d->logFileEvent;
}

void COnOffDevCtrl::sendIPCData()
{
    CHBTrace trace(&traceSendIPCData);
    if (m_ipcState.dirty)
        trace.info(sIPCData, m_id, m_interfaceVersion, m_mainCPUStatus, m_displayStatus, m_shutDownRequest, m_suspendRequest, m_response, m_requestMostOnOff, m_specialMode, m_finalShutdownFlag);
    m_ipcState.dirty = 0;
    if (m_ipc.isOpen()) {
        int n = m_ipc.write(&m_interfaceVersion, 10, 2000);
        if (n <= 0)
            trace.error(sIPCWrite, n);
    } else if (!m_ipc.open(sIPCDevice, 2)) {
        hbAssertFailed(803, sOnOffFile);
    } else {
        trace.info(sIPCOpened);
        int n = m_ipc.write(&m_interfaceVersion, 10, 2000);
        if (n <= 0)
            trace.error(sIPCFirstWrite, n);
    }
}

void COnOffDevCtrl::processTerminalStatus(const SOnOffIPCData *d)
{
    CHBTrace trace(&traceTerminalStatus);
    switch (d->terminalStatus) {
    case 2:
        trace.info(sTermSOn);
        setSystemState(4);
        m_ipcState.terminalFlags |= 1;
        sendShutDownRequest(0);
        break;
    case 1:
        if (m_lastTerminalStatus) {
            m_ipcState.terminalFlags &= ~1;
            trace.info(sTermSOff);
            setSystemState(5);
        } else if (startWithoutKey()) {
            setSystemState(EventWokeWithoutKey);
        }
        break;
    case 4:
        m_ipcState.terminalFlags |= 3;
        sendShutDownRequest(0);
        if (m_lastTerminalStatus <= 1) {
            m_lastTerminalStatus = 2;
            trace.info(sTermSOn);
            setSystemState(4);
            return;
        }
        trace.info(sTerm15On);
        setSystemState(6);
        break;
    case 3:
        m_ipcState.terminalFlags &= ~2;
        trace.info(sTerm15Off);
        setSystemState(7);
        break;
    default:
        trace.error(sInvalidTerminal);
        break;
    }
    ipcTerminalState(m_ipcState.terminalFlags, 0, 0);
    m_lastTerminalStatus = d->terminalStatus;
}

void COnOffDevCtrl::processKey(const SOnOffIPCData *d)
{
    CHBTrace trace(&traceKey);
    switch (d->keyboardInput) {
    case 7:
        trace.info(sOnReq);
        sendShutDownRequest(0);
        setSystemState(1);
        break;
    case 1: {
        unsigned on = (systemState() == 2) | (systemState() == 8);
        if (on || systemState() == 5) {
            setSystemState(1);
            trace.info(sOnReq);
            setDisplayMode(2);
            sendShutDownRequest(0);
        } else {
            setSystemState(2);
            trace.info(sOffStbyReq);
            setShutdownReason(on);
        }
        break;
    }
    case 8:
        trace.info(sSWDLModeIOCReq);
        setSystemState(45);
        break;
    case 9:
        setDisplayMode(2);
        trace.info(sDisplayKeyReq);
        setSystemState(44);
        sendShutDownRequest(0);
        break;
    case 2:
        if (systemState() == 3 || systemState() == 4 || systemState() == 9)
            break;
        setDisplayMode(2);
        trace.info(sOnReq);
        setSystemState(1);
        sendShutDownRequest(0);
        break;
    case 3:
        setDisplayMode(2);
        trace.info(sOnReq);
        setSystemState(1);
        sendShutDownRequest(0);
        break;
    case 6:
        trace.info(sDiagModeReq);
        sendShutDownRequest(0);
        setSystemState(15);
        break;
    case 0:
        break;
    default:
        trace.error(sInvalidKey);
        break;
    }
    m_lastKeyboardInput = d->keyboardInput;
}

void COnOffDevCtrl::processEvent(const SOnOffIPCEvent * const ev)
{
    CHBTrace trace(&traceProcessEvent);
    const SOnOffIPCData *d = &ev->data;
    setSpecialResult(onOffSpecialResult);
    onOffLogFrame(&d->interfaceVersion);
    if (trace.isEnabled(8))
        trace.info(sReceivedIPCData, d->interfaceVersion, d->keyboardInput, d->terminalStatus, d->mostLightStatus,
                   d->shutDownRequest, d->specialMode, d->voltageStatus, d->finalShutdownFlag);
    if (!m_idLocked)
        m_id = d->id;
    if (!versionChecked() && d->interfaceVersion != 34 && d->id <= 4)
        trace.error(sUnknownVersion);
    if (m_hardwareHigh != d->hardwareHigh || m_hardwareLow != d->hardwareLow) {
        trace.info(sHardwareChange, d->id, m_hardwareHigh, m_hardwareLow, d->hardwareHigh, d->hardwareLow);
        setHardwareHigh(d->hardwareHigh);
        setHardwareLow(d->hardwareLow);
        m_hardwareHigh = d->hardwareHigh;
        setHardware(d->hardwareLow, d->hardwareHigh);
        onOffHardwareLow = d->hardwareLow;
    }
    if (m_lastFinalShutdownFlag != d->finalShutdownFlag) {
        trace.info(sFinalShutdownChange, d->id, m_lastFinalShutdownFlag, d->finalShutdownFlag);
        ipcLogChange(d->finalShutdownFlag + 200, 0, 0);
        processFinalShutdown(d);
    }
    if (m_lastSpecialMode != d->specialMode) {
        trace.info(sSpecialModeChange, d->id, m_lastSpecialMode, d->specialMode);
        ipcLogChange(d->specialMode + 140, 0, 0);
        onOffSpecialResult = processSpecialMode(d);
        setSpecialResult(onOffSpecialResult);
    }
    if (m_lastMostLightStatus != d->mostLightStatus) {
        trace.info(sMostLightChange, d->id, m_lastMostLightStatus, d->mostLightStatus);
        ipcLogChange(d->mostLightStatus + 60, 0, 0);
        processMostLight(d);
    }
    if (!m_shutdownRequested) {
        if (m_lastKeyboardInput != d->keyboardInput) {
            trace.info(sKeyboardChange, d->id, m_lastKeyboardInput, d->keyboardInput);
            if (d->keyboardInput)
                ipcLogChange(d->keyboardInput + 20, 0, 0);
            processKey(d);
        }
        if (!m_shutdownRequested && m_lastTerminalStatus != d->terminalStatus) {
            trace.info(sTerminalChange, d->id, m_lastTerminalStatus, d->terminalStatus);
            ipcLogChange(d->terminalStatus + 40, 0, 0);
            processTerminalStatus(d);
        }
    }
    if (m_lastShutDownRequest != d->shutDownRequest) {
        trace.info(sShutDownChange, d->id, m_lastShutDownRequest, d->shutDownRequest);
        ipcLogChange(d->shutDownRequest + 80, 0, 0);
        processShutDownRequest(d);
    }
    if (m_lastVoltageStatus != d->voltageStatus) {
        trace.info(sVoltageChange, d->id, m_lastVoltageStatus, d->voltageStatus);
        ipcLogChange(d->voltageStatus + 160, 0, 0);
        processBoardVoltage(d);
    }
    if (m_lastMostShutDownState != d->mostShutDownState) {
        trace.info(sMostShutDownChange, d->id, m_lastMostShutDownState, d->mostShutDownState);
        processMostShutDownState(d);
    }
    if (m_lastDisplayStatus != d->displayStatus) {
        setDisplayStatus(d->displayStatus);
        m_lastDisplayStatus = d->displayStatus;
    }
    if (m_lastSuspendStatus != d->suspendStatus) {
        setSuspendStatus(d->suspendStatus);
        m_lastSuspendStatus = d->suspendStatus;
    }
    if (m_lastLogFileEvent != d->logFileEvent) {
        trace.info(sLogFileChange, d->id, m_lastLogFileEvent, d->logFileEvent);
        processLogFileEvent(d);
    }
}

void onOffCtor(COnOffDevCtrl *self)
{
    char *p = (char *)self;
    onOffBaseCtor(p);
    char *sink = p + 20;
    onOffSinkCtor(sink);
    char *f8 = p + 0xf8;
    onOffF8Ctor(f8);
    char *b108 = p + 0x108;
    onOff108Ctor(b108);
    *(char **)p = vtOnOff;
    *(char **)sink = vtOnOffSink;
    *(char **)f8 = vtOnOffF8;
    *(char **)b108 = vtOnOff108;
    self->m_ipcThread = 0x7fff;
    hbTimerCtor(&self->m_timer, f8);
    self->m_resetReason = 0;
    self->m_shutdownRequested = 0;
    self->m_idLocked = 0;
    self->m_mostOnOffMode = 1;
    self->m_ipcState.terminalFlags = 0;
    self->m_ipcState.dirty = 0;
    hbFileCtor(&self->m_ipc);
    onOff108Init(b108);
    self->m_ipcThread = onOffCreateThread(sIPCThread);
    onOffSinkInit(sink, 0);
    onOffSinkSetState(sink, 0);
    self->m_timer.start(500, 1);
    self->m_interfaceVersion = 34;
    self->m_mainCPUStatus = 0;
    self->m_displayStatus = 0;
    self->m_shutDownRequest = 0;
    self->m_suspendRequest = 0;
    self->m_response = 0;
    self->m_requestMostOnOff = 1;
    self->m_specialMode = 0;
    self->m_finalShutdownFlag = 0;
    self->m_14e = 0;
    self->m_lastKeyboardInput = 0;
    self->m_lastTerminalStatus = 0;
    self->m_lastMostLightStatus = 0;
    self->m_lastShutDownRequest = 0;
    self->m_lastSpecialMode = 0;
    self->m_lastMostShutDownState = 0;
    self->m_lastDisplayStatus = 0;
    self->m_lastSuspendStatus = 0;
    self->m_lastSpecialData[0] = 0;
    self->m_lastSpecialData[1] = 0;
    self->m_lastSpecialData[2] = 0;
    self->m_lastSpecialData[3] = 0;
    self->m_lastVoltageStatus = 0;
    self->m_15e = 0;
    self->m_lastFinalShutdownFlag = 0;
    self->m_lastLogFileEvent = 0;
    self->m_hardwareHigh = 0xff;
    self->m_hardwareLow = 0xff;
}

void onOffDeletingDtor(COnOffDevCtrl *self)
{
    char *p = (char *)self;
    char *sink = p + 20;
    char *f8 = p + 0xf8;
    char *b108 = p + 0x108;
    *(char **)p = vtOnOff;
    *(char **)sink = vtOnOffSink;
    *(char **)f8 = vtOnOffF8;
    *(char **)b108 = vtOnOff108;
    if (!hbCancelThread(self->m_ipcThread))
        hbAssertFailed(157, sOnOffFile);
    self->m_ipcThread = 0x7fff;
    self->m_timer.stop();
    hbFileDtor(&self->m_ipc);
    hbTimerDtor(&self->m_timer);
    onOff108Dtor(b108);
    onOffF8Dtor(f8);
    onOffSinkDtor(sink);
    onOffBaseDtor(p);
    operator delete(self);
}
