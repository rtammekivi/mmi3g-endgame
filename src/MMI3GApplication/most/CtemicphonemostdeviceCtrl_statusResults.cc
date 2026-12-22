/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 */
#include "CtemicphonemostdeviceCtrl.h"

extern const char emptyText[] __asm__("d_097256b4");

extern const char errorCodeNotOpen[] __asm__("s_09725720");
extern const char unknownPowerState[] __asm__("s_097262ec");
extern const char inbandModeUnknown[] __asm__("s_09726330");
extern const char echoModeUnknown[] __asm__("s_09726374");

int CtemicphonemostdeviceCtrl::RespCallWaiting(int result, CHBDeviceInfoData *info)
{
    const CMostMessage *msg = 0;
    CPhoneCallWaitingProperty &prop = m_fblock->callWaiting;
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

int CtemicphonemostdeviceCtrl::RespSwitchOnOff(int result, CHBDeviceInfoData *info)
{
    const CMostMessage *msg = 0;
    CPhoneSwitchOnOffProperty &prop = m_fblock->switchOnOff;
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

int CtemicphonemostdeviceCtrl::RespCLIR(int result, CHBDeviceInfoData *info)
{
    CPhoneCLIRProperty &prop = m_fblock->clir;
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
        prop.setStatus(0);
        prop.setMode(0);
        prop.setPending(0);
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    return 0;
}

int CtemicphonemostdeviceCtrl::RespVoiceMailNumber(const char *number, int type, int result, CHBDeviceInfoData *info)
{
    const CMostMessage *msg = 0;
    CPhoneVoiceMailNumberProperty &prop = m_fblock->voiceMailNumber;
    CMostPayload payload;
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    prop.setType(2);
    prop.setNumber(CHBString(number));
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

int CtemicphonemostdeviceCtrl::RespCradleState(int state, int result, CHBDeviceInfoData *info)
{
    CPhoneCradleStateProperty &prop = m_fblock->cradleState;
    int cradle;
    const CMostMessage *msg = 0;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    switch (state) {
    case 1:
        cradle = 2;
        break;
    case 0:
        cradle = 255;
        break;
    case 2:
        cradle = 1;
        break;
    case 3:
        cradle = 0;
        break;
    default:
        trace.error(unknownPowerState, state);
        opType = 32;
        result = 5;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        payload = getErrorInfo(result);
        prop.setPayload(payload);
    } else {
        prop.setPending(0);
        prop.setState(cradle);
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    return 0;
}

int CtemicphonemostdeviceCtrl::RespPowerState(int state, int result, CHBDeviceInfoData *info)
{
    CPhonePowerStateProperty &prop = m_fblock->powerState;
    int power;
    CTelephoneSubSystem *subSystem = mostSubSystem();
    const CMostMessage *msg = 0;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    switch (state) {
    case 0:
        power = 255;
        break;
    case 1:
        power = 1;
        break;
    case 2:
        subSystem->setPhoneActive(0);
        power = 0;
        break;
    case 3:
        power = 3;
        break;
    case 4:
        power = 2;
        break;
    case 5:
        power = 255;
        break;
    default:
        opType = 32;
        result = 5;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        payload = getErrorInfo(result);
        prop.setPayload(payload);
    } else {
        prop.setPending(0);
        prop.setState(power);
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    return 0;
}

int CtemicphonemostdeviceCtrl::RespRegisterState(int state, int result, CHBDeviceInfoData *info)
{
    CPhoneRegisterStateProperty &prop = m_fblock->registerState;
    CMostPayload payload;
    const CMostMessage *msg = 0;
    CHBTrace trace(&phoneTrace);
    int registration;
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    switch (state) {
    case 0:
        registration = 255;
        break;
    case 1:
        registration = 0;
        break;
    case 2:
        registration = 1;
        break;
    case 3:
        registration = 2;
        break;
    case 4:
        registration = 3;
        break;
    case 5:
        registration = 4;
        break;
    default:
        opType = 32;
        payload = getErrorInfo(5);
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        payload = getErrorInfo(result);
        prop.setPayload(payload);
    } else {
        prop.setPending(0);
        prop.setState(registration);
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    return 0;
}

int CtemicphonemostdeviceCtrl::RespHandsfree(int mode, int result, CHBDeviceInfoData *info)
{
    const CMostMessage *msg = 0;
    CPhoneHandsfreeProperty &prop = m_fblock->handsfree;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    switch (mode) {
    case 0:
        prop.setMuted(1);
        break;
    case 1:
        prop.setMuted(0);
        break;
    default:
        opType = 32;
        result = 5;
        break;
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

int CtemicphonemostdeviceCtrl::RespSignalQuality(int rssi, int ber, int result, CHBDeviceInfoData *info)
{
    CPhoneSignalQualityProperty &prop = m_fblock->signalQuality;
    CPhoneAudioPropertiesProperty &audio = m_fblock->audioProperties;
    int available;
    CMostPayload payload;
    const CMostMessage *msg = 0;
    CHBTrace trace(&phoneTrace);
    int percent;
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    if (rssi == -1) {
        rssi = 99;
        available = 0;
    } else {
        rssi *= 3;
        available = 1;
    }
    if (opType) {
        prop.setOpType(opType);
        payload = getErrorInfo(result);
        prop.setPayload(payload);
    } else {
        prop.setPending(0);
        prop.setPercent(rssi);
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    audio.setSignalAvailable(available);
    audio.send();
    return 0;
}

int CtemicphonemostdeviceCtrl::RespInbandRinging(int mode, int result, CHBDeviceInfoData *info)
{
    CPhoneAudioPropertiesProperty &prop = m_fblock->audioProperties;
    int value;
    const CMostMessage *msg = 0;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    getErrorCode(result);
    switch (mode) {
    case 1:
        value = 1;
        break;
    case 0:
        value = 0;
        break;
    case 2:
        value = 0;
        break;
    default:
        trace.error(inbandModeUnknown, mode);
        value = 0;
        break;
    }
    prop.setInbandRinging(value);
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    return 0;
}

int CtemicphonemostdeviceCtrl::RespEchoCancellation(int mode, int result, CHBDeviceInfoData *info)
{
    CPhoneAudioPropertiesProperty &prop = m_fblock->audioProperties;
    int value;
    const CMostMessage *msg = 0;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    getErrorCode(result);
    switch (mode) {
    case 0:
        value = 0;
        break;
    case 1:
        value = 1;
        break;
    default:
        trace.error(echoModeUnknown, mode);
        value = 0;
        break;
    }
    prop.setEchoCancellation(value);
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    return 0;
}

int CtemicphonemostdeviceCtrl::RespCLIRStatus(int mode, int status, int result, CHBDeviceInfoData *info)
{
    int clirStatus;
    CPhoneCLIRStatusProperty &prop = m_fblock->clirStatus;
    int clirMode = 2;
    const CMostMessage *msg = 0;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    switch (mode) {
    case 0:
        clirMode = 0;
        break;
    case 1:
        clirMode = 1;
        break;
    case 2:
        clirMode = 2;
        break;
    case 3:
        clirMode = 3;
        break;
    case 4:
        clirMode = 4;
        break;
    default:
        opType = 32;
        break;
    }
    switch (status) {
    case 0:
        clirStatus = 0;
        break;
    case 1:
        clirStatus = 1;
        break;
    case 2:
        clirStatus = 2;
        break;
    default:
        opType = 32;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        payload = getErrorInfo(5);
        prop.setPayload(payload);
    } else {
        prop.setPending(0);
        prop.setMode(clirMode);
        prop.setStatus(clirStatus);
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    return 0;
}

int CtemicphonemostdeviceCtrl::RespCallWaitingStatus(int status, int serviceClass, int result, CHBDeviceInfoData *info)
{
    CPhoneCallWaitingStatusProperty &prop = m_fblock->callWaitingStatus;
    const CMostMessage *msg = 0;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    int value = 0;
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    switch (status) {
    case 0:
        value = 1;
        break;
    case 1:
        value = 2;
        break;
    case 2:
        value = 0;
        break;
    default:
        opType = 32;
        break;
    }
    switch (serviceClass) {
    case 0:
        prop.setVoice(value);
        break;
    case 1:
        prop.setData(value);
        break;
    case 2:
        prop.setFax(value);
        break;
    default:
        opType = 32;
        break;
    }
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

int CtemicphonemostdeviceCtrl::RespSerialNumberIMEI(const char *number, int result)
{
    CHBTrace trace(&phoneTrace);
    CPhoneSerialNumberProperty &prop = m_fblock->serialNumber;
    if (((result == 1) & (number != 0)) != 0) {
        prop.setType(254);
        prop.setNumber(CHBString(number));
        prop.send();
    } else if (m_phoneType == 3) {
        prop.setType(254);
        prop.setNumber(CHBString(emptyText));
        prop.send();
    }
    return 0;
}

int CtemicphonemostdeviceCtrl::RespSerialNumberIMSI(const char *number, int result)
{
    CHBTrace trace(&phoneTrace);
    CPhoneSerialNumberProperty &prop = m_fblock->serialNumber;
    if (((result == 1) & (number != 0)) != 0) {
        prop.setType(1);
        prop.setNumber(CHBString(number));
        prop.send();
    } else if (m_phoneType == 3) {
        prop.setType(1);
        prop.setNumber(CHBString(emptyText));
        prop.send();
    }
    return 0;
}

int CtemicphonemostdeviceCtrl::RespSerialNumberSIMID(const char *number, int result)
{
    CHBTrace trace(&phoneTrace);
    CPhoneSerialNumberProperty &prop = m_fblock->serialNumber;
    if (((result == 1) & (number != 0)) != 0) {
        prop.setType(3);
        prop.setNumber(CHBString(number));
        prop.send();
    } else if (m_phoneType == 3) {
        prop.setType(3);
        prop.setNumber(CHBString(emptyText));
        prop.send();
    }
    return 0;
}

int CtemicphonemostdeviceCtrl::getErrorCode(int result)
{
    int opType = 0;
    CHBTrace trace(&phoneTrace);
    switch (result) {
    case 1:
        break;
    case 7:
        trace.info(errorCodeNotOpen);
        break;
    default:
        opType = 32;
        break;
    }
    return opType;
}

CMostPayload CtemicphonemostdeviceCtrl::getErrorInfo(int result)
{
    CMostPayload payload;
    if (result != 1)
        payload << 16;
    return payload;
}
