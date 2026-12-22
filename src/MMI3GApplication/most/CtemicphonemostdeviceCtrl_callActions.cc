/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 */
#include "CtemicphonemostdeviceCtrl.h"

extern const char splitSwap[] __asm__("s_09725de0");
extern const char splitHoldAccept[] __asm__("s_09725e18");
extern const char splitUnknown[] __asm__("s_09725e64");
extern const char swapNoInfo[] __asm__("s_09725ea0");
extern const char storagesUnknown[] __asm__("s_09725b28");

int CtemicphonemostdeviceCtrl::RespMPYSwap(int result, CHBDeviceInfoData *info)
{
    CTelephoneFblock *fblock = m_fblock;
    CMostProperty &mpySwap = fblock->mpySwap;
    CMostProperty &mpyCallHoldAccept = fblock->mpyCallHoldAccept;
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
        case 0x553:
            trace.info(splitSwap);
            if (opType) {
                mpySwap.setOpType(opType);
                payload = getErrorInfo(5);
                mpySwap.setPayload(payload);
            } else {
                mpySwap.setPending(0);
            }
            mpySwap.setReceiver(msg->m_sender);
            mpySwap.send();
            break;
        case 0x554:
            trace.info(splitHoldAccept);
            if (opType) {
                mpyCallHoldAccept.setOpType(opType);
                payload = getErrorInfo(5);
                mpySwap.setPayload(payload);
            } else {
                mpyCallHoldAccept.setPending(0);
            }
            mpyCallHoldAccept.setReceiver(msg->m_sender);
            mpyCallHoldAccept.send();
            break;
        default:
            trace.info(splitUnknown);
            break;
        }
    } else {
        trace.error(swapNoInfo);
    }
    return 0;
}

int CtemicphonemostdeviceCtrl::RespSMSStorages(unsigned count, unsigned total, int result, CHBDeviceInfoData *info)
{
    CHBTrace trace(&phoneTrace);
    CPhoneSMSListProperty &list = m_fblock->smsList;
    CPhoneSMSStoragesProperty &storages = m_fblock->smsStorages;
    const CMostMessage *msg = 0;
    CHBString text;
    CMostPayload payload;
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    if (opType) {
        list.setOpType(opType);
        list.setPayload(payload);
    } else {
        list.setPending(0);
        for (unsigned i = 0; i < count && i < list.m_count; i++) {
            list.setIndex(i, i + 1);
            list.setStatus(i, 4);
            list.setAddress(i, text);
            list.setAddressCoding(i, 255);
            list.setDate(i, text);
            list.setDateCoding(i, 255);
            list.setText(i, text);
            list.setTextCoding(i, 255);
        }
    }
    storages.setKind(0, 1);
    storages.setUsed(0, count);
    storages.setTotal(0, count);
    if (msg) {
        switch (msg->m_functionId) {
        case 0x501:
            list.setReceiver(msg->m_sender);
            break;
        case 0x513:
            storages.setReceiver(msg->m_sender);
            break;
        default:
            trace.error(storagesUnknown);
            break;
        }
    }
    list.send();
    storages.send();
    return 0;
}
