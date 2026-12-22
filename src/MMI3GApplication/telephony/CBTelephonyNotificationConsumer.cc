/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceTelephonyCallbacks __asm__("d_09cdb660");
extern const char msgResponseSendDTMF[] __asm__("s_0950d820");
extern const char msgResponsePhoneEnable[] __asm__("s_0950d848");
extern const char msgResponseAcceptCall[] __asm__("s_0950d874");
extern const char msgResultOk[] __asm__("s_0950d89c");
extern const char msgActivationStatus[] __asm__("s_0950d8bc");
extern const char msgPowerStatus[] __asm__("s_0950d8f4");
extern const char msgLockStatus[] __asm__("s_0950d924");
extern const char msgRegisterStatus[] __asm__("s_0950d950");
extern const char msgMPCallStatus[] __asm__("s_0950d984");
extern const char msgLineStatus[] __asm__("s_0950d9b4");
extern const char msgSignalQuality[] __asm__("s_0950d9e0");
extern const char msgNetworkProvider[] __asm__("s_0950da14");
extern const char msgHandsFreeStatus[] __asm__("s_0950da4c");
extern const char msgMuteStatus[] __asm__("s_0950da84");
extern const char msgActiveCallDurations[] __asm__("s_0950dab0");
extern const char msgOnHoldCallDurations[] __asm__("s_0950daf4");
extern const char msgInstIDOfDevice[] __asm__("s_0950db38");
extern const char msgPhoneStatus[] __asm__("s_0950db6c");
extern const char msgAvailableInstIDs[] __asm__("s_0950db9c");
extern const char msgSerialNumber[] __asm__("s_0950dbd8");
extern const char msgSimCardReaderInfo[] __asm__("s_0950dc10");
extern const char msgCallWaitingServiceStatus[] __asm__("s_0950dc50");
extern const char msgCLIRStatus[] __asm__("s_0950dca4");
extern const char msgSendDTMFInProgress[] __asm__("s_0950dcdc");
extern const char msgVoiceMailboxNumber[] __asm__("s_0950dd18");
extern const char msgCallForwardStatus[] __asm__("s_0950dd58");
extern const char msgCallBarringStatus[] __asm__("s_0950ddcc");
extern const char msgCLIR[] __asm__("s_0950de1c");
extern const char msgBatteryLevel[] __asm__("s_0950de3c");
extern const char msgIMEI[] __asm__("s_0950de6c");
extern const char msgIMSI[] __asm__("s_0950de90");
extern const char msgSIMID[] __asm__("s_0950deb4");
extern const char msgUnknownAttribute[] __asm__("s_0950ded8");
extern const char msgUnknownType[] __asm__("s_0950df28");

const char *attributeStateName(int state) __asm__("FUN_08421f1c");
const char *resultName(int result) __asm__("FUN_08421f5c");

enum { EVENT_RESULT_OK = 0x200, EVENT_RESULT_DATA = 0x202, EVENT_RESULT_DATA_CHANGED = 0x203 };

enum { UPD_ID_responsePhoneEnable = 0x80000001, UPD_ID_responseSendDTMF = 0x80000003, UPD_ID_responseAcceptCall = 0x80000008 };

enum {
    UPD_ID_ActivationStatus = 0xc0000000,
    UPD_ID_PowerStatus = 0xc0000001,
    UPD_ID_LockStatus = 0xc0000002,
    UPD_ID_RegisterStatus = 0xc0000003,
    UPD_ID_MPCallStatus = 0xc0000004,
    UPD_ID_LineStatus = 0xc0000005,
    UPD_ID_SignalQuality = 0xc0000006,
    UPD_ID_NetworkProvider = 0xc0000007,
    UPD_ID_HandsFreeStatus = 0xc0000008,
    UPD_ID_MuteStatus = 0xc0000009,
    UPD_ID_ActiveCallDurations = 0xc000000f,
    UPD_ID_OnHoldCallDurations = 0xc0000010,
    UPD_ID_InstIDOfDevice = 0xc0000011,
    UPD_ID_PhoneStatus = 0xc0000012,
    UPD_ID_AvailableInstIDs = 0xc0000013,
    UPD_ID_SerialNumber = 0xc0000014,
    UPD_ID_SimCardReaderInfo = 0xc0000015,
    UPD_ID_CallWaitingServiceStatus = 0xc0000017,
    UPD_ID_CLIRStatus = 0xc0000018,
    UPD_ID_SendDTMFInProgress = 0xc0000019,
    UPD_ID_VoiceMailboxNumber = 0xc000001a,
    UPD_ID_CallForwardStatus = 0xc000001b,
    UPD_ID_CallBarringStatus = 0xc000001c,
    UPD_ID_CLIR = 0xc000001d,
    UPD_ID_BatteryLevel = 0xc000001e,
    UPD_ID_IMEI = 0xc000001f,
    UPD_ID_IMSI = 0xc0000020,
    UPD_ID_SIMID = 0xc0000021,
};

