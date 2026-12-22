/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 */
#include "CtemicphonemostdeviceCtrl.h"

extern const char splitCallInfo[] __asm__("s_09725eec");
extern const char splitCallState[] __asm__("s_09725f2c");
extern const char splitLineState[] __asm__("s_09725f6c");
extern const char splitConference[] __asm__("s_09725fac");
extern const char splitNoType[] __asm__("s_09725ff0");
extern const char callListNoInfo[] __asm__("s_09726034");
extern const char callListInfo[] __asm__("s_0972608c");

int CtemicphonemostdeviceCtrl::RespGetCallList(int result, CHBDeviceInfoData *info, const CPhoneCall *calls, unsigned count)
{
    int handled = 0;
    int released = 0;
    const CMostMessage *msg = 0;
    unsigned char active = 0;
    CHBTrace trace(&phoneTrace);
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    if (msg) {
        switch (msg->m_functionId) {
        case 0x25a:
            trace.info(splitCallInfo);
            handled = RespCallInfo(result, msg, calls, count);
            break;
        case 0x253:
            trace.info(splitCallState);
            handled = RespCallState(result, msg, calls, count);
            break;
        case 0x426:
            trace.info(splitLineState);
            handled = RespLineState(result, msg, calls, count, &released);
            break;
        case 0x558:
            trace.info(splitConference);
            handled = RespConferenceCall(result, msg, calls, count);
            break;
        default:
            trace.info(splitNoType);
            break;
        }
    } else {
        trace.info(callListNoInfo);
        if (RespLineState(result, msg, calls, count, &released)) {
            handled = 1;
        } else {
            unsigned char i = 0;
            if (calls) {
                for (; i < count; i++) {
                    if (calls[i].m_state)
                        active++;
                }
            }
            if (active >= m_callCount) {
                trace.info(callListInfo, result, msg, calls, count);
                if (!RespCallInfo(result, msg, calls, count)) {
                    if (RespCallState(result, msg, calls, count))
                        handled = 1;
                } else {
                    handled = 1;
                }
            } else {
                if (!RespCallState(result, msg, calls, count)) {
                    trace.info(callListInfo, result, msg, calls, count);
                    if (RespCallInfo(result, msg, calls, count))
                        handled = 1;
                } else {
                    handled = 1;
                }
            }
            if (!handled && RespConferenceCall(result, msg, calls, count))
                handled = 1;
            m_callCount = active;
        }
    }
    if (!handled && updateCallDuration(calls, count))
        handled = 1;
    if (released)
        lineReleased();
    return handled;
}
