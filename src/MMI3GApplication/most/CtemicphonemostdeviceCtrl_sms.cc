/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 */
#include "CtemicphonemostdeviceCtrl.h"

extern const char noDeviceInfo[] __asm__("s_09725b6c");

void CtemicphonemostdeviceCtrl::onSMSList(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CMostProperty &prop = m_fblock->smsList;
    int opType = 0;
    int request = msg.m_opType;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 0:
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

void CtemicphonemostdeviceCtrl::onSMSShowDetails(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CPhoneSMSShowDetailsProperty &prop = m_fblock->smsShowDetails;
    int request = msg.m_opType;
    CMostPayload payload;
    CtemicMostHandle handle(msg);
    CHBTrace trace(&phoneTrace);
    int opType = 0;
    switch (request) {
    case 8:
        prop.setReceiver(msg.m_sender);
    case 6:
        if (!api->onSMSPeekDetail(handle, prop.index())) {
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
        prop.setIndex(prop.index());
    }
}

void CtemicphonemostdeviceCtrl::onSMSReadDetail(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CPhoneSMSReadDetailProperty &prop = m_fblock->smsReadDetail;
    int request = msg.m_opType;
    CMostPayload payload;
    CtemicMostHandle handle(msg);
    int opType = 0;
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 8:
        prop.setReceiver(msg.m_sender);
        m_smsReadIndex = prop.index();
        if (prop.storage() == 1) {
            if (!api->onSMSReadDetail(handle, prop.index())) {
                opType = 32;
                payload = getErrorInfo(5);
            }
        } else {
            opType = 6;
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

void CtemicphonemostdeviceCtrl::onSMSDelete(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CPhoneSMSDeleteProperty &prop = m_fblock->smsDelete;
    int request = msg.m_opType;
    CMostPayload payload;
    CtemicMostHandle handle(msg);
    CHBTrace trace(&phoneTrace);
    int opType = 0;
    switch (request) {
    case 8:
        prop.setReceiver(msg.m_sender);
    case 6:
        m_smsDeleteIndex = prop.index();
        if (!api->onSMSDelete(handle, prop.index())) {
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

void CtemicphonemostdeviceCtrl::onSMSNotification(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CPhoneSMSNotificationProperty &prop = m_fblock->smsNotification;
    int opType = 0;
    int request = msg.m_opType;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 1:
    case 16:
    case 17:
        prop.setKind(0);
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
    } else {
        prop.setPending(0);
    }
    prop.setReceiver(msg.m_sender);
    prop.send();
}

int CtemicphonemostdeviceCtrl::RespSMSSend(int reference, int result, CHBDeviceInfoData *info)
{
    const CMostMessage *msg = 0;
    CMostProperty &prop = m_fblock->smsSend;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    if (msg) {
        if (opType) {
            prop.setOpType(opType);
            payload = getErrorInfo(result);
            prop.setPayload(payload);
        } else {
            prop.setPending(0);
        }
        prop.setReceiver(msg->m_sender);
        prop.send();
    } else {
        trace.error(noDeviceInfo);
    }
    return 0;
}

int CtemicphonemostdeviceCtrl::RespNewSMS(int index)
{
    CPhoneSMSNotificationProperty &prop = m_fblock->smsNotification;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    if (index < 0) {
        prop.setOpType(32);
        payload << 16;
        prop.setPayload(payload);
    } else {
        prop.setPending(0);
        prop.setKind(1);
        prop.setIndex(index);
        prop.send();
        prop.setKind(0);
    }
    prop.send();
    return 0;
}

int CtemicphonemostdeviceCtrl::RespSMSDelete(int result, CHBDeviceInfoData *info)
{
    CPhoneSMSDeleteProperty &prop = m_fblock->smsDelete;
    CMostPayload payload;
    const CMostMessage *msg = 0;
    CPhoneSMSNotificationProperty &notification = m_fblock->smsNotification;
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
        notification.setPending(0);
        notification.setKind(3);
        notification.setIndex(m_smsDeleteIndex);
        notification.send();
        notification.setKind(0);
        notification.send();
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    return 0;
}
