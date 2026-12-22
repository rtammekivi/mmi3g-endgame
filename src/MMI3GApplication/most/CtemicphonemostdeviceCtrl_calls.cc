/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 */
#include "CtemicphonemostdeviceCtrl.h"

extern const char emptyText[] __asm__("d_097256b4");
int startSending(CMostProperty &prop, int interval, int count) __asm__("FUN_08c73800");

void CtemicphonemostdeviceCtrl::onHangup(Ctemicphoneapi *api, const CMostMessage &msg)
{
    int request = msg.m_opType;
    CPhoneHangupProperty &prop = m_fblock->hangup;
    CMostPayload payload;
    int opType = 0;
    CtemicMostHandle handle(msg);
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 8:
        prop.setReceiver(msg.m_sender);
    case 6: {
        int callId = prop.callId();
        if (callId == 255)
            callId = 0;
        else
            callId = (unsigned char)(callId + 1);
        if (!api->onHangup(handle, callId)) {
            opType = 32;
            payload = getErrorInfo(5);
        }
        break;
    }
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}

void CtemicphonemostdeviceCtrl::onDialNumber(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CPhoneDialNumberProperty &prop = m_fblock->dialNumber;
    int request = msg.m_opType;
    CHBString number;
    CMostPayload payload;
    int opType = 0;
    CtemicMostHandle handle(msg);
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 8:
        prop.setReceiver(msg.m_sender);
    case 6:
        number = prop.number();
        if (!api->onDial(handle, number)) {
            opType = 32;
            payload = getErrorInfo(5);
        }
        break;
    case 7:
        if (!api->onRedial(handle)) {
            opType = 32;
            payload = getErrorInfo(5);
        }
        break;
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}

void CtemicphonemostdeviceCtrl::onCallState(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CMostProperty &prop = m_fblock->callState;
    int request = msg.m_opType;
    CMostPayload payload;
    CtemicMostHandle handle(msg);
    int opType = 0;
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 1:
    case 16:
    case 17:
        if (!api->onGetCallList(handle)) {
            opType = 32;
            payload = getErrorInfo(5);
        }
        break;
    case 18:
        prop.setReceiver(msg.m_sender);
        prop.send();
        break;
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}

void CtemicphonemostdeviceCtrl::onCallDuration(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CHBTrace trace(&phoneTrace);
    int request = msg.m_opType;
    CPhoneCallDurationProperty &prop = m_fblock->callDuration;
    CMostPayload payload;
    int opType = 0;
    switch (request) {
    case 1:
    case 16:
    case 17:
        prop.setPending(0);
        prop.setReceiver(msg.m_sender);
        startSending(prop, 12, -1);
        break;
    case 18:
        prop.setPending(0);
        prop.setReceiver(msg.m_sender);
        prop.send();
        break;
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    }
}

