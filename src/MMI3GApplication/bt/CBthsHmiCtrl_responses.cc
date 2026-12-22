/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CBthsHmiCtrlClass.h"

extern const char msgIntermediate[] __asm__("s_0965be8c");
extern const char msgUnexpectedResponse[] __asm__("s_0965bf60");
extern const char msgUnexpectedCallResponse[] __asm__("s_0965c038");
extern const char msgUnexpectedResult[] __asm__("s_0965c2b4");
extern const char msgUnexpectedCode[] __asm__("s_0965c228");
extern const char msgUnexpectedEvent[] __asm__("s_0965c25c");

extern const CHBTraceInfo traceResponsePhoneEnable __asm__("d_09cfcca4");
extern const char msgResponsePhoneEnable[] __asm__("s_0965bf2c");

void CBthsHmiCtrl::responsePhoneEnable(const int &res)
{
    CHBTrace trace(&traceResponsePhoneEnable);
    trace.info(msgResponsePhoneEnable, m_access.bthsId(), res);
    if (m_request.m_state == 16) {
        int result = convertResult(res);
        if (result == 17) {
            trace.info(msgIntermediate);
            return;
        }
        m_request.m_timer->stop();
        if (m_access.api())
            m_access.api()->respPhoneEnable(result, m_request.m_userData);
        m_request.m_state = -1;
        m_request.m_userData = 0;
    } else if (m_request.m_state == 22) {
        int result = convertResult(res);
        if (result == 17) {
            trace.info(msgIntermediate);
            return;
        }
        m_request.m_timer->stop();
        if (m_access.api())
            m_access.api()->respChangeUnlockCode(result, m_request.m_userData);
        m_request.m_state = -1;
        m_request.m_userData = 0;
    } else {
        trace.info(msgUnexpectedResponse);
    }
}

extern const CHBTraceInfo traceResponseChangeCode __asm__("d_09cfca58");
extern const char msgResponseChangeCode[] __asm__("s_0965bf90");

void CBthsHmiCtrl::responseChangeCode(const int &, const int &res)
{
    CHBTrace trace(&traceResponseChangeCode);
    trace.info(msgResponseChangeCode, m_access.bthsId());
    int result = convertResult(res);
    if (m_access.api())
        m_access.api()->respChangeUnlockCode(result, m_request.m_userData);
    m_request.m_state = -1;
    m_request.m_userData = 0;
}

extern const CHBTraceInfo traceResponseAcceptCall __asm__("d_09cfcce0");
extern const char msgResponseAcceptCall[] __asm__("s_0965bfb8");
extern const char msgRespAcceptCall[] __asm__("s_0965bfe0");
extern const char msgRespMPYReplace[] __asm__("s_0965c008");

void CBthsHmiCtrl::responseAcceptCall(const int &res)
{
    CHBTrace trace(&traceResponseAcceptCall);
    trace.info(msgResponseAcceptCall, m_access.bthsId());
    int result = convertResult(res);
    if (result == 17) {
        trace.info(msgIntermediate);
        return;
    }
    if (m_request.m_state == 3) {
        m_request.m_timer->stop();
        if (m_access.api())
            m_access.api()->respAcceptCall(result, m_request.m_userData);
        m_request.m_userData = 0;
        m_request.m_state = -1;
        trace.info(msgRespAcceptCall);
    } else if (m_request.m_state == 6) {
        m_request.m_timer->stop();
        if (m_access.api())
            m_access.api()->respMPYReplace(result, m_request.m_userData);
        m_request.m_userData = 0;
        m_request.m_state = -1;
        trace.info(msgRespMPYReplace);
    } else {
        trace.info(msgUnexpectedCallResponse);
    }
}

extern const CHBTraceInfo traceResponseJoinCalls __asm__("d_09cfccbc");
extern const char msgResponseJoinCalls[] __asm__("s_0965c068");
extern const char msgRespMPYConference[] __asm__("s_0965c090");

void CBthsHmiCtrl::responseJoinCalls(const int &res)
{
    CHBTrace trace(&traceResponseJoinCalls);
    trace.info(msgResponseJoinCalls, m_access.bthsId());
    int result = convertResult(res);
    if (m_request.m_state == 7) {
        if (result == 17) {
            trace.info(msgIntermediate);
            return;
        }
        m_request.m_timer->stop();
        if (m_access.api())
            m_access.api()->respMPYConference(result, m_request.m_userData);
        m_request.m_userData = 0;
        m_request.m_state = -1;
        trace.info(msgRespMPYConference);
    } else {
        trace.info(msgUnexpectedCallResponse);
    }
}

extern const CHBTraceInfo traceResponseSwapCalls __asm__("d_09cfccc8");
extern const char msgResponseSwapCalls[] __asm__("s_0965c0bc");
extern const char msgRespResume[] __asm__("s_0965c0f0");
extern const char msgRespMPYSwap[] __asm__("s_0965c11c");
extern const char msgRespHold[] __asm__("s_0965c148");

void CBthsHmiCtrl::responseSwapCalls(const int &res)
{
    CHBTrace trace(&traceResponseSwapCalls);
    trace.info(msgResponseSwapCalls, m_access.bthsId(), res);
    int result = convertResult(res);
    if (result == 17) {
        trace.info(msgIntermediate);
        return;
    }
    switch (m_request.m_state) {
    case 0:
        m_request.m_timer->stop();
        if (m_access.api())
            m_access.api()->respResume(result, m_request.m_userData);
        m_request.m_state = -1;
        m_request.m_userData = 0;
        trace.info(msgRespResume);
        break;
    case 5:
        m_request.m_timer->stop();
        if (m_access.api())
            m_access.api()->respMPYSwap(result, m_request.m_userData);
        m_request.m_state = -1;
        m_request.m_userData = 0;
        trace.info(msgRespMPYSwap);
        break;
    case 1:
        m_request.m_timer->stop();
        if (m_access.api())
            m_access.api()->respHold(result, m_request.m_userData);
        m_request.m_state = -1;
        m_request.m_userData = 0;
        trace.info(msgRespHold);
        break;
    default:
        trace.info(msgUnexpectedCallResponse);
        break;
    }
}

