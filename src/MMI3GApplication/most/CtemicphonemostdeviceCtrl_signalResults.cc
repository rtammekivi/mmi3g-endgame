/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 */
#include "CtemicphonemostdeviceCtrl.h"

extern const char cardReaderFalse[] __asm__("s_09725a4c");
extern const char cardReaderTrue[] __asm__("s_09725a94");
extern const char cardReaderInvalid[] __asm__("s_09725adc");

int CtemicphonemostdeviceCtrl::RespSIMCardReader(int state, int result, CHBDeviceInfoData *info)
{
    CMostPayload payload;
    CPhoneSIMCardReaderProperty &prop = m_fblock->simCardReader;
    CHBTrace trace(&phoneTrace);
    int opType = getErrorCode(result);
    if (opType) {
        prop.setOpType(opType);
        payload = getErrorInfo(5);
        prop.setPayload(payload);
        prop.send();
    } else {
        prop.setPending(pendingState(opType));
        switch (state) {
        case 0:
        case 1:
            prop.setInserted(0, 0);
            trace.info(cardReaderFalse);
            break;
        case 2:
        case 3:
        case 4:
            prop.setInserted(0, 1);
            trace.info(cardReaderTrue);
            break;
        default:
            trace.error(cardReaderInvalid);
            break;
        }
        prop.send();
    }
    return 0;
}

int CtemicphonemostdeviceCtrl::RespBatteryCharge(int level, int result, CHBDeviceInfoData *info)
{
    CPhoneBatteryChargeProperty &prop = m_fblock->batteryCharge;
    const CMostMessage *msg = 0;
    int charge = 255;
    CHBTrace trace(&phoneTrace);
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    if (opType == 0) {
        if (level < -1 || level > 5) {
            opType = 32;
            result = 5;
        } else {
            charge = level == -1 ? 255 : (unsigned char)level;
        }
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    if (opType) {
        CMostPayload payload;
        prop.setOpType(opType);
        payload = getErrorInfo(result);
        prop.setPayload(payload);
    } else {
        int position = -1;
        if (msg)
            position = msg->m_position;
        prop.setPending(pendingState(opType));
        switch (position) {
        default:
            prop.setLevel(charge);
            prop.setCharging(0);
            break;
        case 1:
            prop.setLevel(charge);
            break;
        case 2:
            prop.setCharging(0);
            break;
        }
    }
    prop.send();
    return 0;
}
