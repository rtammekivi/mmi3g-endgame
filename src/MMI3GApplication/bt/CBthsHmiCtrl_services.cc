/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZdaPv=0x0807e79c _Znaj=0x0807e760 _ZN15SApiCallForwardC1Ev=0x088261f8 _ZN16SCallForwardListC1Ei=0x0882b5c0 _ZN16SCallForwardListD1Ev=0x087328e8 _ZN12SCallForwardC1Ev=0x0907bd8c _ZN16SCallBarringListC1Ei=0x0882b550 _ZN16SCallBarringListD1Ev=0x08732aa0 _ZN12SCallBarringC1Ev=0x0907c05c */
#include "CBthsHmiCtrlClass.h"

extern const char msgUnexpectedCode[] __asm__("s_0965c228");
extern const char msgUnexpectedEvent[] __asm__("s_0965c25c");
extern const char msgSentEventCallWaiting[] __asm__("s_0965c73c");
extern const char msgSystemBusy[] __asm__("s_0965a880");
extern const char emptyText[] __asm__("d_09659cb8");
extern const char textNot[] __asm__("s_0965c6e4");

extern const CHBTraceInfo traceResponseFacilityLock __asm__("d_09cfcb00");
extern const char msgResponseFacilityLock[] __asm__("s_0965c670");
extern const char msgElementCount[] __asm__("s_0965c69c");
extern const char msgEnumOutOfRange[] __asm__("s_0965c6b0");
extern const char msgFacilityState[] __asm__("s_0965c6c4");
extern const char msgFacilityResponse[] __asm__("s_0965c6ec");

void CBthsHmiCtrl::responseFacilityLock(const SFacilityLockList &locks, const int &res)
{
    CHBTrace trace(&traceResponseFacilityLock);
    trace.info(msgResponseFacilityLock, m_access.bthsId());
    SApiFacilityLock *list = 0;
    unsigned count = locks.count();
    trace.info(msgElementCount, count);
    if (count) {
        list = new SApiFacilityLock[count];
        for (unsigned i = 0; i < count; i++) {
            list[i].m_service = locks[i].m_service;
            switch (locks[i].m_active) {
            case 0:
                list[i].m_active = 0;
                break;
            case 1:
                list[i].m_active = 1;
                break;
            default:
                trace.error(msgEnumOutOfRange);
                list[i].m_active = 1;
                break;
            }
            list[i].m_facility = m_converter.facility(locks[i].m_facility);
            trace.info(msgFacilityState, list[i].m_service, list[i].m_active, list[i].m_facility);
        }
    }
    setServiceRequest(0);
    if (m_request.m_state == 20) {
        int result = convertResult(res);
        if (result == 17) {
            if (m_access.api())
                m_access.api()->respCallForward(0, 0, 17, m_request.m_userData);
            trace.info(msgUnexpectedCode);
        } else {
            m_request.m_timer->stop();
            trace.info(msgFacilityResponse, list == 0 ? emptyText : textNot,
                       m_request.m_userData == 0 ? emptyText : textNot, result, count);
            if (m_access.api())
                m_access.api()->respFacilityLock(list, count, result, m_request.m_userData);
            m_request.m_userData = 0;
            m_request.m_state = -1;
        }
    } else if (m_request.m_state == 17) {
        if (m_access.api())
            m_access.api()->eventFacilityLock(list, count);
        trace.info(msgSentEventCallWaiting);
    } else {
        trace.info(msgUnexpectedEvent);
    }
    delete[] list;
}

extern const CHBTraceInfo traceResponseCallForward __asm__("d_09cfcb18");
extern const char msgResponseCallForward[] __asm__("s_0965c76c");

