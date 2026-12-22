/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 */
#include "CtemicphonemostdeviceCtrl.h"

extern const char noDeviceInfo[] __asm__("s_09725b6c");
extern const char mpyReplaceNoInfo[] __asm__("s_09725964");

int CtemicphonemostdeviceCtrl::RespMPYReplace(int result, CHBDeviceInfoData *info)
{
    CTelephoneFblock *fblock = m_fblock;
    CMostProperty &mpyReleaseReplace = fblock->mpyReleaseReplace;
    CMostProperty &mpyReplace = fblock->mpyReplace;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    const CMostMessage *msg = 0;
    int opType = getErrorCode(result);
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    if (msg) {
        switch (msg->m_functionId) {
        case 0x552:
            if (opType) {
                mpyReleaseReplace.setOpType(opType);
                payload = getErrorInfo(5);
                mpyReleaseReplace.setPayload(payload);
            } else {
                mpyReleaseReplace.setPending(0);
            }
            mpyReleaseReplace.setReceiver(msg->m_sender);
            mpyReleaseReplace.send();
            break;
        case 0x551:
            if (opType) {
                mpyReplace.setOpType(opType);
                payload = getErrorInfo(5);
                mpyReplace.setPayload(payload);
            } else {
                mpyReplace.setPending(0);
            }
            mpyReplace.setReceiver(msg->m_sender);
            mpyReplace.send();
            break;
        }
    } else {
        trace.error(mpyReplaceNoInfo);
    }
    return 0;
}

int CtemicphonemostdeviceCtrl::RespDialNumber(int callId, int result, CHBDeviceInfoData *info)
{
    CTelephoneFblock *fblock = m_fblock;
    CPhoneDialNumberProperty &dialNumber = fblock->dialNumber;
    CPhoneVoiceMailDialProperty &voiceMailDial = fblock->voiceMailDial;
    CMostPayload payload;
    const CMostMessage *msg = 0;
    CHBTrace trace(&phoneTrace);
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    callId--;
    if (msg) {
        switch (msg->m_functionId) {
        case 0x250:
            if (opType) {
                dialNumber.setOpType(opType);
                payload = getErrorInfo(result);
                dialNumber.setPayload(payload);
            } else {
                dialNumber.setPending(0);
                dialNumber.setCallId(callId);
            }
            dialNumber.setReceiver(msg->m_sender);
            dialNumber.send();
            break;
        case 0x442:
            if (opType) {
                voiceMailDial.setOpType(opType);
                payload = getErrorInfo(result);
                voiceMailDial.setPayload(payload);
            } else {
                voiceMailDial.setPending(0);
                voiceMailDial.setCallId(callId);
            }
            voiceMailDial.setReceiver(msg->m_sender);
            voiceMailDial.send();
            break;
        }
    } else {
        trace.error(noDeviceInfo);
    }
    return 0;
}
