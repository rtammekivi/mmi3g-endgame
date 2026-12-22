/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHddMgrRequesterC1ERKii=0x08533930 _ZN10CHddMgrJobC1ERK16CHddMgrRequesteriPK9CHBStringii=0x08533ad4 _ZN19CHddMgrDebugIntBaseC2Ev=0x08537488 _ZN15CHddMgrDebugIntC1Ev=0x08532ce4 _ZTV15CHddMgrDebugInt=0x09551934 _ZN17CHddMgrInt_AccessC1Ev=0x0853399c */
#include "CHddMgrDebugInt.h"

extern const CHBTraceInfo traceHandleResult __asm__("d_09cdfa2c");
extern const CHBTraceInfo traceDebugMode __asm__("d_09cdfa20");
extern const CHBTraceInfo traceSwitchToState __asm__("d_09cdf9f0");
extern const CHBTraceInfo traceSetDrvStatus __asm__("d_09cdf9fc");
extern const CHBTraceInfo traceSetTemperature __asm__("d_09cdfa08");
extern const CHBTraceInfo traceSetHeight __asm__("d_09cdfa14");
extern const char s_wrongResponseId[] __asm__("s_09551980");
extern const char s_cantDecodeResult[] __asm__("s_0955199c");
extern const char s_debug[] __asm__("s_095519b4");
extern const char s_normal[] __asm__("s_095519bc");
extern const char s_switchMode[] __asm__("s_095519c4");
extern const char s_switchToState[] __asm__("s_095519f0");
extern const char s_stateInNormalMode[] __asm__("s_09551a24");
extern const char s_drvStatusInNormalMode[] __asm__("s_09551a70");
extern const char s_drvStatusNotSimulated[] __asm__("s_09551abc");
extern const char s_temperatureInNormalMode[] __asm__("s_09551b10");
extern const char s_heightInNormalMode[] __asm__("s_09551b60");

CHddMgrDebugInt::CHddMgrDebugInt()
    : m_connected(0), m_heightSet(0), m_height(-1), m_access(0)
{
    m_access = new CHddMgrInt_Access;
}

void CHddMgrDebugInt::handleResult(const CHddMgrResultInfo &info)
{
    CHBTrace trace(&traceHandleResult);
    int command = info.m_command;
    int error = info.m_error;
    const CHddMgrRequester &requester = info.m_requester;
    if (requester.m_client == HDDMGR_CLIENT_DEBUG) {
        setJob(requester.m_job);
    } else if (requester.m_client != HDDMGR_CLIENT_INTERNAL) {
        trace.error(s_wrongResponseId);
        return;
    }
    int result = error ? HDDMGR_FAILED : HDDMGR_OK;
    switch (command) {
    case HDDMGR_DEBUG_MODE:
        if (error == 0) {
            if (info.m_data)
                setDebugMode(1);
            else
                setDebugMode(0);
        }
        responseDebugMode(result, error);
        break;
    case HDDMGR_SWITCH_TO_STATE:
        if (error)
            result = HDDMGR_FAILED;
        else
            result = HDDMGR_OK;
        responseSwitchToState(result, error);
        break;
    default:
        trace.error(s_cantDecodeResult);
        break;
    }
}

void CHddMgrDebugInt::requestDebugMode(const int &on)
{
    CHBTrace trace(&traceDebugMode);
    if (m_connected == 0) {
        responseDebugMode(HDDMGR_FAILED, HDDMGR_NOT_READY);
        return;
    }
    trace.info(s_switchMode, on == 1 ? s_debug : s_normal);
    int id = getJob();
    CHddMgrRequester requester(HDDMGR_CLIENT_DEBUG, id);
    CHddMgrJob *job = new CHddMgrJob(requester, HDDMGR_DEBUG_MODE, 0, on, 0);
    m_access->addJob(job);
}

void CHddMgrDebugInt::requestSwitchToState(const int &state, const unsigned &delay)
{
    CHBTrace trace(&traceSwitchToState);
    trace.info(s_switchToState, state, delay);
    if (m_connected == 0) {
        responseSwitchToState(HDDMGR_FAILED, HDDMGR_NOT_READY);
        return;
    }
    if (m_mode.isDebug() == 0) {
        trace.warning(s_stateInNormalMode);
        responseSwitchToState(HDDMGR_FAILED, HDDMGR_NOT_READY);
        return;
    }
    int next;
    switch (state) {
    case 4:
    case 5:
    case 6:
        next = 3;
        break;
    default:
        next = state;
        break;
    }
    int id = getJob();
    CHddMgrRequester requester(HDDMGR_CLIENT_DEBUG, id);
    CHddMgrJob *job = new CHddMgrJob(requester, HDDMGR_SWITCH_TO_STATE, 0, next, delay);
    m_access->addJob(job);
}

void CHddMgrDebugInt::requestDbgSetDrvStatus()
{
    CHBTrace trace(&traceSetDrvStatus);
    if (m_connected == 0) {
        responseSetDriveStatus(HDDMGR_FAILED, HDDMGR_NOT_READY);
        return;
    }
    if (m_mode.isDebug() == 0) {
        trace.warning(s_drvStatusInNormalMode);
        responseSetDriveStatus(HDDMGR_FAILED, HDDMGR_NOT_READY);
        return;
    }
    trace.warning(s_drvStatusNotSimulated);
    responseSetDriveStatus(HDDMGR_FAILED, HDDMGR_NOT_READY);
}

void CHddMgrDebugInt::requestDbgSetTemperature(const int &temperature)
{
    CHBTrace trace(&traceSetTemperature);
    if (m_connected == 0) {
        responseSetTemperature(HDDMGR_FAILED, HDDMGR_NOT_READY);
        return;
    }
    if (m_mode.isDebug() == 0) {
        trace.warning(s_temperatureInNormalMode);
        responseSetTemperature(HDDMGR_FAILED, HDDMGR_NOT_READY);
        return;
    }
    responseSetTemperature(HDDMGR_OK, HDDMGR_NO_ERROR);
    CHddMgrRequester requester(HDDMGR_CLIENT_NONE, 0);
    m_access->addJob(new CHddMgrJob(requester, HDDMGR_SET_TEMPERATURE, 0, temperature, 0));
}

void CHddMgrDebugInt::requestDbgSetHeight(const int &height)
{
    CHBTrace trace(&traceSetHeight);
    if (m_connected == 0) {
        responseSetHeight(HDDMGR_FAILED, HDDMGR_NOT_READY);
        return;
    }
    if (m_mode.isDebug() == 0) {
        trace.warning(s_heightInNormalMode);
        responseSetHeight(HDDMGR_FAILED, HDDMGR_NOT_READY);
        return;
    }
    CHddMgrRequester requester(HDDMGR_CLIENT_NONE, 0);
    m_access->addJob(new CHddMgrJob(requester, HDDMGR_SET_HEIGHT, 0, height, 0));
    m_heightSet = 1;
    m_height = height;
    responseSetHeight(HDDMGR_OK, HDDMGR_NO_ERROR);
}
