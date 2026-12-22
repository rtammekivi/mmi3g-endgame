/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZdaPv=0x0807e79c _Znaj=0x0807e760 _ZN15SApiCallForwardC1Ev=0x088261f8 */
#include "CBthsHmiCtrlClass.h"

extern const CHBString serviceCLIR __asm__("d_09cfca28");
extern const CHBString serviceCallWaiting __asm__("d_09cfca2c");
extern const CHBString serviceCallForward __asm__("d_09cfca30");
extern const CHBString serviceFacilityLock __asm__("d_09cfca34");

extern const CHBTraceInfo traceResponseDialNumber __asm__("d_09cfccec");
extern const char msgResponseDialNumber[] __asm__("s_0965c7c4");
extern const char msgUssd[] __asm__("s_0965c7ec");
extern const char msgUssdStateRange[] __asm__("s_0965c808");
extern const char msgStructuredService[] __asm__("s_0965c828");
extern const char msgClirStateRange[] __asm__("s_0965c854");
extern const char msgClirNetworkStateRange[] __asm__("s_0965c874");
extern const char msgNoMemory[] __asm__("s_0965c898");
extern const char msgForwardConditionRange[] __asm__("s_0965c8b4");
extern const char msgLockStateRange[] __asm__("s_0965c8d0");
extern const char msgUnknownService[] __asm__("s_0965c8e4");
extern const char msgIntermediate[] __asm__("s_0965be8c");
extern const char msgUnexpectedResult[] __asm__("s_0965c2b4");

void CBthsHmiCtrl::responseDialNumber(const int &res, const SServiceData &data)
{
    CHBTrace trace(&traceResponseDialNumber);
    trace.info(msgResponseDialNumber, m_access.bthsId());
    int result = convertResult(res);
    int serviceState = m_stub.data().dialServiceState();
    const SDialService &service = m_stub.data().dialService();
    if (result == 1) {
        if (serviceState != 2) {
            result = 5;
        } else {
            if (m_request.m_state == 15 && service.m_kind == 1) {
                if (trace.isEnabled(64))
                    trace.debug(msgUssd, data.m_ussdState, data.m_ussdText.c_str());
                int ussdState = 4;
                switch (data.m_ussdState) {
                case 0:
                    ussdState = 0;
                    break;
                case 1:
                    ussdState = 1;
                    break;
                case 4:
                    ussdState = 4;
                    break;
                case 2:
                    ussdState = 4;
                    break;
                case 3:
                    ussdState = 3;
                    break;
                case 5:
                    ussdState = 4;
                    break;
                default:
                    trace.error(msgUssdStateRange);
                    break;
                }
                if (m_access.api())
                    m_access.api()->eventServiceData(ussdState, &data.m_ussdText);
            }
            if (m_request.m_state == 15 && service.m_kind == 2) {
                if (trace.isEnabled(64))
                    trace.debug(msgStructuredService, service.m_service.c_str(), service.m_operation);
                if (service.m_service == serviceCLIR) {
                    int state = 0;
                    int networkState = 0;
                    switch (data.m_clirState) {
                    case 0:
                        state = 0;
                        break;
                    case 1:
                        state = 1;
                        break;
                    case 2:
                        state = 2;
                        break;
                    case 3:
                        state = 3;
                        break;
                    default:
                        trace.error(msgClirStateRange);
                        break;
                    }
                    switch (data.m_clirNetworkState) {
                    case 0:
                        networkState = 0;
                        break;
                    case 1:
                        networkState = 1;
                        break;
                    case 2:
                        networkState = 2;
                        break;
                    case 3:
                        networkState = 3;
                        break;
                    case 4:
                        networkState = 4;
                        break;
                    default:
                        trace.error(msgClirNetworkStateRange);
                        break;
                    }
                    if (m_access.api())
                        m_access.api()->eventCLIR(state, networkState);
                } else if (service.m_service == serviceCallForward) {
                    const SCallForwardList &forwards = data.m_callForward;
                    unsigned count = forwards.count();
                    SApiCallForward *list = 0;
                    if (count) {
                        list = new SApiCallForward[count];
                        if (!list) {
                            trace.error(msgNoMemory);
                            count = 0;
                        }
                    }
                    for (unsigned i = 0; i < count; i++) {
                        list[i].m_service = forwards[i].m_service;
                        const SCallForward &forward = forwards[i];
                        list[i].m_number = forward.m_number;
                        list[i].m_numberType = forwards[i].m_numberType;
                        list[i].m_time = forwards[i].m_time;
                        switch (forwards[i].m_condition) {
                        case 0:
                            list[i].m_condition = 0;
                            break;
                        case 3:
                            list[i].m_condition = 3;
                            break;
                        case 2:
                            list[i].m_condition = 2;
                            break;
                        case 1:
                            list[i].m_condition = 1;
                            break;
                        case 4:
                            list[i].m_condition = 4;
                            break;
                        case 5:
                            list[i].m_condition = 5;
                            break;
                        default:
                            trace.error(msgForwardConditionRange);
                            break;
                        }
                        if (forwards[i].m_active == 0)
                            list[i].m_active = 0;
                        else
                            list[i].m_active = 1;
                    }
                    if (m_access.api())
                        m_access.api()->eventCallForward(list, count);
                    delete[] list;
                } else if (service.m_service == serviceCallWaiting) {
                    const SServiceStateList &states = data.m_callWaiting;
                    unsigned count = states.count();
                    SApiServiceState *list = 0;
                    if (count) {
                        list = new SApiServiceState[count];
                        if (!list) {
                            trace.error(msgNoMemory);
                            count = 0;
                        }
                    }
                    for (unsigned i = 0; i < count; i++) {
                        list[i].m_service = states[i].m_service;
                        list[i].m_active = states[i].m_active != 0;
                    }
                    if (m_access.api())
                        m_access.api()->eventCallWaiting(list, count);
                    delete[] list;
                } else if (service.m_service == serviceFacilityLock) {
                    const SFacilityLockList &locks = data.m_facilityLock;
                    unsigned count = locks.count();
                    SApiFacilityLock *list = 0;
                    if (count) {
                        list = new SApiFacilityLock[count];
                        if (!list) {
                            trace.error(msgNoMemory);
                            count = 0;
                        }
                    }
                    for (unsigned i = 0; i < count; i++) {
                        list[i].m_service = locks[i].m_service;
                        list[i].m_facility = m_converter.facility(locks[i].m_facility);
                        switch (locks[i].m_active) {
                        case 0:
                            list[i].m_active = 0;
                            break;
                        case 1:
                            list[i].m_active = 1;
                            break;
                        default:
                            trace.error(msgLockStateRange);
                            break;
                        }
                    }
                    if (m_access.api())
                        m_access.api()->eventFacilityLock(list, count);
                    delete[] list;
                } else {
                    trace.error(msgUnknownService);
                    result = 5;
                }
            }
        }
    }
    if (m_request.m_state == 15) {
        if (result == 17) {
            trace.info(msgIntermediate);
            return;
        }
        m_request.m_timer->stop();
        if (m_access.api())
            m_access.api()->respDialNumber(m_request.m_dialId, result, m_request.m_userData);
        m_request.m_userData = 0;
        m_request.m_state = -1;
    } else {
        trace.info(msgUnexpectedResult);
    }
}
