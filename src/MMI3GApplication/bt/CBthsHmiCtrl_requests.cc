/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CBthsHmiCtrlClass.h"

extern const char msgBusy[] __asm__("s_0965a654");
extern const char msgSystemBusy[] __asm__("s_0965a880");
extern const char msgSwitchBusy[] __asm__("s_0965a164");
extern const char msgPbkBusy[] __asm__("s_0965a730");
extern const char msgSwitchRequest[] __asm__("s_0965a18c");
extern const char msgNetworkSearch[] __asm__("s_0965ae24");

extern const CHBTraceInfo traceOnSwitchOn __asm__("d_09cfcc38");
extern const char msgOnSwitchOn[] __asm__("s_0965a144");

int CBthsHmiCtrl::onSwitchOn(int userData)
{
    CHBTrace trace(&traceOnSwitchOn);
    trace.info(msgOnSwitchOn, m_access.bthsId());
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respSwitchOn(5, userData);
        trace.info(msgSwitchBusy);
        return 0;
    }
    m_request.m_userData = userData;
    trace.info(msgSwitchRequest);
    m_request.m_state = 10;
    m_request.m_timer->start(10000, 1);
    m_stub.telPower(true);
    return 1;
}

extern const CHBTraceInfo traceOnCallWaiting __asm__("d_09cfcb48");
extern const char msgOnCallWaiting[] __asm__("s_0965a85c");

int CBthsHmiCtrl::onCallWaiting(CallWaitingMode mode, int on, int userData)
{
    CHBTrace trace(&traceOnCallWaiting);
    trace.info(msgOnCallWaiting, m_access.bthsId());
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respCallWaiting(5, userData);
        trace.info(msgSystemBusy);
        return 0;
    }
    m_request.m_userData = userData;
    m_request.m_state = 18;
    m_request.m_timer->start(45000, 1);
    setServiceRequest(1);
    m_stub.callWaiting(mode, on);
    return 1;
}

extern const CHBTraceInfo traceOnCLIR __asm__("d_09cfcaf4");
extern const char msgOnCLIR[] __asm__("s_0965a8d8");

int CBthsHmiCtrl::onCLIR(ClirMode mode, int userData)
{
    CHBTrace trace(&traceOnCLIR);
    trace.info(msgOnCLIR, m_access.bthsId());
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respCLIR(0, 2, 5, userData);
        trace.info(msgSystemBusy);
        return 0;
    }
    m_request.m_userData = userData;
    m_request.m_state = 21;
    m_request.m_timer->start(45000, 1);
    setServiceRequest(1);
    m_stub.clir(mode);
    return 1;
}

extern const CHBTraceInfo traceOnResume __asm__("d_09cfce78");
extern const char msgOnResume[] __asm__("s_0965a9a4");

int CBthsHmiCtrl::onResume(int userData)
{
    CHBTrace trace(&traceOnResume);
    trace.info(msgOnResume, m_access.bthsId());
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respResume(5, userData);
        trace.info(msgBusy);
        return 0;
    }
    m_request.m_userData = userData;
    releaseCalls(0);
    m_request.m_state = 0;
    m_request.m_timer->start(10000, 1);
    m_stub.hold();
    return 0;
}

extern const CHBTraceInfo traceOnHold __asm__("d_09cfce6c");
extern const char msgOnHold[] __asm__("s_0965a9c4");

int CBthsHmiCtrl::onHold(int userData)
{
    CHBTrace trace(&traceOnHold);
    trace.info(msgOnHold, m_access.bthsId());
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respHold(5, userData);
        trace.info(msgBusy);
        return 0;
    }
    m_request.m_userData = userData;
    releaseCalls(0);
    m_request.m_state = 1;
    m_request.m_timer->start(10000, 1);
    m_stub.hold();
    return 1;
}

extern const CHBTraceInfo traceOnMPYReplace __asm__("d_09cfca7c");
extern const char msgOnMPYReplace[] __asm__("s_0965a9e4");

int CBthsHmiCtrl::onMPYReplace(int userData)
{
    CHBTrace trace(&traceOnMPYReplace);
    trace.info(msgOnMPYReplace, m_access.bthsId());
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respMPYReplace(5, userData);
        trace.info(msgBusy);
        return 0;
    }
    m_request.m_userData = userData;
    releaseCalls(0);
    m_request.m_state = 6;
    m_request.m_timer->start(10000, 1);
    m_stub.acceptCall(true);
    return 1;
}

extern const CHBTraceInfo traceOnMPYSwap __asm__("d_09cfce60");
extern const char msgOnMPYSwap[] __asm__("s_0965a9e4");

int CBthsHmiCtrl::onMPYSwap(int userData)
{
    CHBTrace trace(&traceOnMPYSwap);
    trace.info(msgOnMPYSwap, m_access.bthsId());
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respMPYSwap(5, userData);
        trace.info(msgBusy);
        return 0;
    }
    m_request.m_userData = userData;
    releaseCalls(0);
    m_request.m_state = 5;
    m_request.m_timer->start(10000, 1);
    m_stub.hold();
    return 1;
}

extern const CHBTraceInfo traceOnMPYConference __asm__("d_09cfce54");
extern const char msgOnMPYConference[] __asm__("s_0965aa04");

int CBthsHmiCtrl::onMPYConference(int userData)
{
    CHBTrace trace(&traceOnMPYConference);
    trace.info(msgOnMPYConference, m_access.bthsId());
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respMPYConference(5, userData);
        trace.info(msgBusy);
        return 0;
    }
    m_request.m_userData = userData;
    releaseCalls(0);
    m_request.m_state = 7;
    m_request.m_timer->start(10000, 1);
    m_stub.joinCalls();
    return 1;
}

extern const CHBTraceInfo traceOnAcceptCall __asm__("d_09cfcecc");
extern const char msgOnAcceptCall[] __asm__("s_0965aa2c");

int CBthsHmiCtrl::onAcceptCall(int userData)
{
    CHBTrace trace(&traceOnAcceptCall);
    trace.info(msgOnAcceptCall, m_access.bthsId());
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respAcceptCall(5, userData);
        trace.info(msgBusy);
        return 0;
    }
    m_request.m_userData = userData;
    releaseCalls(0);
    int replace = 0;
    m_request.m_state = 3;
    m_request.m_timer->start(10000, 1);
    m_stub.acceptCall(replace);
    return 1;
}

extern const CHBTraceInfo traceOnReadOperatorList __asm__("d_09cfcbd8");
extern const char msgOnReadOperatorList[] __asm__("s_0965adfc");

int CBthsHmiCtrl::onReadOperatorList(int max, int userData)
{
    CHBTrace trace(&traceOnReadOperatorList);
    trace.info(msgOnReadOperatorList, m_access.bthsId());
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respReadOperatorList(0, 0, 5, userData);
        trace.info(msgBusy);
        return 0;
    }
    m_request.m_userData = userData;
    m_request.m_state = 13;
    m_request.m_maxOperators = max;
    m_request.m_timer->start(300000, 1);
    m_stub.requestNetworkSearch();
    trace.info(msgNetworkSearch);
    return 1;
}
