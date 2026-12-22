/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 */
#include "CtemicphonemostdeviceCtrl.h"

extern const char commandCalled[] __asm__("s_097256b8");
extern const char commandUnknown[] __asm__("s_097256e4");
extern const char phoneEnableCalled[] __asm__("s_0972577c");
extern const char enablePin[] __asm__("s_097257b8");
extern const char enablePin2[] __asm__("s_09725800");
extern const char enablePuk[] __asm__("s_09725848");
extern const char enablePuk2[] __asm__("s_09725890");
extern const char enableInvalidId[] __asm__("s_097258d8");

void CtemicphonemostdeviceCtrl::onPhoneEnable(Ctemicphoneapi *api, const CMostMessage &msg)
{
    int request = msg.m_opType;
    CPhonePhoneEnableProperty &prop = m_fblock->phoneEnable;
    CPhoneLockStateProperty &lockState = m_fblock->lockState;
    CHBString code;
    CtemicMostHandle handle(msg);
    CMostPayload payload;
    int opType = 0;
    CHBTrace trace(&phoneTrace);
    int ok = 1;
    switch (request) {
    case 8:
        prop.setReceiver(msg.m_sender);
    case 6: {
        code = prop.code();
        int type = prop.type();
        trace.info(phoneEnableCalled, code.c_str());
        switch (type) {
    case 1:
        trace.info(enablePin);
        ok = api->onUnlock(handle, 1, code);
        break;
    case 2:
        trace.info(enablePin2);
        ok = api->onUnlock(handle, 2, code);
        break;
    case 3:
        trace.info(enablePuk);
        if (lockState.state() == 3) {
            m_code = code;
            lockState.setPending(0);
            lockState.setState(9);
            lockState.send();
        } else {
            payload = getErrorInfo(5);
            opType = 32;
        }
        break;
    case 4:
        trace.info(enablePuk2);
        if (lockState.state() == 4) {
            m_code = code;
            lockState.setPending(0);
            lockState.setState(10);
            lockState.send();
        } else {
            payload = getErrorInfo(5);
            opType = 32;
        }
        break;
        default:
            payload = getErrorInfo(5);
            opType = 32;
            break;
        }
        break;
    }
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (!ok) {
        opType = 32;
        payload = getErrorInfo(5);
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

int CtemicphonemostdeviceCtrl::onCommand(void *client, const CMostMessage &msg)
{
    Ctemicphoneapi *api = static_cast<Ctemicphoneapi *>(client);
    CHBTrace trace(&phoneTrace);
    trace.info(commandCalled, msg.m_functionId);
    switch (msg.m_functionId) {
    case 0x103:
        v8(api, msg);
        break;
    case 0x107:
        v9(api, msg);
        break;
    case 0x110:
        v10(api, msg);
        break;
    case 0x111:
        onConnectSync(api, msg);
        break;
    case 0x112:
        onDisconnectSync(api, msg);
        break;
    case 0x113:
        v13(api, msg);
        break;
    case 0x114:
        v14(api, msg);
        break;
    case 0x115:
        v15(api, msg);
        break;
    case 0x116:
        v16(api, msg);
        break;
    case 0x117:
        v17(api, msg);
        break;
    case 0x200:
        onPhoneEnable(api, msg);
        break;
    case 0x202:
        onLockState(api, msg);
        break;
    case 0x250:
        onDialNumber(api, msg);
        break;
    case 0x251:
        onHangup(api, msg);
        break;
    case 0x252:
        onCurrentNumber(api, msg);
        break;
    case 0x253:
        onCallState(api, msg);
        break;
    case 0x255:
        onAccept(api, msg);
        break;
    case 0x25a:
        onCallInfo(api, msg);
        break;
    case 0x423:
        onSignalQuality(api, msg);
        break;
    case 0x426:
        onLineState(api, msg);
        break;
    case 0x443:
        onSendDTMF(api, msg);
        break;
    case 0x446:
        onHandsfree(api, msg);
        break;
    case 0xc08:
        onMemoryDial(api, msg);
        break;
    case 0xf00:
        onVersion(api, msg);
        break;
    case 0x427:
        onRegisterState(api, msg);
        break;
    case 0xc00:
        onPowerState(api, msg);
        break;
    case 0xc01:
        onCradleState(api, msg);
        break;
    case 0xc02:
        onSwitchOnOff(api, msg);
        break;
    case 0xc11:
        onSMSNotification(api, msg);
        break;
    case 0xc20:
        onAudioProperties(api, msg);
        break;
    case 0x421:
        onNetworkOperators(api, msg);
        break;
    case 0x254:
        onCallDuration(api, msg);
        break;
    case 0x552:
        onMPYReleaseReplace(api, msg);
        break;
    case 0x260:
        onHold(api, msg);
        break;
    case 0x261:
        onResume(api, msg);
        break;
    case 0x553:
        onMPYSwap(api, msg);
        break;
    case 0x55a:
        onMPYConference(api, msg);
        break;
    case 0x500:
        onSMSList(api, msg);
        break;
    case 0x501:
        onSMSShowDetails(api, msg);
        break;
    case 0x513:
        onSMSStorages(api, msg);
        break;
    case 0x507:
        onSMSDelete(api, msg);
        break;
    case 0x506:
        onSMSReadDetail(api, msg);
        break;
    case 0x441:
        onVoiceMailNumber(api, msg);
        break;
    case 0x442:
        onVoiceMailDial(api, msg);
        break;
    case 0x554:
        onMPYCallHoldAccept(api, msg);
        break;
    case 0x559:
        onMPYSelect(api, msg);
        break;
    case 0x558:
        onConferenceCall(api, msg);
        break;
    case 0x551:
        onMPYReplace(api, msg);
        break;
    case 0x557:
        onMPYCallTransfer(api, msg);
        break;
    case 0x201:
        onChangeCode(api, msg);
        break;
    case 0x402:
        onCLIR(api, msg);
        break;
    case 0xc55:
        onMPYReject(api, msg);
        break;
    case 0xc51:
        onCallWaitingService(api, msg);
        break;
    case 0x502:
        onSMSSend(api, msg);
        break;
    default:
        trace.info(commandUnknown, msg.m_functionId);
        break;
    }
    return 1;
}

int CtemicphonemostdeviceCtrl::RespPhoneEnable(int result, CHBDeviceInfoData *info)
{
    CPhonePhoneEnableProperty &prop = m_fblock->phoneEnable;
    const CMostMessage *msg = 0;
    CPhoneChangeCodeProperty &changeCode = m_fblock->changeCode;
    CPhoneLockStateProperty &lockState = m_fblock->lockState;
    CMostPayload changePayload;
    CMostPayload payload;
    CHBTrace trace(&phoneTrace);
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    if (!msg)
        return 0;
    switch (msg->m_functionId) {
    case 0x201:
        if (opType) {
            changeCode.setOpType(opType);
            changePayload = getErrorInfo(result);
            changeCode.setPayload(changePayload);
            lockState.setPending(0);
            int state;
            switch (lockState.state()) {
            case 3:
            case 9:
                state = 3;
                break;
            case 4:
            case 10:
                state = 4;
                break;
            default:
                state = 255;
                break;
            }
            lockState.setState(state);
            lockState.send();
        } else {
            changeCode.setPending(0);
        }
        if (msg)
            changeCode.setReceiver(msg->m_sender);
        changeCode.send();
    case 0x200:
        if (opType) {
            prop.setOpType(opType);
            if (result == 3)
                payload << 49;
            else
                payload = getErrorInfo(result);
            prop.setPayload(payload);
        } else {
            prop.setPending(0);
        }
        if (msg)
            prop.setReceiver(msg->m_sender);
        prop.send();
        break;
    default:
        trace.error(enableInvalidId);
        break;
    }
    return 0;
}
