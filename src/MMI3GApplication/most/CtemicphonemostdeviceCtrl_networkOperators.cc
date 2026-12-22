/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 */
#include "CtemicphonemostdeviceCtrl.h"

extern const char emptyText[] __asm__("d_097256b4");

int CtemicphonemostdeviceCtrl::RespNetworkOperator(const char *code, const char *name, int mode, int result, CHBDeviceInfoData *info)
{
    int opType;
    CPhoneNetworkOperatorsProperty &prop = m_fblock->networkOperators;
    CMostPayload payload;
    const CMostMessage *msg = 0;
    unsigned char i = 0;
    unsigned char count = prop.m_count;
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    opType = getErrorCode(result);
    for (; i < count && prop.entry(i).m_code + 17 != 0 && code != 0; i++) {
        if (compareText(prop.entry(i).m_code + 17, code) == 0) {
            prop.setName(i, CHBString(name));
            prop.setCode(i, CHBString(code));
            prop.setAvailability(i, 2);
            prop.setTechnology(i, 7);
            prop.setCodeCoding(0, 255);
            prop.setNameCoding(0, 255);
            i = count;
        } else if (compareText(emptyText, prop.entry(i).m_code + 17) == 0) {
            prop.setName(i, CHBString(name));
            prop.setCode(i, CHBString(code));
            prop.setAvailability(i, 2);
            prop.setTechnology(i, 7);
            prop.setCodeCoding(0, 255);
            prop.setNameCoding(0, 255);
            i = count;
        }
    }
    if (i < prop.count()) {
        prop.setName(i, CHBString(name));
        prop.setCode(i, CHBString(code));
        prop.setAvailability(i, 2);
        prop.setTechnology(i, 7);
        prop.setCodeCoding(0, 255);
        prop.setNameCoding(0, 255);
    }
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
