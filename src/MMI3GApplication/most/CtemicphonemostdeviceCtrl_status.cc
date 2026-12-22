/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 */
#include "CtemicphonemostdeviceCtrl.h"

extern const char networkOperatorsGet[] __asm__("s_09725ca4");
extern const char clirInvalid[] __asm__("s_09725c28");
extern const char callWaitingInvalid[] __asm__("s_09725c60");

extern const char onLineStateCalled[] __asm__("s_09725d04");

void CtemicphonemostdeviceCtrl::onLockState(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CPhoneLockStateProperty &prop = m_fblock->lockState;
    int request = msg.m_opType;
    CMostPayload payload;
    CtemicMostHandle handle(msg);
    int opType = 0;
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 1:
    case 16:
    case 17:
        if (!api->onGetLockState(handle)) {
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

void CtemicphonemostdeviceCtrl::onNetworkOperators(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CMostProperty &prop = m_fblock->networkOperators;
    int opType = 0;
    int request = msg.m_opType;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 1:
        opType = 32;
        trace.error(networkOperatorsGet);
        payload = getErrorInfo(5);
        break;
    case 0:
    case 2:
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

void CtemicphonemostdeviceCtrl::onVoiceMailNumber(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CPhoneVoiceMailNumberProperty &prop = m_fblock->voiceMailNumber;
    int request = msg.m_opType;
    CtemicMostHandle handle(msg);
    CMostPayload payload;
    int opType = 0;
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 1:
    case 16:
    case 17:
        if (!api->onGetVoiceMailNumber(handle)) {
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

void CtemicphonemostdeviceCtrl::onSignalQuality(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CPhoneSignalQualityProperty &prop = m_fblock->signalQuality;
    int request = msg.m_opType;
    CtemicMostHandle handle(msg);
    CMostPayload payload;
    int opType = 0;
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 1:
    case 16:
    case 17:
        if (!api->onGetSignalQuality(handle)) {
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

void CtemicphonemostdeviceCtrl::onLineState(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CMostProperty &prop = m_fblock->lineState;
    int request = msg.m_opType;
    CtemicMostHandle handle(msg);
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    int opType = 0;
    trace.info(onLineStateCalled);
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

void CtemicphonemostdeviceCtrl::onRegisterState(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CPhoneRegisterStateProperty &prop = m_fblock->registerState;
    int request = msg.m_opType;
    CtemicMostHandle handle(msg);
    CMostPayload payload;
    int opType = 0;
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 1:
    case 16:
    case 17:
        if (!api->onGetRegisterState(handle)) {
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

void CtemicphonemostdeviceCtrl::onSIMCardReader(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CMostPayload payload;
    CMostProperty &prop = m_fblock->simCardReader;
    prop.setOpType(32);
    payload = getErrorInfo(5);
    prop.setPayload(payload);
    prop.send();
}

void CtemicphonemostdeviceCtrl::onBatteryCharge(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CPhoneBatteryChargeProperty &prop = m_fblock->batteryCharge;
    int request = msg.m_opType;
    CtemicMostHandle handle(msg);
    CMostPayload payload;
    int opType = 0;
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 1:
    case 16:
    case 17:
        if (!api->onGetBatteryCharge(handle)) {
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
    } else {
        prop.setPending(0);
    }
    prop.setReceiver(msg.m_sender);
    prop.send();
}

void CtemicphonemostdeviceCtrl::onPowerState(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CPhonePowerStateProperty &prop = m_fblock->powerState;
    int request = msg.m_opType;
    CMostPayload payload;
    CtemicMostHandle handle(msg);
    int opType = 0;
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 1:
    case 16:
    case 17:
        if (!api->onGetPowerState(handle)) {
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
    } else {
        prop.setPending(0);
    }
    prop.setReceiver(msg.m_sender);
    prop.send();
}

void CtemicphonemostdeviceCtrl::onCradleState(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CPhoneCradleStateProperty &prop = m_fblock->cradleState;
    int request = msg.m_opType;
    CMostPayload payload;
    CtemicMostHandle handle(msg);
    int opType = 0;
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 1:
    case 16:
    case 17:
        if (!api->onGetCradleState(handle)) {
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

void CtemicphonemostdeviceCtrl::onSwitchOnOff(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CPhoneSwitchOnOffProperty &prop = m_fblock->switchOnOff;
    int request = msg.m_opType;
    CMostPayload payload;
    CtemicMostHandle handle(msg);
    int opType = 0;
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 8:
        if (prop.on() == 1) {
            if (!api->onSwitchOn(handle)) {
                opType = 32;
                payload = getErrorInfo(5);
            }
        } else {
            if (!api->onSwitchOff(handle)) {
                opType = 32;
                payload = getErrorInfo(5);
            }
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

void CtemicphonemostdeviceCtrl::onAudioProperties(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CPhoneAudioPropertiesProperty &prop = m_fblock->audioProperties;
    int request = msg.m_opType;
    int opType = 0;
    CtemicMostHandle handle(msg);
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 1:
    case 16:
    case 17:
        if (!api->onGetInbandRinging(handle)) {
            opType = 32;
            payload = getErrorInfo(5);
        }
        if (!api->onGetEchoCancellation(handle)) {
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
        prop.setSignalAvailable(0);
        prop.setEchoCancellation(0);
        prop.setInbandRinging(0);
        prop.setReceiver(msg.m_sender);
        prop.send();
    }
}

void CtemicphonemostdeviceCtrl::onVersion(Ctemicphoneapi *api, const CMostMessage &msg)
{
    int request = msg.m_opType;
    const char *version = 0;
    CPhoneVersionProperty &prop = m_fblock->version;
    CMostPayload payload;
    int opType = 0;
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 1:
    case 16:
    case 17:
        version = api->getVersion();
        if (!version) {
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
    } else {
        prop.setPending(0);
        prop.setVersion(CHBString(version));
    }
    prop.setReceiver(msg.m_sender);
    prop.send();
}

void CtemicphonemostdeviceCtrl::onCLIR(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CPhoneCLIRProperty &prop = m_fblock->clir;
    int request = msg.m_opType;
    CMostPayload payload;
    CtemicMostHandle handle(msg);
    int action = 1;
    int opType = 0;
    int mode = 0;
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 8:
        prop.setReceiver(msg.m_sender);
    case 6:
        switch (prop.mode()) {
        case 0:
            mode = 0;
            break;
        case 1:
            mode = 1;
            break;
        case 2:
            mode = 2;
            break;
        case 3:
            action = 2;
            break;
        default:
            trace.error(clirInvalid);
            break;
        }
        if (!api->onCLIR(handle, action, mode)) {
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

void CtemicphonemostdeviceCtrl::onCallWaitingService(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CPhoneCallWaitingProperty &prop = m_fblock->callWaiting;
    int request = msg.m_opType;
    CMostPayload payload;
    int opType = 0;
    CtemicMostHandle handle(msg);
    int serviceClass = 1;
    int action = 1;
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 8:
        prop.setReceiver(msg.m_sender);
    case 6:
        switch (prop.action()) {
        case 0:
            action = 0;
            break;
        case 1:
            action = 1;
            break;
        case 2:
            action = 2;
            break;
        default:
            trace.error(callWaitingInvalid);
            break;
        }
        switch (prop.serviceClass()) {
        case 0:
            serviceClass = 1;
            break;
        case 1:
            serviceClass = 2;
            break;
        case 2:
            serviceClass = 4;
            break;
        default:
            trace.error(callWaitingInvalid);
            break;
        }
        if (!api->onCallWaiting(handle, action, serviceClass)) {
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

void CtemicphonemostdeviceCtrl::onHandsfree(Ctemicphoneapi *api, const CMostMessage &msg)
{
    bool on = 1;
    CPhoneHandsfreeProperty &prop = m_fblock->handsfree;
    int request = msg.m_opType;
    int opType = 0;
    CMostPayload payload;
    CtemicMostHandle handle(msg);
    CHBTrace trace(&phoneTrace);
    switch (request) {
    case 0:
    case 1:
    case 16:
    case 17:
        on &= prop.muted() != 1;
        if (!api->onSetHandsfree(handle, on)) {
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
