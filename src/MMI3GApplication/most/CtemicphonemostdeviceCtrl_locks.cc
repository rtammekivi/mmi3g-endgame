/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 */
#include "CtemicphonemostdeviceCtrl.h"

extern const char emptyText[] __asm__("d_097256b4");

extern const char voiceMailFailed[] __asm__("s_097259ac");
extern const char simStateReset[] __asm__("s_097259f4");

int CtemicphonemostdeviceCtrl::RespLockState(int state, int result, CHBDeviceInfoData *info)
{
    CPhoneLockStateProperty &prop = m_fblock->lockState;
    unsigned char newState = prop.state();
    CTelephoneSubSystem *subSystem = mostSubSystem();
    const CMostMessage *msg = 0;
    CMostPayload payload;
    if (info) {
        CHBDeviceInfoData *data = info->data();
        if (data->message())
            msg = data->message();
    }
    int opType = getErrorCode(result);
    switch (state) {
    case 0:
        newState = 0;
        subSystem->setPukRequired(0);
        subSystem->setPinRequired(0);
        break;
    case 1:
        newState = 1;
        subSystem->setPukRequired(0);
        subSystem->setPinRequired(0);
        break;
    case 2:
        newState = 2;
        break;
    case 3:
        newState = 3;
        subSystem->setPukRequired(0);
        subSystem->setPinRequired(0);
        break;
    case 4:
        newState = 4;
        break;
    case 5:
        newState = 5;
        subSystem->setPukRequired(0);
        subSystem->setPinRequired(0);
        break;
    case 6:
        newState = 6;
        break;
    case 7:
        newState = 7;
        break;
    case 8:
        newState = 8;
        break;
    case 9:
        newState = 9;
        break;
    case 10:
        newState = 10;
        break;
    case 11:
        if (newState != 8)
            newState = 255;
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
        prop.setState(newState);
    }
    if (msg)
        prop.setReceiver(msg->m_sender);
    prop.send();
    return 0;
}

int CtemicphonemostdeviceCtrl::RespSIMState(int state, int result, CHBDeviceInfoData *info)
{
    int handled = 0;
    CMostPayload payload;
    CPhoneSMSListProperty &smsList = m_fblock->smsList;
    CPhoneSMSStoragesProperty &smsStorages = m_fblock->smsStorages;
    CPhoneLockStateProperty &lockState = m_fblock->lockState;
    CPhoneSerialNumberProperty &serialNumber = m_fblock->serialNumber;
    CPhoneVoiceMailNumberProperty &voiceMail = m_fblock->voiceMailNumber;
    CTelephoneSubSystem *subSystem = mostSubSystem();
    CHBTrace trace(&phoneTrace);
    int opType = getErrorCode(result);
    if (opType) {
        smsList.setOpType(opType);
        payload = getErrorInfo(5);
        smsList.setPayload(payload);
        smsList.send();
        smsStorages.setOpType(opType);
        payload = getErrorInfo(5);
        smsStorages.setPayload(payload);
        smsStorages.send();
    } else {
        if (state == 3) {
            m_phoneType = 3;
            if (!subSystem->setSMSStatus(0, 2)) {
                smsList.setOpType(0);
                payload = getErrorInfo(5);
                smsList.setPayload(payload);
                smsList.send();
                smsStorages.setOpType(0);
                payload = getErrorInfo(5);
                smsStorages.setPayload(payload);
                smsStorages.send();
            }
            subSystem->setPhoneActive(0);
            subSystem->setPinRequired(0);
            subSystem->setPukRequired(0);
            if (voiceMail.number() == CHBString(emptyText)) {
                if (!subSystem->setVoiceMail(0))
                    trace.error(voiceMailFailed);
            }
        } else {
            m_phoneType = state;
            if (state == 1) {
                lockState.setPending(handled);
                lockState.setState(8);
                lockState.send();
            } else if (state == 0) {
                lockState.setPending(handled);
                lockState.setState(255);
                lockState.send();
            }
            switch (state) {
            case 0:
            case 1:
            case 4:
                serialNumber.setType(0);
                serialNumber.setNumber(CHBString(emptyText));
                serialNumber.send();
                break;
            case 2:
                opType = 0;
                break;
            }
            voiceMail.setType(2);
            voiceMail.setNumber(CHBString(emptyText));
            voiceMail.send();
            smsList.resize(0);
            smsList.send();
            smsStorages.setKind(0, 1);
            smsStorages.setUsed(0, 0);
            smsStorages.setTotal(0, 0);
            smsStorages.send();
            smsStorages.resize(0);
            smsStorages.send();
            trace.info(simStateReset);
        }
    }
    if (RespSIMCardReader(state, result, info))
        handled = 1;
    return handled;
}