void CtemicphonemostdeviceCtrl::onAccept(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CMostProperty &prop = m_fblock->accept;
    int request = msg.m_opType;
    CMostPayload payload;
    CtemicMostHandle handle(msg);
    CHBTrace trace(&phoneTrace);
    int opType = 0;
    switch (request) {
    case 8:
        prop.setReceiver(msg.m_sender);
    case 6:
        if (!api->onAccept(handle)) {
            opType = 32;
            payload = getErrorInfo(5);
        }
        break;
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}

void CtemicphonemostdeviceCtrl::onCallInfo(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CMostProperty &prop = m_fblock->callInfo;
    int request = msg.m_opType;
    CtemicMostHandle handle(msg);
    CMostPayload payload;
    int opType = 0;
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 1:
    case 16:
    case 17:
        if (!api->onGetCallList(handle)) {
            opType = 32;
            payload = getErrorInfo(5);
        }
        break;
    case 18:
        prop.setReceiver(msg.m_sender);
        prop.send();
        break;
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}

void CtemicphonemostdeviceCtrl::onHold(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CMostProperty &prop = m_fblock->hold;
    int request = msg.m_opType;
    CtemicMostHandle handle(msg);
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    int opType = 0;
    switch (request) {
    case 8:
        prop.setReceiver(msg.m_sender);
    case 6:
        if (!api->onHold(handle)) {
            opType = 32;
            payload = getErrorInfo(5);
        }
        break;
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}

void CtemicphonemostdeviceCtrl::onResume(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CMostProperty &prop = m_fblock->resume;
    int request = msg.m_opType;
    CtemicMostHandle handle(msg);
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    int opType = 0;
    switch (request) {
    case 8:
        prop.setReceiver(msg.m_sender);
    case 6:
        if (!api->onResume(handle)) {
            opType = 32;
            payload = getErrorInfo(5);
        }
        break;
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}

void CtemicphonemostdeviceCtrl::onSendDTMF(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CPhoneSendDTMFProperty &prop = m_fblock->sendDTMF;
    int request = msg.m_opType;
    CMostPayload payload;
    CHBString sequence;
    CtemicMostHandle handle(msg);
    int opType = 0;
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 8:
        prop.setReceiver(msg.m_sender);
    case 6:
        sequence = prop.sequence();
        if (!api->onSendDTMF(handle, sequence)) {
            opType = 32;
            payload = getErrorInfo(5);
        }
        break;
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}

void CtemicphonemostdeviceCtrl::onMPYReleaseReplace(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CMostProperty &prop = m_fblock->mpyReleaseReplace;
    int request = msg.m_opType;
    CMostPayload payload;
    CtemicMostHandle handle(msg);
    CHBTrace trace(&phoneTrace);
    int opType = 0;
    switch (request) {
    case 8:
        prop.setReceiver(msg.m_sender);
        if (!api->onMPYReplace(handle)) {
            opType = 32;
            payload = getErrorInfo(5);
        }
        break;
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}

void CtemicphonemostdeviceCtrl::onMPYReject(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CMostProperty &prop = m_fblock->mpyReject;
    int request = msg.m_opType;
    CMostPayload payload;
    CtemicMostHandle handle(msg);
    CHBTrace trace(&phoneTrace);
    int opType = 0;
    switch (request) {
    case 8:
        prop.setReceiver(msg.m_sender);
        if (!api->onMPYReject(handle)) {
            opType = 32;
            payload = getErrorInfo(5);
        }
        break;
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}

void CtemicphonemostdeviceCtrl::onMPYReplace(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CMostProperty &prop = m_fblock->mpyReplace;
    int request = msg.m_opType;
    CMostPayload payload;
    CtemicMostHandle handle(msg);
    CHBTrace trace(&phoneTrace);
    int opType = 0;
    switch (request) {
    case 8:
        prop.setReceiver(msg.m_sender);
        if (!api->onMPYReplace(handle)) {
            opType = 32;
            payload = getErrorInfo(5);
        }
        break;
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}

void CtemicphonemostdeviceCtrl::onMPYSwap(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CMostProperty &prop = m_fblock->mpySwap;
    int request = msg.m_opType;
    CMostPayload payload;
    CtemicMostHandle handle(msg);
    CHBTrace trace(&phoneTrace);
    int opType = 0;
    switch (request) {
    case 8:
        prop.setReceiver(msg.m_sender);
        if (!api->onMPYSwap(handle)) {
            opType = 32;
            payload = getErrorInfo(5);
        }
        break;
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}

void CtemicphonemostdeviceCtrl::onMPYCallHoldAccept(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CMostProperty &prop = m_fblock->mpyCallHoldAccept;
    int request = msg.m_opType;
    CMostPayload payload;
    CtemicMostHandle handle(msg);
    CHBTrace trace(&phoneTrace);
    int opType = 0;
    switch (request) {
    case 8:
        prop.setReceiver(msg.m_sender);
        if (!api->onMPYSwap(handle)) {
            opType = 32;
            payload = getErrorInfo(5);
        }
        break;
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}

void CtemicphonemostdeviceCtrl::onMPYCallTransfer(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CMostProperty &prop = m_fblock->mpyCallTransfer;
    int request = msg.m_opType;
    CMostPayload payload;
    CtemicMostHandle handle(msg);
    CHBTrace trace(&phoneTrace);
    int opType = 0;
    switch (request) {
    case 8:
        prop.setReceiver(msg.m_sender);
        if (!api->onMPYCallTransfer(handle)) {
            opType = 32;
            payload = getErrorInfo(5);
        }
        break;
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}

void CtemicphonemostdeviceCtrl::onConferenceCall(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CMostProperty &prop = m_fblock->conferenceCall;
    int request = msg.m_opType;
    CMostPayload payload;
    CtemicMostHandle handle(msg);
    int opType = 0;
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 1:
    case 16:
    case 17:
        if (!api->onGetCallList(handle)) {
            opType = 32;
            payload = getErrorInfo(5);
        }
        break;
    case 18:
        prop.setReceiver(msg.m_sender);
        prop.send();
        break;
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}

void CtemicphonemostdeviceCtrl::onMPYSelect(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CPhoneMPYSelectProperty &prop = m_fblock->mpySelect;
    int request = msg.m_opType;
    CMostPayload payload;
    CtemicMostHandle handle(msg);
    CHBTrace trace(&phoneTrace);
    int opType = 0;
    switch (request) {
    case 8: {
        prop.setReceiver(msg.m_sender);
        unsigned char callId = prop.callId() + 1;
        if (!api->onMPYSelect(handle, callId)) {
            opType = 32;
            payload = getErrorInfo(5);
        }
        break;
    }
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}

void CtemicphonemostdeviceCtrl::onMPYConference(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CMostProperty &prop = m_fblock->mpyConference;
    int request = msg.m_opType;
    CMostPayload payload;
    CtemicMostHandle handle(msg);
    CHBTrace trace(&phoneTrace);
    int opType = 0;
    switch (request) {
    case 8:
        prop.setReceiver(msg.m_sender);
        if (!api->onMPYConference(handle)) {
            opType = 32;
            payload = getErrorInfo(5);
        }
        break;
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}

void CtemicphonemostdeviceCtrl::onMemoryDial(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CPhoneMemoryDialProperty &prop = m_fblock->memoryDial;
    int request = msg.m_opType;
    int opType = 0;
    CMostPayload payload;
    CtemicMostHandle handle(msg);
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 8:
        if (!api->onMemoryDial(handle, prop.index())) {
            opType = 32;
            payload = getErrorInfo(5);
        }
        break;
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}

void CtemicphonemostdeviceCtrl::onVoiceMailDial(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CTelephoneFblock *fblock = m_fblock;
    CMostProperty &prop = fblock->voiceMailDial;
    int opType = 0;
    int request = msg.m_opType;
    CPhoneVoiceMailNumberProperty &mailbox = fblock->voiceMailNumber;
    CHBString number;
    CMostPayload payload;
    CtemicMostHandle handle(msg);
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 8:
        prop.setReceiver(msg.m_sender);
    case 6:
        number = mailbox.number();
        if (number != CHBString(emptyText)) {
            if (!api->onDial(handle, number)) {
                opType = 32;
                payload = getErrorInfo(5);
            }
        } else {
            opType = 32;
            payload = getErrorInfo(5);
        }
        break;
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}
