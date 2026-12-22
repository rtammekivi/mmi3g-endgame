/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13SDurationListC1ERKS_=0x08732fec _ZN13SDurationListD1Ev=0x087322b8 _Znaj=0x0807e760 */
#include "CBthsHmiCtrlClass.h"

extern const CHBTraceInfo traceConvertCalls __asm__("d_09cfcbcc");
extern const unsigned char multiPartyId __asm__("d_096f886c");
extern const char msgConvertCalls[] __asm__("s_0965c9f8");
extern const char msgNoCalls[] __asm__("s_0965ca24");
extern const char msgCallActive[] __asm__("s_0965ca54");
extern const char msgCallAlerting[] __asm__("s_0965ca90");
extern const char msgCallDialling[] __asm__("s_0965cad0");
extern const char msgCallHold[] __asm__("s_0965cb10");
extern const char msgCallRinging[] __asm__("s_0965cb4c");
extern const char msgCallDisconnecting[] __asm__("s_0965cb8c");
extern const char msgDisconnectReason[] __asm__("s_0965cbd0");
extern const char msgDisconnectNotValid[] __asm__("s_0965cc04");
extern const char msgCallNoInfo[] __asm__("s_0965cc44");
extern const char msgCallError[] __asm__("s_0965cc8c");
extern const char msgCallIdle[] __asm__("s_0965ccac");

int CBthsHmiCtrl::convertCalls(const SCallList &calls, SApiCall *&apiCalls, unsigned &count)
{
    CHBTrace trace(&traceConvertCalls);
    trace.info(msgConvertCalls, m_access.bthsId());
    int size = calls.count();
    int idle = 0;
    int index = 0;
    int conferenceDuration = 0;
    int result = 1;
    int durationState = m_stub.data().durationListState();
    SDurationList durations(m_stub.data().durations());
    if (durationState == 2) {
        for (int i = 0; i < durations.count(); i++) {
            if (durations[i].m_id == multiPartyId)
                conferenceDuration = durations[i].m_seconds;
        }
    }
    int i;
    for (i = 0; i < size; i++) {
        if (calls[i].m_state == 0)
            idle++;
    }
    if (calls.count() <= 0) {
        apiCalls = 0;
        trace.info(msgNoCalls, m_access.bthsId());
        return result;
    }
    count = size - idle;
    apiCalls = new SApiCall[count];
    for (i = 0; i < calls.count(); i++) {
        if (calls[i].m_state != 0) {
            SApiCall &apiCall = apiCalls[index];
            const SCall &call = calls[i];
            index++;
            apiCall.m_20 = 0;
            apiCall.m_id = call.m_id;
            switch (call.m_state) {
            case 4:
                {
                    const SCall &current = calls[i];
                    trace.info(msgCallActive, m_access.bthsId(), i, current.m_state);
                }
                apiCall.m_state = 0;
                break;
            case 2:
                {
                    const SCall &current = calls[i];
                    trace.info(msgCallAlerting, m_access.bthsId(), i, current.m_state);
                }
                apiCall.m_state = 3;
                break;
            case 1:
                {
                    const SCall &current = calls[i];
                    trace.info(msgCallDialling, m_access.bthsId(), i, current.m_state);
                }
                apiCall.m_state = 2;
                m_request.m_dialId = call.m_id;
                break;
            case 6:
                {
                    const SCall &current = calls[i];
                    trace.info(msgCallHold, m_access.bthsId(), i, current.m_state);
                }
                apiCall.m_state = 1;
                break;
            case 3:
                {
                    const SCall &current = calls[i];
                    trace.info(msgCallRinging, m_access.bthsId(), i, current.m_state);
                }
                apiCall.m_state = 4;
                break;
            case 5:
                {
                    const SCall &current = calls[i];
                    trace.info(msgCallDisconnecting, m_access.bthsId(), i, current.m_state);
                }
                if (m_stub.data().disconnectReasonState() == 2) {
                    durationState = 2;
                    const int &reason = m_stub.data().disconnectReason();
                    apiCall.m_state = m_converter.disconnectReason(reason);
                    trace.info(msgDisconnectReason, m_access.bthsId(), reason, apiCall.m_state);
                } else {
                    trace.info(msgDisconnectNotValid, m_access.bthsId());
                    apiCall.m_state = 22;
                }
                break;
            default:
                {
                    const SCall &current = calls[i];
                    trace.info(msgCallNoInfo, m_access.bthsId(), i, current.m_state);
                }
                result = 0;
                apiCall.m_state = 22;
                break;
            }
            switch (call.m_kind) {
            case 0:
                apiCall.m_multiParty = 1;
                break;
            case 3:
                apiCall.m_multiParty = 2;
                break;
            case 1:
            case 2:
                apiCall.m_multiParty = 0;
                break;
            default:
                trace.info(msgCallError, m_access.bthsId());
                apiCall.m_multiParty = 0;
                result = 0;
                break;
            }
            apiCall.m_name = call.m_name.c_str();
            apiCall.m_number = call.m_number.c_str();
            apiCall.m_duration = 0;
            if (call.m_multiParty == 1) {
                apiCall.m_kindValid = 1;
                apiCall.m_duration = conferenceDuration;
            } else {
                apiCall.m_kindValid = 0;
                if (durationState == 2) {
                    for (int j = 0; j < durations.count(); j++) {
                        if (durations[j].m_id == apiCall.m_id)
                            apiCall.m_duration = durations[j].m_seconds;
                    }
                }
            }
            apiCall.m_type = call.m_type;
        } else {
            {
                const SCall &current = calls[i];
                trace.info(msgCallIdle, m_access.bthsId(), i, current.m_state);
            }
        }
    }
    return result;
}