extern const CHBTraceInfo traceResponseHangupCall __asm__("d_09cfccd4");
extern const char msgResponseHangupCall[] __asm__("s_0965c170");
extern const char msgRespMPYRelease[] __asm__("s_0965c1a4");
extern const char msgRespHangupCall[] __asm__("s_0965c1d4");

void CBthsHmiCtrl::responseHangupCall(const int &res)
{
    CHBTrace trace(&traceResponseHangupCall);
    trace.info(msgResponseHangupCall, m_access.bthsId(), res);
    int result = convertResult(res);
    if (result == 17) {
        trace.info(msgIntermediate);
        return;
    }
    switch (m_request.m_state) {
    case 4:
        m_request.m_timer->stop();
        if (m_access.api())
            m_access.api()->respMPYRelease(result, m_request.m_userData);
        m_request.m_state = -1;
        m_request.m_userData = 0;
        trace.info(msgRespMPYRelease);
        break;
    case 2:
        m_request.m_timer->stop();
        if (m_access.api())
            m_access.api()->respHangupCall(result, m_request.m_userData);
        m_request.m_state = -1;
        m_request.m_userData = 0;
        trace.info(msgRespHangupCall);
        break;
    default:
        trace.info(msgUnexpectedCallResponse);
        break;
    }
}

extern const CHBTraceInfo traceResponseCLIR __asm__("d_09cfcae8");
extern const char msgResponseCLIR[] __asm__("s_0965c204");

void CBthsHmiCtrl::responseCLIR(const int &service, const int &mode, const int &res)
{
    CHBTrace trace(&traceResponseCLIR);
    trace.info(msgResponseCLIR, m_access.bthsId());
    int result = convertResult(res);
    setServiceRequest(0);
    if (m_request.m_state == 17) {
        if (result == 17) {
            trace.info(msgUnexpectedCode);
            return;
        }
        if (m_access.api())
            m_access.api()->respCLIR(service, mode, result, 0);
    } else if (m_request.m_state == 21) {
        if (result == 17) {
            trace.info(msgUnexpectedCode);
            return;
        }
        m_request.m_timer->stop();
        if (m_access.api())
            m_access.api()->respCLIR(service, mode, result, m_request.m_userData);
        m_request.m_userData = 0;
        m_request.m_state = -1;
    } else {
        trace.info(msgUnexpectedEvent);
    }
}

extern const CHBTraceInfo traceResponseServiceCode __asm__("d_09cfcb54");
extern const char msgResponseServiceCode[] __asm__("s_0965c288");

void CBthsHmiCtrl::responseServiceCode(const int &res)
{
    CHBTrace trace(&traceResponseServiceCode);
    trace.info(msgResponseServiceCode, m_access.bthsId());
    if (m_request.m_state == 17) {
        int result = convertResult(res);
        if (result == 17) {
            trace.info(msgIntermediate);
            return;
        }
        m_request.m_timer->stop();
        if (m_access.api())
            m_access.api()->respServiceCode(result, m_request.m_userData);
        m_request.m_userData = 0;
        m_request.m_state = -1;
    } else {
        trace.info(msgUnexpectedResult);
    }
}

extern const CHBTraceInfo traceResponseNetworkRegistration __asm__("d_09cfcd10");
extern const char msgResponseNetworkRegistration[] __asm__("s_0965c2e0");

void CBthsHmiCtrl::responseNetworkRegistration(const int &res)
{
    CHBTrace trace(&traceResponseNetworkRegistration);
    trace.info(msgResponseNetworkRegistration, m_access.bthsId());
    if (m_request.m_state == 14) {
        int result = convertResult(res);
        if (result == 17) {
            trace.info(msgIntermediate);
            return;
        }
        m_request.m_timer->stop();
        if (m_access.api())
            m_access.api()->respSelectNetworkOperator(result, m_request.m_userData);
        m_request.m_state = -1;
        m_request.m_userData = 0;
    } else {
        trace.info(msgUnexpectedResponse);
    }
}

extern const CHBTraceInfo traceResponseTelPower __asm__("d_09cfcc8c");
extern const char msgResponseTelPower[] __asm__("s_0965c310");
extern const char msgStateSwitchOn[] __asm__("s_0965c338");
extern const char msgStateSwitchOff[] __asm__("s_0965c36c");
extern const char msgUnexpectedPowerResponse[] __asm__("s_0965c3a0");

void CBthsHmiCtrl::responseTelPower(const int &res)
{
    CHBTrace trace(&traceResponseTelPower);
    trace.info(msgResponseTelPower, m_access.bthsId());
    int result = convertResult(res);
    if (result == 17) {
        trace.info(msgIntermediate);
        return;
    }
    if (m_request.m_state == 10) {
        m_request.m_timer->stop();
        trace.info(msgStateSwitchOn);
        if (m_access.api())
            m_access.api()->respSwitchOn(result, m_request.m_userData);
        m_request.m_state = -1;
        m_request.m_userData = 0;
    } else if (m_request.m_state == 11) {
        m_request.m_timer->stop();
        trace.info(msgStateSwitchOff);
        if (m_access.api())
            m_access.api()->respSwitchOff(result, m_request.m_userData);
        m_request.m_state = -1;
        m_request.m_userData = 0;
    } else {
        trace.info(msgUnexpectedPowerResponse, m_request.m_state);
    }
}