void CBthsHmiCtrl::responseCallForward(const SCallForwardList &forwards, const int &res)
{
    CHBTrace trace(&traceResponseCallForward);
    trace.info(msgResponseCallForward, m_access.bthsId());
    SApiCallForward *list = 0;
    unsigned count = forwards.count();
    if (count) {
        list = new SApiCallForward[count];
        for (unsigned i = 0; i < count; i++) {
            if (forwards[i].m_active == 0)
                list[i].m_active = 0;
            else
                list[i].m_active = 1;
            list[i].m_condition = forwards[i].m_condition;
            list[i].m_service = forwards[i].m_service;
            const SCallForward &forward = forwards[i];
            list[i].m_number = forward.m_number;
            list[i].m_numberType = forwards[i].m_numberType;
            list[i].m_time = forwards[i].m_time;
        }
    }
    setServiceRequest(0);
    if (m_request.m_state == 19) {
        int result = convertResult(res);
        if (result == 17) {
            if (m_access.api())
                m_access.api()->respCallForward(0, 0, 17, m_request.m_userData);
            trace.info(msgUnexpectedCode);
        } else {
            m_request.m_timer->stop();
            if (m_access.api())
                m_access.api()->respCallForward(list, count, result, m_request.m_userData);
            m_request.m_userData = 0;
            m_request.m_state = -1;
        }
    } else if (m_request.m_state == 17) {
        if (m_access.api())
            m_access.api()->eventCallForward(list, count);
        trace.info(msgSentEventCallWaiting);
    } else {
        trace.info(msgUnexpectedEvent);
    }
    delete[] list;
}

extern const CHBTraceInfo traceOnCallForward __asm__("d_09cfcb24");
extern const char msgOnCallForward[] __asm__("s_0965d26c");

int CBthsHmiCtrl::onCallForward(int condition, int mode, const char *number, int numberType, int service,
                                int time, int userData)
{
    CHBTrace trace(&traceOnCallForward);
    int count = 1;
    trace.info(msgOnCallForward, m_access.bthsId());
    SCallForwardList list(1);
    SCallForward entry;
    if (m_request.m_userData) {
        trace.info(msgSystemBusy);
        return 0;
    }
    for (int i = 0; i < count; i++) {
        entry.m_active = m_converter.forwardMode(mode);
        entry.m_condition = m_converter.forwardCondition(condition);
        entry.m_number = number;
        switch (service) {
        case 1:
        case 2:
        case 4:
        case 255:
            entry.m_service = service;
            break;
        default:
            entry.m_service = 1;
            break;
        }
        entry.m_numberType = numberType;
        entry.m_time = time;
        list.append(entry);
    }
    m_request.m_userData = userData;
    m_request.m_state = 19;
    m_request.m_timer->start(45000, 1);
    setServiceRequest(1);
    m_stub.callForward(list);
    return 1;
}

extern const CHBTraceInfo traceOnCallBarring __asm__("d_09cfcb0c");
extern const char msgOnCallBarring[] __asm__("s_0965d290");

int CBthsHmiCtrl::onCallBarring(int facility, int mode, const char *password, int service, int userData)
{
    CHBTrace trace(&traceOnCallBarring);
    int count = 1;
    trace.info(msgOnCallBarring, m_access.bthsId());
    SCallBarringList list(1);
    SCallBarring entry;
    if (m_request.m_userData) {
        trace.info(msgSystemBusy);
        return 0;
    }
    for (int i = 0; i < count; i++) {
        switch (mode) {
        case 1:
            entry.m_mode = 0;
            break;
        case 0:
            entry.m_mode = 1;
            break;
        case 2:
            entry.m_mode = 2;
            break;
        default:
            entry.m_mode = 2;
            break;
        }
        entry.m_facility = m_converter.barringFacility(facility);
        entry.m_password = password;
        switch (service) {
        case 1:
        case 2:
        case 4:
        case 255:
            entry.m_service = service;
            break;
        default:
            entry.m_service = 1;
            break;
        }
        list.append(entry);
    }
    m_request.m_userData = userData;
    m_request.m_state = 20;
    m_request.m_timer->start(45000, 1);
    setServiceRequest(1);
    m_stub.callBarring(list);
    return 1;
}