class CTelIdList {
public:
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

struct STelSerialNumber {
    CHBString m_number;
    int m_type;
};

struct STelCallWaitingServiceStatus {
    int m_voiceCalls;
    int m_dataCalls;
    int m_faxCalls;
};

struct STelCLIRStatus {
    int m_outgoingCall;
    int m_status;
};

struct STelCallForwardStatus {
    int m_mode;
    int m_reason;
    int m_callType;
    CHBString m_phoneNumber;
    short m_noReplyTime;
    int m_active;
};

struct STelCallBarringStatus {
    int m_mode;
    int m_callType;
    int m_type;
    int m_active;
};

class CBTelephonyProxy {
public:
    const CTelIdList &availableInstIDs() const { return m_availableInstIDs; }
    const unsigned char &instIDOfDevice() const { return m_instIDOfDevice; }
    const int &activationStatus() const { return m_activationStatus; }
    const int &phoneStatus() const { return m_phoneStatus; }
    const int &powerStatus() const { return m_powerStatus; }
    const int &lockStatus() const { return m_lockStatus; }
    const int &registerStatus() const { return m_registerStatus; }
    const int &lineStatus() const { return m_lineStatus; }
    const unsigned short &signalQuality() const { return m_signalQuality; }
    const CHBString &networkProvider() const { return m_networkProvider; }
    const int &handsFreeStatus() const { return m_handsFreeStatus; }
    const int &muteStatus() const { return m_muteStatus; }
    const int &mpCallStatus() const { return m_mpCallStatus; }
    const CTelIdList &activeCallDurations() const { return m_activeCallDurations; }
    const CTelIdList &onHoldCallDurations() const { return m_onHoldCallDurations; }
    const CTelIdList &simCardReaderInfo() const { return m_simCardReaderInfo; }
    const int &clir() const { return m_clir; }
    const int &sendDTMFInProgress() const { return m_sendDTMFInProgress; }
    const CHBString &voiceMailboxNumber() const { return m_voiceMailboxNumber; }
    const unsigned char &batteryLevel() const { return m_batteryLevel; }
    const CHBString &imei() const { return m_imei; }
    const CHBString &imsi() const { return m_imsi; }
    const CHBString &simId() const { return m_simId; }
    const int &phoneEnableResult() const { return m_phoneEnableResult; }
    const int &acceptCallResult() const { return m_acceptCallResult; }
    const int &sendDTMFResult() const { return m_sendDTMFResult; }
    const STelSerialNumber &serialNumber() const { return m_serialNumber; }
    const STelCallWaitingServiceStatus &callWaitingServiceStatus() const { return m_callWaitingServiceStatus; }
    const STelCLIRStatus &clirStatus() const { return m_clirStatus; }
    const STelCallForwardStatus &callForwardStatus() const { return m_callForwardStatus; }
    const STelCallBarringStatus &callBarringStatus() const { return m_callBarringStatus; }

private:
    char m_pad0[100];
    CTelIdList m_availableInstIDs;
    unsigned char m_instIDOfDevice;
    int m_activationStatus;
    int m_phoneStatus;
    int m_powerStatus;
    int m_lockStatus;
    int m_registerStatus;
    int m_lineStatus;
    unsigned short m_signalQuality;
    CHBString m_networkProvider;
    int m_handsFreeStatus;
    int m_muteStatus;
    int m_mpCallStatus;
    char m_pad164[264];
    CTelIdList m_activeCallDurations;
    CTelIdList m_onHoldCallDurations;
    STelSerialNumber m_serialNumber;
    CTelIdList m_simCardReaderInfo;
    STelCallWaitingServiceStatus m_callWaitingServiceStatus;
    int m_clir;
    STelCLIRStatus m_clirStatus;
    int m_sendDTMFInProgress;
    CHBString m_voiceMailboxNumber;
    STelCallForwardStatus m_callForwardStatus;
    STelCallBarringStatus m_callBarringStatus;
    unsigned char m_batteryLevel;
    CHBString m_imei;
    CHBString m_imsi;
    CHBString m_simId;

public:
    int m_states[34];

private:
    char m_pad708[80];
    int m_phoneEnableResult;
    char m_pad792[12];
    int m_acceptCallResult;
    char m_pad808[28];
    int m_sendDTMFResult;
};

struct CBTelephonyEvent {
    int m_0[5];
    CBTelephonyProxy *m_proxy;
    int m_type;
    unsigned m_id;
};

class CBTelephonyNotificationConsumer {
public:
    void processEvent(const CBTelephonyEvent &event) __asm__("FUN_08422050");
};

void CBTelephonyNotificationConsumer::processEvent(const CBTelephonyEvent &event)
{
    CHBTrace trace(&traceTelephonyCallbacks);
    int type = event.m_type;
    unsigned id = event.m_id;
    CBTelephonyProxy *proxy = event.m_proxy;
    switch (type) {
    case EVENT_RESULT_OK:
        switch (id) {
        case UPD_ID_responseSendDTMF:
            trace.info(msgResponseSendDTMF, resultName(proxy->sendDTMFResult()));
            break;
        case UPD_ID_responsePhoneEnable:
            trace.info(msgResponsePhoneEnable, resultName(proxy->phoneEnableResult()));
            break;
        case UPD_ID_responseAcceptCall:
            trace.info(msgResponseAcceptCall, resultName(proxy->acceptCallResult()));
            break;
        default:
            trace.info(msgResultOk, id);
            break;
        }
        break;
    case EVENT_RESULT_DATA:
    case EVENT_RESULT_DATA_CHANGED:
        switch (id) {
        case UPD_ID_ActivationStatus: {
            const int &activationStatus = proxy->activationStatus();
            trace.info(msgActivationStatus, attributeStateName(proxy->m_states[0]), activationStatus);
            break;
        }
        case UPD_ID_PowerStatus: {
            const int &powerStatus = proxy->powerStatus();
            trace.info(msgPowerStatus, attributeStateName(proxy->m_states[1]), powerStatus);
            break;
        }
        case UPD_ID_LockStatus: {
            const int &lockStatus = proxy->lockStatus();
            trace.info(msgLockStatus, attributeStateName(proxy->m_states[2]), lockStatus);
            break;
        }
        case UPD_ID_RegisterStatus: {
            const int &registerStatus = proxy->registerStatus();
            trace.info(msgRegisterStatus, attributeStateName(proxy->m_states[3]), registerStatus);
            break;
        }
        case UPD_ID_MPCallStatus: {
            const int &mpCallStatus = proxy->mpCallStatus();
            trace.info(msgMPCallStatus, attributeStateName(proxy->m_states[4]), mpCallStatus);
            break;
        }
        case UPD_ID_LineStatus: {
            const int &lineStatus = proxy->lineStatus();
            trace.info(msgLineStatus, attributeStateName(proxy->m_states[5]), lineStatus);
            break;
        }
        case UPD_ID_SignalQuality: {
            const unsigned short &signalQuality = proxy->signalQuality();
            trace.info(msgSignalQuality, attributeStateName(proxy->m_states[6]), signalQuality);
            break;
        }
        case UPD_ID_NetworkProvider: {
            const char *networkProvider = proxy->networkProvider().c_str();
            trace.info(msgNetworkProvider, attributeStateName(proxy->m_states[7]), networkProvider);
            break;
        }
        case UPD_ID_HandsFreeStatus: {
            const int &handsFreeStatus = proxy->handsFreeStatus();
            trace.info(msgHandsFreeStatus, attributeStateName(proxy->m_states[8]), handsFreeStatus);
            break;
        }
        case UPD_ID_MuteStatus: {
            const int &muteStatus = proxy->muteStatus();
            trace.info(msgMuteStatus, attributeStateName(proxy->m_states[9]), muteStatus);
            break;
        }
        case UPD_ID_ActiveCallDurations: {
            int activeCallDurationsCount = proxy->activeCallDurations().count();
            trace.info(msgActiveCallDurations, attributeStateName(proxy->m_states[15]), activeCallDurationsCount);
            break;
        }
        case UPD_ID_OnHoldCallDurations: {
            int onHoldCallDurationsCount = proxy->onHoldCallDurations().count();
            trace.info(msgOnHoldCallDurations, attributeStateName(proxy->m_states[16]), onHoldCallDurationsCount);
            break;
        }
        case UPD_ID_InstIDOfDevice: {
            const unsigned char &instIDOfDevice = proxy->instIDOfDevice();
            trace.info(msgInstIDOfDevice, attributeStateName(proxy->m_states[17]), instIDOfDevice);
            break;
        }
        case UPD_ID_PhoneStatus: {
            const int &phoneStatus = proxy->phoneStatus();
            trace.info(msgPhoneStatus, attributeStateName(proxy->m_states[18]), phoneStatus);
            break;
        }
        case UPD_ID_AvailableInstIDs: {
            int availableInstIDsCount = proxy->availableInstIDs().count();
            trace.info(msgAvailableInstIDs, attributeStateName(proxy->m_states[19]), availableInstIDsCount);
            break;
        }
        case UPD_ID_SerialNumber: {
            const STelSerialNumber &serialNumber = proxy->serialNumber();
            const char *number = serialNumber.m_number.c_str();
            trace.info(msgSerialNumber, attributeStateName(proxy->m_states[20]), number, serialNumber.m_type);
            break;
        }
        case UPD_ID_SimCardReaderInfo: {
            int simCardReaderInfoCount = proxy->simCardReaderInfo().count();
            trace.info(msgSimCardReaderInfo, attributeStateName(proxy->m_states[21]), simCardReaderInfoCount);
            break;
        }
        case UPD_ID_CallWaitingServiceStatus: {
            const STelCallWaitingServiceStatus &status = proxy->callWaitingServiceStatus();
            trace.info(msgCallWaitingServiceStatus, attributeStateName(proxy->m_states[23]), status.m_voiceCalls, status.m_dataCalls, status.m_faxCalls);
            break;
        }
        case UPD_ID_CLIRStatus: {
            const STelCLIRStatus &status = proxy->clirStatus();
            trace.info(msgCLIRStatus, attributeStateName(proxy->m_states[24]), status.m_outgoingCall, status.m_status);
            break;
        }
        case UPD_ID_SendDTMFInProgress: {
            const int &sendDTMFInProgress = proxy->sendDTMFInProgress();
            trace.info(msgSendDTMFInProgress, attributeStateName(proxy->m_states[25]), sendDTMFInProgress);
            break;
        }
        case UPD_ID_VoiceMailboxNumber: {
            const char *voiceMailboxNumber = proxy->voiceMailboxNumber().c_str();
            trace.info(msgVoiceMailboxNumber, attributeStateName(proxy->m_states[26]), voiceMailboxNumber);
            break;
        }
        case UPD_ID_CallForwardStatus: {
            const STelCallForwardStatus &status = proxy->callForwardStatus();
            const char *phoneNumber = status.m_phoneNumber.c_str();
            trace.info(msgCallForwardStatus, attributeStateName(proxy->m_states[27]), status.m_mode, status.m_reason, status.m_callType, phoneNumber, status.m_noReplyTime, status.m_active);
            break;
        }
        case UPD_ID_CallBarringStatus: {
            const STelCallBarringStatus &status = proxy->callBarringStatus();
            trace.info(msgCallBarringStatus, attributeStateName(proxy->m_states[28]), status.m_mode, status.m_callType, status.m_type, status.m_active);
            break;
        }
        case UPD_ID_CLIR: {
            const int &clir = proxy->clir();
            trace.info(msgCLIR, attributeStateName(proxy->m_states[29]), clir);
            break;
        }
        case UPD_ID_BatteryLevel: {
            const unsigned char &batteryLevel = proxy->batteryLevel();
            trace.info(msgBatteryLevel, attributeStateName(proxy->m_states[30]), batteryLevel);
            break;
        }
        case UPD_ID_IMEI: {
            const char *imei = proxy->imei().c_str();
            trace.info(msgIMEI, attributeStateName(proxy->m_states[31]), imei);
            break;
        }
        case UPD_ID_IMSI: {
            const char *imsi = proxy->imsi().c_str();
            trace.info(msgIMSI, attributeStateName(proxy->m_states[32]), imsi);
            break;
        }
        case UPD_ID_SIMID: {
            const char *simId = proxy->simId().c_str();
            trace.info(msgSIMID, attributeStateName(proxy->m_states[33]), simId);
            break;
        }
        case 0xc000000a:
        case 0xc000000b:
        case 0xc000000c:
        case 0xc000000d:
        case 0xc000000e:
        case 0xc0000016:
            break;
        default:
            trace.info(msgUnknownAttribute, id);
            break;
        }
        break;
    default:
        trace.info(msgUnknownType, type, id);
        break;
    }
}
