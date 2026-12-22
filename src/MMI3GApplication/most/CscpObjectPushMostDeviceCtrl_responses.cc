/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 */
#include "CscpObjectPushMostDeviceCtrl.h"

extern const char respAbort[] __asm__("s_09723b60");
extern const char respAccept[] __asm__("s_09723b90");
extern const char evntStatus[] __asm__("s_09723bc0");
extern const char illegalStatus[] __asm__("s_09723bf0");
extern const char illegalType[] __asm__("s_09723c34");
extern const char emptyMark[] __asm__("d_09723c78");

int CscpObjectPushMostDeviceCtrl::RespReceiveAbort(int result, CHBDeviceInfoData *info)
{
    CMostProperty &prop = m_fblock->receiveAbort;
    CHBTrace trace(&objectPushTrace);
    trace.info(respAbort);
    if (result != 1) {
        prop.setOpType(32);
        prop.setData(31);
        prop.send();
    } else {
        prop.setOk();
        prop.send();
    }
    return 0;
}

int CscpObjectPushMostDeviceCtrl::RespReceiveGetData(int result, CHBDeviceInfoData *info, const void *data, int size, int remaining)
{
    CObjectPushGetDataProperty &prop = m_fblock->receiveGetData;
    CHBTrace trace(&objectPushTrace);
    trace.info(respAbort);
    if (result != 1) {
        prop.setOpType(32);
        prop.setError(31);
        prop.send();
    } else {
        CMostPayload payload;
        payload.append(data, size);
        prop.setData(payload);
        prop.setSize(remaining);
        prop.setOk();
        prop.send();
    }
    return 0;
}

int CscpObjectPushMostDeviceCtrl::RespReceiveAccept(int result, CHBDeviceInfoData *info)
{
    CMostProperty &prop = m_fblock->receiveAccept;
    CHBTrace trace(&objectPushTrace);
    trace.info(respAccept);
    if (result != 1) {
        prop.setOpType(32);
        prop.setData(31);
        prop.send();
    } else {
        prop.setOk();
        prop.send();
    }
    return 0;
}

int CscpObjectPushMostDeviceCtrl::EvntReceiveStatus(int result, int info, int status, int type, int size, CHBString &name)
{
    CObjectPushReceiveProperty &prop = m_fblock->receiveStatus;
    CHBString suffix;
    CHBTrace trace(&objectPushTrace);
    trace.info(evntStatus);
    if (result != 1) {
        prop.setOpType(32);
        prop.setData(31);
        prop.send();
    } else {
        prop.setOk();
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
        default:
            trace.warning(illegalStatus, status);
            prop.setOpType(32);
            prop.setData(31);
            break;
        }
        switch (type) {
        case 0:
            prop.setType(0);
            break;
        case 1:
            prop.setType(1);
            break;
        default:
            trace.warning(illegalType, type);
            prop.setOpType(32);
            prop.setData(31);
            break;
        }
        prop.setSize(size);
        suffix = name.mid(name.findLast(emptyMark));
        name.truncate(50 - suffix.length());
        name += suffix;
        prop.setName(name);
        prop.send();
    }
    return 0;
}
