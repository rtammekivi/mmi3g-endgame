/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 */
#include "CtemicphonemostdeviceCtrl.h"

extern const char emptyText[] __asm__("d_097256b4");
int startSending(CMostProperty &prop, int interval, int count) __asm__("FUN_08c73800");

extern const char callStateSend[] __asm__("s_09726180");
extern const char callStateAll[] __asm__("s_097261ec");
extern const char callInfoSend[] __asm__("s_09726234");
extern const char callInfoAll[] __asm__("s_0972629c");

int CtemicphonemostdeviceCtrl::RespCallInfo(int result, const CMostMessage *msg, const CPhoneCall *calls, unsigned count)
{
    CPhoneCallInfoProperty &prop = m_fblock->callInfo;
    unsigned i = 0;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    if (msg) {
        int x = msg->m_position + 1;
        unsigned total = prop.m_count;
        trace.info(callInfoSend, x, msg->m_c + 1, count, total);
    } else
        trace.info(callInfoAll);
    int opType = getErrorCode(result);
    if (opType) {
        prop.setOpType(opType);
        payload = getErrorInfo(result);
        prop.setPayload(payload);
    } else if (((calls == 0) | (count == 0)) != 0) {
        prop.setOpType(32);
        payload = getErrorInfo(5);
        prop.setPayload(payload);
    } else if (msg == 0) {
        i = 0;
        prop.setPending(0);
        for (; i < count; i++) {
            if (calls[i].m_number)
                prop.setNumber(i, CHBString(calls[i].m_number));
            else
                prop.setNumber(i, CHBString(emptyText));
            if (calls[i].m_name)
                prop.setName(i, CHBString(calls[i].m_name));
            else
                prop.setName(i, CHBString(emptyText));
        }
    } else if ((msg->m_position == -1 && msg->m_c == -1) || msg->m_opType == 17) {
        i = 0;
        prop.setPending(0);
        for (; i < count; i++) {
            if (calls[i].m_number)
                prop.setNumber(i, CHBString(calls[i].m_number));
            else
                prop.setNumber(i, CHBString(emptyText));
            if (calls[i].m_name)
                prop.setName(i, CHBString(calls[i].m_name));
            else
                prop.setName(i, CHBString(emptyText));
        }
    } else if (msg->m_position >= 0 && msg->m_c == -1 && (int)count > msg->m_position) {
        prop.setPending(0);
        if (calls[msg->m_position].m_number)
            prop.setNumber(msg->m_position, CHBString(calls[msg->m_position].m_number));
        else
            prop.setNumber(msg->m_position, CHBString(emptyText));
        if (calls[msg->m_position].m_name)
            prop.setName(msg->m_position, CHBString(calls[msg->m_position].m_name));
        else
            prop.setName(msg->m_position, CHBString(emptyText));
    } else if (msg->m_position >= 0 && msg->m_c == 0 && (int)count > msg->m_position) {
        prop.setPending(0);
        if (calls[msg->m_position].m_number)
            prop.setNumber(msg->m_position, CHBString(calls[msg->m_position].m_number));
        else
            prop.setNumber(msg->m_position, CHBString(emptyText));
    } else if (msg->m_position >= 0 && msg->m_c == 1 && (int)count > msg->m_position) {
        prop.setPending(0);
        if (calls[msg->m_position].m_name)
            prop.setName(msg->m_position, CHBString(calls[msg->m_position].m_name));
        else
            prop.setName(msg->m_position, CHBString(emptyText));
    } else {
        prop.setOpType(32);
        payload = getErrorInfo(5);
        prop.setPayload(payload);
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.resize(count);
    prop.startSending(12, -1, -1);
    return 0;
}

int CtemicphonemostdeviceCtrl::RespCallState(int result, const CMostMessage *msg, const CPhoneCall *calls, unsigned count)
{
    CPhoneCallStateProperty &prop = m_fblock->callState;
    unsigned i = 0;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    if (msg) {
        int x = msg->m_position + 1;
        unsigned total = prop.m_count;
        trace.info(callStateSend, x, msg->m_c + 1, count, total);
    } else
        trace.info(callStateAll);
    int opType = getErrorCode(result);
    if (opType) {
        prop.setOpType(opType);
        payload = getErrorInfo(result);
        prop.setPayload(payload);
    } else if (((calls == 0) | (count == 0)) != 0) {
        prop.setOpType(32);
        payload = getErrorInfo(5);
        prop.setPayload(payload);
    } else if (msg == 0) {
        i = 0;
        prop.setPending(0);
        for (; i < count; i++) {
            prop.setMode(i, mapCallMode(calls[i].m_mode));
            prop.setState(i, mapCallState(calls[i].m_state));
        }
    } else if ((msg->m_position == -1 && msg->m_c == -1) || msg->m_opType == 17) {
        i = 0;
        prop.setPending(0);
        for (; i < count; i++) {
            prop.setMode(i, mapCallMode(calls[i].m_mode));
            prop.setState(i, mapCallState(calls[i].m_state));
        }
    } else if (msg->m_position >= 0 && msg->m_c == -1 && (int)count > msg->m_position) {
        prop.setPending(0);
        {
            int line = msg->m_position;
            const CPhoneCall &call = calls[line];
            prop.setMode(line, mapCallMode(call.m_mode));
        }
        {
            int line = msg->m_position;
            const CPhoneCall &call = calls[line];
            prop.setState(line, mapCallState(call.m_state));
        }
    } else if (msg->m_position >= 0 && msg->m_c == 0 && (int)count > msg->m_position) {
        prop.setPending(0);
        {
            int line = msg->m_position;
            const CPhoneCall &call = calls[line];
            prop.setState(line, mapCallState(call.m_state));
        }
    } else if (msg->m_position >= 0 && msg->m_c == 1 && (int)count > msg->m_position) {
        prop.setPending(0);
        {
            int line = msg->m_position;
            const CPhoneCall &call = calls[line];
            prop.setMode(line, mapCallMode(call.m_mode));
        }
    } else {
        prop.setOpType(32);
        payload = getErrorInfo(5);
        prop.setPending(0);
        prop.setPayload(payload);
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.resize(count);
    prop.startSending(12, -1, -1);
    return 0;
}
