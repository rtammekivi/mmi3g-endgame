/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 */
#include "CtemicphonemostdeviceCtrl.h"

extern const char dateFormat[] __asm__("s_09725d3c");
extern const char timeFormat[] __asm__("s_09725d4c");
extern const char showDetailsCalled[] __asm__("s_09725d5c");
void *hbMemset(void *p, int value, unsigned size) __asm__("FUN_0804b7cc");
int formatText(char *text, const char *format, ...) __asm__("FUN_0804bf58");

int CtemicphonemostdeviceCtrl::RespSMSReadDetail(const char *text, const char *address, const char *name, const char *serviceCenter, int year, int month, int day, int hour, int minute, int second, int kind, int status, int result, CHBDeviceInfoData *info)
{
    CPhoneSMSReadDetailProperty &prop = m_fblock->smsReadDetail;
    CMostPayload payload;
    const CMostMessage *msg = 0;
    CPhoneSMSNotificationProperty &notification = m_fblock->smsNotification;
    CHBTrace trace(&phoneTrace);
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    if (result == 3) {
        unsigned char error[8];
        __builtin_memset(error, 0, sizeof(error));
        error[0] = 97;
        error[1] = 16;
        payload.append(error, sizeof(error));
        prop.setOpType(32);
        prop.setPayload(payload);
    } else {
        int opType = getErrorCode(result);
        if (anyMissing(opType != 0, text == 0) || anyMissing(address == 0, name == 0) || serviceCenter == 0) {
            unsigned char error[8];
            __builtin_memset(error, 0, sizeof(error));
            error[0] = 97;
            error[1] = 255;
            payload.append(error, sizeof(error));
            prop.setOpType(32);
            prop.setPayload(payload);
        } else {
            prop.setPending(0);
            notification.setPending(0);
            notification.setKind(2);
            notification.setIndex(m_smsReadIndex);
            notification.send();
            notification.setKind(0);
            notification.send();
        }
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    return 0;
}

int CtemicphonemostdeviceCtrl::RespSMSShowDetails(const char *text, const char *address, const char *name, const char *serviceCenter, int year, int month, int day, int hour, int minute, int second, int kind, int status, int result, CHBDeviceInfoData *info)
{
    CPhoneSMSShowDetailsProperty &prop = m_fblock->smsShowDetails;
    CMostPayload payload;
    const CMostMessage *msg = 0;
    CHBTrace trace(&phoneTrace);
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    if (result == 3) {
        unsigned char error[8];
        __builtin_memset(error, 0, sizeof(error));
        error[0] = 97;
        error[1] = 16;
        payload.append(error, sizeof(error));
        prop.setOpType(32);
        prop.setPayload(payload);
    } else {
        int opType = getErrorCode(result);
        if (anyMissing(opType != 0, text == 0) || anyMissing(address == 0, name == 0) || serviceCenter == 0) {
            unsigned char error[8];
            __builtin_memset(error, 0, sizeof(error));
            error[0] = 97;
            error[1] = 255;
            payload.append(error, sizeof(error));
            prop.setOpType(32);
            prop.setPayload(payload);
        } else {
            char date[30];
            char time[30];
            hbMemset(date, 0, sizeof(date));
            hbMemset(time, 0, sizeof(time));
            formatText(date, dateFormat, year, month, day);
            formatText(time, timeFormat, hour, minute, second);
            prop.setPending(0);
        prop.setAddress(CHBString(address));
        prop.setAddressCoding(255);
        prop.setName(CHBString(name));
        prop.setNameCoding(255);
        prop.setServiceCenter(CHBString(serviceCenter));
        prop.setServiceCenterCoding(255);
        prop.setText(CHBString(text));
        prop.setTextCoding(255);
        prop.setDate(CHBString(date));
        prop.setDateCoding(255);
        prop.setTime(CHBString(time));
        prop.setTimeCoding(255);
            switch (status) {
        case 0:
            prop.setStatus(0);
            break;
        case 1:
            prop.setStatus(1);
            break;
        case 2:
            prop.setStatus(2);
            break;
        case 3:
            prop.setStatus(3);
            break;
            default:
                trace.error(showDetailsCalled);
                prop.setStatus(4);
                break;
            }
        }
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    return 0;
}
