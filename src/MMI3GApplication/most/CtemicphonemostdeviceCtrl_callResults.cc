/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 */
#include "CtemicphonemostdeviceCtrl.h"

int timerOwns(int id, CHBTimer *timer) __asm__("FUN_080949b0");

int CtemicphonemostdeviceCtrl::RespHangup(int result, CHBDeviceInfoData *info)
{
    const CMostMessage *msg = 0;
    CPhoneHangupProperty &prop = m_fblock->hangup;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    if (opType) {
        prop.setOpType(opType);
        payload = getErrorInfo(result);
        prop.setPayload(payload);
    } else {
        prop.setPending(0);
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    return 0;
}

int CtemicphonemostdeviceCtrl::RespAccept(int result, CHBDeviceInfoData *info)
{
    const CMostMessage *msg = 0;
    CMostProperty &prop = m_fblock->accept;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    if (opType) {
        prop.setOpType(opType);
        payload = getErrorInfo(result);
        prop.setPayload(payload);
    } else {
        prop.setPending(0);
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    return 0;
}

int CtemicphonemostdeviceCtrl::RespHold(int result, CHBDeviceInfoData *info)
{
    const CMostMessage *msg = 0;
    CMostProperty &prop = m_fblock->hold;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    if (opType) {
        prop.setOpType(opType);
        payload = getErrorInfo(result);
        prop.setPayload(payload);
    } else {
        prop.setPending(0);
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    return 0;
}

int CtemicphonemostdeviceCtrl::RespResume(int result, CHBDeviceInfoData *info)
{
    const CMostMessage *msg = 0;
    CMostProperty &prop = m_fblock->resume;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    if (opType) {
        prop.setOpType(opType);
        payload = getErrorInfo(result);
        prop.setPayload(payload);
    } else {
        prop.setPending(0);
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    return 0;
}

int CtemicphonemostdeviceCtrl::RespSendDTMF(int result, CHBDeviceInfoData *info)
{
    const CMostMessage *msg = 0;
    CPhoneSendDTMFProperty &prop = m_fblock->sendDTMF;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    if (opType) {
        prop.setOpType(opType);
        payload = getErrorInfo(result);
        prop.setPayload(payload);
    } else {
        prop.setPending(0);
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    return 0;
}

int CtemicphonemostdeviceCtrl::RespMPYReject(int result, CHBDeviceInfoData *info)
{
    const CMostMessage *msg = 0;
    CMostProperty &prop = m_fblock->mpyReject;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    if (opType) {
        prop.setOpType(opType);
        payload = getErrorInfo(result);
        prop.setPayload(payload);
    } else {
        prop.setPending(0);
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    return 0;
}

int CtemicphonemostdeviceCtrl::RespMPYCallTransfer(int result, CHBDeviceInfoData *info)
{
    const CMostMessage *msg = 0;
    CMostProperty &prop = m_fblock->mpyCallTransfer;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    if (opType) {
        prop.setOpType(opType);
        payload = getErrorInfo(5);
        prop.setPayload(payload);
    } else {
        prop.setPending(0);
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    return 0;
}

int CtemicphonemostdeviceCtrl::RespMPYSelect(int result, CHBDeviceInfoData *info)
{
    const CMostMessage *msg = 0;
    CPhoneMPYSelectProperty &prop = m_fblock->mpySelect;
    CMostPayload payload;
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    if (opType) {
        prop.setOpType(opType);
        payload = getErrorInfo(5);
        prop.setPayload(payload);
    } else {
        prop.setPending(0);
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    return 0;
}

int CtemicphonemostdeviceCtrl::RespMPYConference(int result, CHBDeviceInfoData *info)
{
    const CMostMessage *msg = 0;
    CMostProperty &prop = m_fblock->mpyConference;
    CMostPayload payload;
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    if (opType) {
        prop.setOpType(opType);
        payload = getErrorInfo(5);
        prop.setPayload(payload);
    } else {
        prop.setPending(0);
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    return 0;
}

int CtemicphonemostdeviceCtrl::RespMemoryDial(int callId, int result, CHBDeviceInfoData *info)
{
    CPhoneMemoryDialProperty &prop = m_fblock->memoryDial;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    const CMostMessage *msg = 0;
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    if (opType) {
        prop.setOpType(opType);
        payload = getErrorInfo(result);
        prop.setPayload(payload);
    } else {
        prop.setPending(0);
        prop.setCallId(callId - 1);
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    return 0;
}

int CtemicphonemostdeviceCtrl::updateCallDuration(const CPhoneCall *calls, unsigned count)
{
    CPhoneCallDurationProperty &prop = m_fblock->callDuration;
    bool idle = true;
    CHBTrace trace(&phoneTrace);
    bool active = false;
    if (calls) {
        for (unsigned i = 0; i < count; i++) {
            if (calls[i].m_state == 4 || calls[i].m_state == 5) {
                if (!prop.duration(i)) {
                    prop.setDuration(i, 1);
                    active = true;
                }
                idle = false;
            } else {
                prop.setDuration(i, 0);
            }
        }
    }
    if (!m_callTimer->isRunning() && active)
        m_callTimer->start(1000, -1);
    if (m_callTimer->isRunning() && idle) {
        m_callTimer->stop();
        prop.send();
    }
    return 0;
}

void CtemicphonemostdeviceCtrl::processTimer(const CHBTimerEvent &event)
{
    unsigned i = 0;
    CPhoneCallDurationProperty &prop = m_fblock->callDuration;
    CHBTrace trace(&phoneTrace);
    if (timerOwns(event.m_id, m_callTimer)) {
        prop.send();
        for (; i < prop.m_count; i++) {
            int seconds = prop.duration(i);
            if (seconds)
                prop.setDuration(i, seconds + 1);
        }
    }
}

unsigned char CtemicphonemostdeviceCtrl::mapCallState(unsigned state)
{
    unsigned char value = 0;
    switch (state) {
    case 0:
        value = 0;
        break;
    case 1:
        value = 1;
        break;
    case 2:
        value = 3;
        break;
    case 3:
        value = 3;
        break;
    case 4:
        value = 2;
        break;
    case 5:
        value = 5;
        break;
    case 6:
        value = 1;
        break;
    }
    return value;
}

unsigned char CtemicphonemostdeviceCtrl::mapCallMode(int mode)
{
    unsigned char value = 0;
    switch (mode) {
    case 0:
        value = 0;
        break;
    case 1:
        value = 0;
        break;
    case 2:
        value = 1;
        break;
    default:
        value = 0;
        break;
    }
    return value;
}
