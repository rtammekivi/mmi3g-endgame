/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN13CTelErrorDataD1Ev=0x0807d524 _ZN14CPBTPhoneEventC1Ei=0x0840a574 _ZN14CPBTPhoneEventD1Ev=0x0840a5a4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#pragma interface
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

extern const CHBTraceInfo traceTelLogDev __asm__("d_09cdb49c");
extern const char fileNameTelLogDev[] __asm__("s_09507fe0");
extern const char msgUnexpectedEnum[] __asm__("s_09507ff8");
extern const char nameInvalidFunction[] __asm__("s_09508010");
extern const char msgReasonError[] __asm__("s_0950801c");
extern const char msgReasonErrorAck[] __asm__("s_09508060");
extern const char msgReasonInterface[] __asm__("s_095080c0");
extern const char msgReasonMethodTimeout[] __asm__("s_095080e4");
extern const char msgReasonNotificationTimeout[] __asm__("s_09508148");
extern const char msgReasonStatusTimeout[] __asm__("s_095081b4");
extern const char msgMostNotAvailable[] __asm__("s_09508218");
extern const char msgReasonInstsChange[] __asm__("s_09508244");
extern const char msgReasonErrorInternal[] __asm__("s_0950827c");
extern const char msgUnknownReason[] __asm__("s_095082a4");
extern const char msgTriggers[] __asm__("s_095082f0");
extern const char msgLockStateNoLock[] __asm__("s_09508328");
extern const char msgLockStateLocked[] __asm__("s_09508370");
extern const char msgLockStateUnknown[] __asm__("s_095083b8");
extern const char msgUnknownStatus[] __asm__("s_09508400");
extern const char msgSuccessful[] __asm__("s_09508454");
extern const char msgUnhandledResult[] __asm__("s_0950847c");
extern const char msgUnknownResult[] __asm__("s_095084b8");
extern const char msgPhoneEnableError[] __asm__("s_0950850c");
extern const char msgChangeCodeError[] __asm__("s_09508544");
extern const char msgDialNumberError[] __asm__("s_0950857c");
extern const char msgHangupCallError[] __asm__("s_095085b4");
extern const char msgAcceptCallError[] __asm__("s_095085ec");
extern const char msgCallHoldError[] __asm__("s_09508624");
extern const char msgResumeCallError[] __asm__("s_09508658");
extern const char msgCallForwardError[] __asm__("s_09508690");
extern const char msgCallBarringError[] __asm__("s_095086c8");
extern const char msgCallDeflectionError[] __asm__("s_09508700");
extern const char msgVoiceMailboxConnectError[] __asm__("s_0950873c");
extern const char msgSendDTMFError[] __asm__("s_0950877c");
extern const char msgMPReleaseActiveCallAcceptHeldCallError[] __asm__("s_095087b0");
extern const char msgMPReleaseActiveCallAcceptWaitingCallError[] __asm__("s_095087fc");
extern const char msgMPSwapError[] __asm__("s_0950884c");
extern const char msgMPRejectError[] __asm__("s_09508880");
extern const char msgMPCallHoldAcceptWaitingCallError[] __asm__("s_095088b4");
extern const char msgMPReleaseAllCallsExceptWaitingCallError[] __asm__("s_095088fc");
extern const char msgMPReleaseAllCallsAcceptWaitingCallError[] __asm__("s_0950894c");
extern const char msgCCSplitError[] __asm__("s_0950899c");
extern const char msgCCJoinError[] __asm__("s_095089d0");
extern const char msgCLIRError[] __asm__("s_09508a04");
extern const char msgLockStateError[] __asm__("s_09508a34");
extern const char msgCallStateError[] __asm__("s_09508a74");
extern const char msgCallDurationError[] __asm__("s_09508ab4");
extern const char msgCallInfoError[] __asm__("s_09508af8");
extern const char msgNetworkOperatorsError[] __asm__("s_09508b38");
extern const char msgSignalQualityError[] __asm__("s_09508b80");
extern const char msgLineStateError[] __asm__("s_09508bc4");
extern const char msgRegisterStateError[] __asm__("s_09508c04");
extern const char msgHandsFreeOnOffError[] __asm__("s_09508c48");
extern const char msgCCConferenceCallError[] __asm__("s_09508c8c");
extern const char msgMuteError[] __asm__("s_09508cd4");
extern const char msgSerialNumberError[] __asm__("s_09508d10");
extern const char msgSimCardReaderInfoError[] __asm__("s_09508d54");
extern const char msgCallWaitingServiceStateError[] __asm__("s_09508d9c");
extern const char msgCallForwardStateError[] __asm__("s_09508dec");
extern const char msgCallBarringStateError[] __asm__("s_09508e34");
extern const char msgCLIRStateError[] __asm__("s_09508e7c");
extern const char msgPowerSupplyError[] __asm__("s_09508ebc");
extern const CHBTraceInfo tracePhoneLogDev __asm__("d_09cdb490");
extern const CHBString *const phoneFBlockName __asm__("d_09cdb488");
extern const char msgInvalidPhone[] __asm__("s_095077f0");
extern const char msgFBlockNameError[] __asm__("s_09507818");
extern const char msgSupportedFeaturesError[] __asm__("s_0950784c");
extern const char msgSpeedDiallingError[] __asm__("s_09507888");
extern const char msgUnknownError[] __asm__("s_09508f00");
extern const char telSourceInfo[] __asm__("s_095079cc");
extern const char telAllocate[] __asm__("s_095079d8");
extern const char telDeAllocate[] __asm__("s_095079c0");
extern const char telSourceActivity[] __asm__("s_095079e4");
extern const char telSourceName[] __asm__("s_095079f4");
extern const char telSourceConnect[] __asm__("s_095079b0");
extern const char telSourceDisConnect[] __asm__("s_09507a0c");
extern const char telSourceRouting[] __asm__("s_09507a20");
extern const char telSinkInfo[] __asm__("s_09507a00");
extern const char telConnect[] __asm__("s_09507a30");
extern const char telDisConnect[] __asm__("s_09507a38");
extern const char telMute[] __asm__("s_095079a8");
extern const char telSinkName[] __asm__("s_09507a60");
extern const char telConnectTo[] __asm__("s_09507a6c");
extern const char telSyncDataInfo[] __asm__("s_09507a50");
extern const char telSinkRouting[] __asm__("s_09507a78");
extern const char telPhoneEnable[] __asm__("s_09507a84");
extern const char telChangeCode[] __asm__("s_09507a44");
extern const char telLockState[] __asm__("s_09507a9c");
extern const char telDialNumber[] __asm__("s_09507aa8");
extern const char telHangupCall[] __asm__("s_09507a90");
extern const char telCurrentNumber[] __asm__("s_09507fc8");
extern const char telCallState[] __asm__("s_09507ab4");
extern const char telCallDuration[] __asm__("s_09507ac0");
extern const char telAcceptCall[] __asm__("s_0950799c");
extern const char telCallInfo[] __asm__("s_09507afc");
extern const char telCallHold[] __asm__("s_09507b08");
extern const char telResumeCall[] __asm__("s_09507af0");
extern const char telCallForward[] __asm__("s_09507b14");
extern const char telCallDeflection[] __asm__("s_09507b20");
extern const char telCallBarring[] __asm__("s_09507ae4");
extern const char telFollowUpTime[] __asm__("s_09507b38");
extern const char telRestoreFactorySettings[] __asm__("s_09507b48");
extern const char telCLIR[] __asm__("s_09507b30");
extern const char telCLIP[] __asm__("s_09507b68");
extern const char telCOLP[] __asm__("s_09507b60");
extern const char telNetworkOperatorSelection[] __asm__("s_09507b70");
extern const char telNetworkOperators[] __asm__("s_09507ad0");
extern const char telHomeNetwork[] __asm__("s_09507bac");
extern const char telSignalQuality[] __asm__("s_09507bb8");
extern const char telSerialNumber[] __asm__("s_09507b9c");
extern const char telMobileStandard[] __asm__("s_09507bc8");
extern const char telLineState[] __asm__("s_09507bd8");
extern const char telRegisterState[] __asm__("s_09507b8c");
extern const char telPressedKey[] __asm__("s_09507bf8");
extern const char telVoiceMailboxNumber[] __asm__("s_09507c04");
extern const char telVoiceMailboxConnect[] __asm__("s_09507be4");
extern const char telSendDTMF[] __asm__("s_09507c28");
extern const char telHandsFreeOnOff[] __asm__("s_09507c18");
extern const char telSimCardReaderInfo[] __asm__("s_09507c34");
extern const char telPowerSupply[] __asm__("s_09507990");
extern const char telPhoneDate[] __asm__("s_09507c9c");
extern const char telPhoneTime[] __asm__("s_09507ca8");
extern const char telSMSShowList[] __asm__("s_09507c90");
extern const char telSMSShowDetails[] __asm__("s_09507cb4");
extern const char telSMSSend[] __asm__("s_09507cc4");
extern const char telSMSSendFromStorage[] __asm__("s_09507c7c");
extern const char telSMSStore[] __asm__("s_09507cd8");
extern const char telSMSNew[] __asm__("s_09507ce4");
extern const char telSMSAttrib[] __asm__("s_09507ccc");
extern const char telSMSDelete[] __asm__("s_09507cec");
extern const char telSMSCBClear[] __asm__("s_09507cf8");
extern const char telSMSCBReceive[] __asm__("s_09507c6c");
extern const char telSMSCBSettings[] __asm__("s_09507d28");
extern const char telSMSStorages[] __asm__("s_09507d38");
extern const char telSMSStorageSelect[] __asm__("s_09507d14");
extern const char telSMSBinaryShowList[] __asm__("s_09507d44");
extern const char telSMSBinaryShowDetails[] __asm__("s_09507d58");
extern const char telSMSBinarySend[] __asm__("s_09507d04");
extern const char telMPMultiPartyCall[] __asm__("s_09507d98");
extern const char telMPReleaseActiveCallAcceptHeldCall[] __asm__("s_09507dac");
extern const char telMPReleaseActiveCallAcceptWaitingCall[] __asm__("s_09507d70");
extern const char telMPSwap[] __asm__("s_09507fd8");
extern const char telMPCallHoldAcceptWaitingCall[] __asm__("s_09507dd0");
extern const char telMPReleaseAllCallsExceptWaitingCall[] __asm__("s_09507dec");
extern const char telMPReleaseAllCallsAcceptWaitingCall[] __asm__("s_09507c48");
extern const char telMPExplicitCallTransfer[] __asm__("s_09507e38");
extern const char telCCConferenceCall[] __asm__("s_09507e50");
extern const char telCCSplit[] __asm__("s_09507e30");
extern const char telCCJoin[] __asm__("s_09507e64");
extern const char telWaitingCallAlert[] __asm__("s_09507e6c");
extern const char telOpenDataConnection[] __asm__("s_09507e1c");
extern const char telEndDataConnection[] __asm__("s_09507e94");
extern const char telAcceptDataConnection[] __asm__("s_09507ea8");
extern const char telDataCapabilities[] __asm__("s_09507e80");
extern const char telConnectionStatus[] __asm__("s_09507ed8");
extern const char telDataSpeedCapabilities[] __asm__("s_09507ec0");
extern const char telPowerStatus[] __asm__("s_09507eec");
extern const char telPhoneStatus[] __asm__("s_09507e10");
extern const char telSwitchPowerStatus[] __asm__("s_09507f1c");
extern const char telSpeedDialling[] __asm__("s_09507f30");
extern const char telSMSChanged[] __asm__("s_09507f10");
extern const char telSupportedFeatures[] __asm__("s_09507f40");
extern const char telCallForwardState[] __asm__("s_09507f54");
extern const char telCallWaitingServiceState[] __asm__("s_09507ef8");
extern const char telCallWaitingService[] __asm__("s_09507f74");
extern const char telCallBarringState[] __asm__("s_09507f88");
extern const char telCLIRState[] __asm__("s_09507f68");
extern const char telMPReject[] __asm__("s_09507fb0");
extern const char telCodeRetryCounter[] __asm__("s_09507f9c");
extern const char telFBlockName[] __asm__("s_09507fbc");

enum TelephonyFunctionId {
    TEL_SourceInfo = 0x100,
    TEL_Allocate = 0x101,
    TEL_DeAllocate = 0x102,
    TEL_SourceActivity = 0x103,
    TEL_SourceName = 0x104,
    TEL_SourceConnect = 0x105,
    TEL_SourceDisConnect = 0x106,
    TEL_SourceRouting = 0x107,
    TEL_SinkInfo = 0x110,
    TEL_Connect = 0x111,
    TEL_DisConnect = 0x112,
    TEL_Mute = 0x113,
    TEL_SinkName = 0x114,
    TEL_ConnectTo = 0x115,
    TEL_SyncDataInfo = 0x116,
    TEL_SinkRouting = 0x117,
    TEL_PhoneEnable = 0x200,
    TEL_ChangeCode = 0x201,
    TEL_LockState = 0x202,
    TEL_DialNumber = 0x250,
    TEL_HangupCall = 0x251,
    TEL_CurrentNumber = 0x252,
    TEL_CallState = 0x253,
    TEL_CallDuration = 0x254,
    TEL_AcceptCall = 0x255,
    TEL_CallInfo = 0x25a,
    TEL_CallHold = 0x260,
    TEL_ResumeCall = 0x261,
    TEL_CallForward = 0x262,
    TEL_CallDeflection = 0x263,
    TEL_CallBarring = 0x264,
    TEL_FollowUpTime = 0x400,
    TEL_RestoreFactorySettings = 0x401,
    TEL_CLIR = 0x402,
    TEL_CLIP = 0x403,
    TEL_COLP = 0x404,
    TEL_NetworkOperatorSelection = 0x420,
    TEL_NetworkOperators = 0x421,
    TEL_HomeNetwork = 0x422,
    TEL_SignalQuality = 0x423,
    TEL_SerialNumber = 0x424,
    TEL_MobileStandard = 0x425,
    TEL_LineState = 0x426,
    TEL_RegisterState = 0x427,
    TEL_PressedKey = 0x428,
    TEL_VoiceMailboxNumber = 0x441,
    TEL_VoiceMailboxConnect = 0x442,
    TEL_SendDTMF = 0x443,
    TEL_HandsFreeOnOff = 0x446,
    TEL_SimCardReaderInfo = 0x462,
    TEL_PowerSupply = 0x466,
    TEL_PhoneDate = 0x490,
    TEL_PhoneTime = 0x491,
    TEL_SMSShowList = 0x500,
    TEL_SMSShowDetails = 0x501,
    TEL_SMSSend = 0x502,
    TEL_SMSSendFromStorage = 0x503,
    TEL_SMSStore = 0x504,
    TEL_SMSNew = 0x505,
    TEL_SMSAttrib = 0x506,
    TEL_SMSDelete = 0x507,
    TEL_SMSCBClear = 0x510,
    TEL_SMSCBReceive = 0x511,
    TEL_SMSCBSettings = 0x512,
    TEL_SMSStorages = 0x513,
    TEL_SMSStorageSelect = 0x514,
    TEL_SMSBinaryShowList = 0x520,
    TEL_SMSBinaryShowDetails = 0x521,
    TEL_SMSBinarySend = 0x522,
    TEL_MPMultiPartyCall = 0x550,
    TEL_MPReleaseActiveCallAcceptHeldCall = 0x551,
    TEL_MPReleaseActiveCallAcceptWaitingCall = 0x552,
    TEL_MPSwap = 0x553,
    TEL_MPCallHoldAcceptWaitingCall = 0x554,
    TEL_MPReleaseAllCallsExceptWaitingCall = 0x555,
    TEL_MPReleaseAllCallsAcceptWaitingCall = 0x556,
    TEL_MPExplicitCallTransfer = 0x557,
    TEL_CCConferenceCall = 0x558,
    TEL_CCSplit = 0x559,
    TEL_CCJoin = 0x55a,
    TEL_WaitingCallAlert = 0x560,
    TEL_OpenDataConnection = 0x600,
    TEL_EndDataConnection = 0x601,
    TEL_AcceptDataConnection = 0x602,
    TEL_DataCapabilities = 0x603,
    TEL_ConnectionStatus = 0x604,
    TEL_DataSpeedCapabilities = 0x605,
    TEL_PowerStatus = 0xc00,
    TEL_PhoneStatus = 0xc01,
    TEL_SwitchPowerStatus = 0xc02,
    TEL_SpeedDialling = 0xc08,
    TEL_SMSChanged = 0xc11,
    TEL_SupportedFeatures = 0xc20,
    TEL_CallForwardState = 0xc4f,
    TEL_CallWaitingServiceState = 0xc50,
    TEL_CallWaitingService = 0xc51,
    TEL_CallBarringState = 0xc52,
    TEL_CLIRState = 0xc54,
    TEL_MPReject = 0xc55,
    TEL_CodeRetryCounter = 0xc5d,
    TEL_FBlockName = 0xf00
};

struct CTelLogDevEvent {
    int m_0[5];
    unsigned m_reason;
    unsigned short m_fblockKey;
    unsigned short m_functionId;
};

struct CTelLockStateProperty {
    int getState() const __asm__("FUN_0809d03c");

    int m_0[4];
};

struct CTelFBlockNameData {
    const CHBString &getName() const { return m_name.getText(); }

    char m_0[424];
    struct {
        const CHBString &getText() const __asm__("FUN_08c57118");
    } m_name;
};

CTelFBlockNameData *getFBlockNameData(void *device) __asm__("FUN_0850a1b4");

struct CTelLogDevData {
    char m_0[424];
    CTelLockStateProperty m_lockState;
};

CTelLogDevData *getLockStateData(void *device) __asm__("FUN_08509df4");

class CTelErrorData {
public:
    virtual ~CTelErrorData();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual int read(unsigned char *data, int length) const;

    int m_4[5];
};

struct CTelMethodProperty {
    int code() const __asm__("FUN_080b40c0");
    unsigned char getErrorCode() const { return code(); }
    CTelErrorData getErrorData() const __asm__("FUN_08409f90");
};

struct CTelStatusProperty {
    int getErrorCode() const __asm__("FUN_080b40c0");
    CTelErrorData getErrorData() const __asm__("FUN_08409f6c");
};

CTelMethodProperty *getPhoneEnableProperty(void *device) __asm__("FUN_08509dcc");
CTelMethodProperty *getChangeCodeProperty(void *device) __asm__("FUN_08509de0");
CTelMethodProperty *getDialNumberProperty(void *device) __asm__("FUN_08509e08");
CTelMethodProperty *getHangupCallProperty(void *device) __asm__("FUN_08509e1c");
CTelMethodProperty *getAcceptCallProperty(void *device) __asm__("FUN_08509e58");
CTelMethodProperty *getCallHoldProperty(void *device) __asm__("FUN_08509e80");
CTelMethodProperty *getResumeCallProperty(void *device) __asm__("FUN_08509e94");
CTelMethodProperty *getCallForwardProperty(void *device) __asm__("FUN_08509ea8");
CTelMethodProperty *getCallBarringProperty(void *device) __asm__("FUN_08509ed0");
CTelMethodProperty *getCallDeflectionProperty(void *device) __asm__("FUN_08509ebc");
CTelMethodProperty *getVoiceMailboxConnectProperty(void *device) __asm__("FUN_08509f70");
CTelMethodProperty *getSendDTMFProperty(void *device) __asm__("FUN_08509f84");
CTelMethodProperty *getMPReleaseActiveCallAcceptHeldCallProperty(void *device) __asm__("FUN_08509fd4");
CTelMethodProperty *getMPReleaseActiveCallAcceptWaitingCallProperty(void *device) __asm__("FUN_08509fec");
CTelMethodProperty *getMPSwapProperty(void *device) __asm__("FUN_0850a004");
CTelMethodProperty *getMPRejectProperty(void *device) __asm__("FUN_0850a184");
CTelMethodProperty *getMPCallHoldAcceptWaitingCallProperty(void *device) __asm__("FUN_0850a01c");
CTelMethodProperty *getMPReleaseAllCallsExceptWaitingCallProperty(void *device) __asm__("FUN_0850a034");
CTelMethodProperty *getMPReleaseAllCallsAcceptWaitingCallProperty(void *device) __asm__("FUN_0850a04c");
CTelMethodProperty *getCCSplitProperty(void *device) __asm__("FUN_0850a07c");
CTelMethodProperty *getCCJoinProperty(void *device) __asm__("FUN_0850a094");
CTelMethodProperty *getCLIRProperty(void *device) __asm__("FUN_08509ee4");
CTelMethodProperty *getCallWaitingServiceProperty(void *device) __asm__("FUN_0850a13c");
CTelStatusProperty *getLockStateProperty(void *device) __asm__("FUN_08509df4");
CTelStatusProperty *getCallStateProperty(void *device) __asm__("FUN_08509e30");
CTelStatusProperty *getCallDurationProperty(void *device) __asm__("FUN_08509e44");
CTelStatusProperty *getCallInfoProperty(void *device) __asm__("FUN_08509e6c");
CTelStatusProperty *getNetworkOperatorsProperty(void *device) __asm__("FUN_08509ef8");
CTelStatusProperty *getSignalQualityProperty(void *device) __asm__("FUN_08509f0c");
CTelStatusProperty *getLineStateProperty(void *device) __asm__("FUN_08509f34");
CTelStatusProperty *getRegisterStateProperty(void *device) __asm__("FUN_08509f48");
CTelStatusProperty *getHandsFreeOnOffProperty(void *device) __asm__("FUN_08509f98");
CTelStatusProperty *getCCConferenceCallProperty(void *device) __asm__("FUN_0850a064");
CTelStatusProperty *getMuteProperty(void *device) __asm__("FUN_08509db8");
CTelStatusProperty *getSerialNumberProperty(void *device) __asm__("FUN_08509f20");
CTelStatusProperty *getSimCardReaderInfoProperty(void *device) __asm__("FUN_08509fac");
CTelStatusProperty *getCallWaitingServiceStateProperty(void *device) __asm__("FUN_0850a124");
CTelStatusProperty *getCallForwardStateProperty(void *device) __asm__("FUN_0850a10c");
CTelStatusProperty *getCallBarringStateProperty(void *device) __asm__("FUN_0850a154");
CTelStatusProperty *getCLIRStateProperty(void *device) __asm__("FUN_0850a16c");
CTelStatusProperty *getPowerSupplyProperty(void *device) __asm__("FUN_08509fc0");
CTelStatusProperty *getFBlockNameProperty(void *device) __asm__("FUN_0850a1b4");
CTelStatusProperty *getSupportedFeaturesProperty(void *device) __asm__("FUN_0850a0f4");
CTelMethodProperty *getSpeedDiallingProperty(void *device) __asm__("FUN_0850a0dc");
CHBString telErrorText(int error) __asm__("FUN_08f7dc20");

class CPBTPhoneEvent {
public:
    enum Type {
        FBlockName = 1,
        SupportedFeatures = 2
    };

    CPBTPhoneEvent(int type);
    ~CPBTPhoneEvent();

    int m_0;
    int m_classId;
    int m_type;
};

class CTelLogDevFSM {
public:
    void onStartupEvent(const CPBTPhoneEvent &event) __asm__("FUN_08420028");
    void onPhoneAttached() __asm__("FUN_08421124");
    void onPhoneDetached() __asm__("FUN_08421308");
    void onPowerOn() __asm__("FUN_08420ddc");
    void onValidPhone() __asm__("FUN_0842162c");
    void onInvalidPhone() __asm__("FUN_084214ec");
    void onSpeedDiallingResult(const int &error) __asm__("FUN_0841c024");
    void onLockStateNoLock() __asm__("FUN_08420348");
    void onLockStateLocked() __asm__("FUN_0842051c");
    void onLockStateUnknown() __asm__("FUN_08420174");
    void onAvailable() __asm__("FUN_08421930");
    void onMostNotAvailable() __asm__("FUN_0842178c");
    void onInstancesChange() __asm__("FUN_0841c2b4");
    void onCallStateStatus() __asm__("FUN_0841d7d0");
    void onCallDurationStatus() __asm__("FUN_0841d404");
    void onCallInfoStatus() __asm__("FUN_0841d548");
    void onNetworkOperatorsStatus() __asm__("FUN_0841cff0");
    void onSignalQualityStatus() __asm__("FUN_0841ceac");
    void onLineStateStatus() __asm__("FUN_0841cd68");
    void onRegisterStateStatus() __asm__("FUN_0841cc24");
    void onVoiceMailboxNumberStatus() __asm__("FUN_0841c578");
    void onHandsFreeOnOffStatus() __asm__("FUN_0841cae0");
    void onCCConferenceCallStatus() __asm__("FUN_0841d68c");
    void onMuteStatus() __asm__("FUN_0841c99c");
    void onSerialNumberStatus() __asm__("FUN_0841c858");
    void onSimCardReaderInfoStatus() __asm__("FUN_0841c170");
    void onCallWaitingServiceStateStatus() __asm__("FUN_0841bc00");
    void onCallForwardStateStatus() __asm__("FUN_0841b0c4");
    void onCallBarringStateStatus() __asm__("FUN_0841ab0c");
    void onCLIRStateStatus() __asm__("FUN_0841b7ec");
    void onPowerSupplyStatus() __asm__("FUN_0841a87c");
    void onPhoneEnableResult(const int &error) __asm__("FUN_0841f794");
    void onChangeCodeResult(const int &error) __asm__("FUN_0841b500");
    void onDialNumberResult(const int &error) __asm__("FUN_0841f37c");
    void onHangupCallResult(const int &error) __asm__("FUN_0841d134");
    void onAcceptCallResult(const int &error) __asm__("FUN_0841e9d4");
    void onCallHoldResult(const int &error) __asm__("FUN_0841e70c");
    void onResumeCallResult(const int &error) __asm__("FUN_0841e444");
    void onCallForwardResult(const int &error) __asm__("FUN_0841b208");
    void onCallBarringResult(const int &error) __asm__("FUN_0841a9c0");
    void onCallDeflectionResult(const int &error) __asm__("FUN_0841adf4");
    void onVoiceMailboxConnectResult(const int &error) __asm__("FUN_0841c42c");
    void onSendDTMFResult(const int &error) __asm__("FUN_0841d914");
    void onMPReleaseActiveCallAcceptHeldCallResult(const int &error) __asm__("FUN_0841a5b4");
    void onMPSwapResult(const int &error) __asm__("FUN_0841e17c");
    void onCCSplitResult(const int &error) __asm__("FUN_0841dbe4");
    void onCCJoinResult(const int &error) __asm__("FUN_0841deb4");
    void onCLIRResult(const int &error) __asm__("FUN_0841b930");
    void onCallWaitingServiceResult(const int &error) __asm__("FUN_0841bd44");
};

const char *telFunctionName(int functionId) __asm__("FUN_0840a664");

class CTelLogDevListener {
public:
    virtual ~CTelLogDevListener();
    virtual void onEvent(const CTelLogDevEvent &event);
    virtual void onStatus(const CTelLogDevEvent &event) __asm__("FUN_0840af28");
    virtual void onResult(const CTelLogDevEvent &event) __asm__("FUN_0840b278");
    virtual void onError(const CTelLogDevEvent &event) __asm__("FUN_0840b6a4");
    void processEvent(const CTelLogDevEvent &event) __asm__("FUN_0840accc");

protected:
    int decodeError(int code, const CTelErrorData &data) __asm__("FUN_0840b610");

    int m_4[3];
    CTelLogDevFSM *m_fsm;
    void *m_device;
};

class CPBTTelLogDevListener : public CTelLogDevListener {
public:
    virtual void onStatus(const CTelLogDevEvent &event) __asm__("FUN_0840a064");
    virtual void onError(const CTelLogDevEvent &event) __asm__("FUN_0840a260");
};

const char *telFunctionName(int functionId)
{
    switch (functionId) {
    case TEL_SourceInfo:
        return telSourceInfo;
    case TEL_Allocate:
        return telAllocate;
    case TEL_DeAllocate:
        return telDeAllocate;
    case TEL_SourceActivity:
        return telSourceActivity;
    case TEL_SourceName:
        return telSourceName;
    case TEL_SourceConnect:
        return telSourceConnect;
    case TEL_SourceDisConnect:
        return telSourceDisConnect;
    case TEL_SourceRouting:
        return telSourceRouting;
    case TEL_SinkInfo:
        return telSinkInfo;
    case TEL_Connect:
        return telConnect;
    case TEL_DisConnect:
        return telDisConnect;
    case TEL_Mute:
        return telMute;
    case TEL_SinkName:
        return telSinkName;
    case TEL_ConnectTo:
        return telConnectTo;
    case TEL_SyncDataInfo:
        return telSyncDataInfo;
    case TEL_SinkRouting:
        return telSinkRouting;
    case TEL_PhoneEnable:
        return telPhoneEnable;
    case TEL_ChangeCode:
        return telChangeCode;
    case TEL_LockState:
        return telLockState;
    case TEL_DialNumber:
        return telDialNumber;
    case TEL_HangupCall:
        return telHangupCall;
    case TEL_CurrentNumber:
        return telCurrentNumber;
    case TEL_CallState:
        return telCallState;
    case TEL_CallDuration:
        return telCallDuration;
    case TEL_AcceptCall:
        return telAcceptCall;
    case TEL_CallInfo:
        return telCallInfo;
    case TEL_CallHold:
        return telCallHold;
    case TEL_ResumeCall:
        return telResumeCall;
    case TEL_CallForward:
        return telCallForward;
    case TEL_CallDeflection:
        return telCallDeflection;
    case TEL_CallBarring:
        return telCallBarring;
    case TEL_FollowUpTime:
        return telFollowUpTime;
    case TEL_RestoreFactorySettings:
        return telRestoreFactorySettings;
    case TEL_CLIR:
        return telCLIR;
    case TEL_CLIP:
        return telCLIP;
    case TEL_COLP:
        return telCOLP;
    case TEL_NetworkOperatorSelection:
        return telNetworkOperatorSelection;
    case TEL_NetworkOperators:
        return telNetworkOperators;
    case TEL_HomeNetwork:
        return telHomeNetwork;
    case TEL_SignalQuality:
        return telSignalQuality;
    case TEL_SerialNumber:
        return telSerialNumber;
    case TEL_MobileStandard:
        return telMobileStandard;
    case TEL_LineState:
        return telLineState;
    case TEL_RegisterState:
        return telRegisterState;
    case TEL_PressedKey:
        return telPressedKey;
    case TEL_VoiceMailboxNumber:
        return telVoiceMailboxNumber;
    case TEL_VoiceMailboxConnect:
        return telVoiceMailboxConnect;
    case TEL_SendDTMF:
        return telSendDTMF;
    case TEL_HandsFreeOnOff:
        return telHandsFreeOnOff;
    case TEL_SimCardReaderInfo:
        return telSimCardReaderInfo;
    case TEL_PowerSupply:
        return telPowerSupply;
    case TEL_PhoneDate:
        return telPhoneDate;
    case TEL_PhoneTime:
        return telPhoneTime;
    case TEL_SMSShowList:
        return telSMSShowList;
    case TEL_SMSShowDetails:
        return telSMSShowDetails;
    case TEL_SMSSend:
        return telSMSSend;
    case TEL_SMSSendFromStorage:
        return telSMSSendFromStorage;
    case TEL_SMSStore:
        return telSMSStore;
    case TEL_SMSNew:
        return telSMSNew;
    case TEL_SMSAttrib:
        return telSMSAttrib;
    case TEL_SMSDelete:
        return telSMSDelete;
    case TEL_SMSCBClear:
        return telSMSCBClear;
    case TEL_SMSCBReceive:
        return telSMSCBReceive;
    case TEL_SMSCBSettings:
        return telSMSCBSettings;
    case TEL_SMSStorages:
        return telSMSStorages;
    case TEL_SMSStorageSelect:
        return telSMSStorageSelect;
    case TEL_SMSBinaryShowList:
        return telSMSBinaryShowList;
    case TEL_SMSBinaryShowDetails:
        return telSMSBinaryShowDetails;
    case TEL_SMSBinarySend:
        return telSMSBinarySend;
    case TEL_MPMultiPartyCall:
        return telMPMultiPartyCall;
    case TEL_MPReleaseActiveCallAcceptHeldCall:
        return telMPReleaseActiveCallAcceptHeldCall;
    case TEL_MPReleaseActiveCallAcceptWaitingCall:
        return telMPReleaseActiveCallAcceptWaitingCall;
    case TEL_MPSwap:
        return telMPSwap;
    case TEL_MPCallHoldAcceptWaitingCall:
        return telMPCallHoldAcceptWaitingCall;
    case TEL_MPReleaseAllCallsExceptWaitingCall:
        return telMPReleaseAllCallsExceptWaitingCall;
    case TEL_MPReleaseAllCallsAcceptWaitingCall:
        return telMPReleaseAllCallsAcceptWaitingCall;
    case TEL_MPExplicitCallTransfer:
        return telMPExplicitCallTransfer;
    case TEL_CCConferenceCall:
        return telCCConferenceCall;
    case TEL_CCSplit:
        return telCCSplit;
    case TEL_CCJoin:
        return telCCJoin;
    case TEL_WaitingCallAlert:
        return telWaitingCallAlert;
    case TEL_OpenDataConnection:
        return telOpenDataConnection;
    case TEL_EndDataConnection:
        return telEndDataConnection;
    case TEL_AcceptDataConnection:
        return telAcceptDataConnection;
    case TEL_DataCapabilities:
        return telDataCapabilities;
    case TEL_ConnectionStatus:
        return telConnectionStatus;
    case TEL_DataSpeedCapabilities:
        return telDataSpeedCapabilities;
    case TEL_PowerStatus:
        return telPowerStatus;
    case TEL_PhoneStatus:
        return telPhoneStatus;
    case TEL_SwitchPowerStatus:
        return telSwitchPowerStatus;
    case TEL_SpeedDialling:
        return telSpeedDialling;
    case TEL_SMSChanged:
        return telSMSChanged;
    case TEL_SupportedFeatures:
        return telSupportedFeatures;
    case TEL_CallForwardState:
        return telCallForwardState;
    case TEL_CallWaitingServiceState:
        return telCallWaitingServiceState;
    case TEL_CallWaitingService:
        return telCallWaitingService;
    case TEL_CallBarringState:
        return telCallBarringState;
    case TEL_CLIRState:
        return telCLIRState;
    case TEL_MPReject:
        return telMPReject;
    case TEL_CodeRetryCounter:
        return telCodeRetryCounter;
    case TEL_FBlockName:
        return telFBlockName;
    default:
        hbErrorMsg(744, fileNameTelLogDev, msgUnexpectedEnum);
        return nameInvalidFunction;
    }
}

void CTelLogDevListener::processEvent(const CTelLogDevEvent &event)
{
    CHBTrace trace(&traceTelLogDev);
    unsigned reason = event.m_reason;
    switch (reason) {
    case 1:
        onStatus(event);
        break;
    case 7:
        onResult(event);
        break;
    case 4: {
        unsigned short fblockKey = event.m_fblockKey;
        unsigned short functionId = event.m_functionId;
        const char *name = telFunctionName(functionId);
        trace.warning(msgReasonError, fblockKey, functionId, name);
        onError(event);
        break;
    }
    case 0: {
        unsigned short fblockKey = event.m_fblockKey;
        unsigned short functionId = event.m_functionId;
        const char *name = telFunctionName(functionId);
        trace.warning(msgReasonErrorAck, fblockKey, functionId, name);
        onError(event);
        break;
    }
    case 2:
        onResult(event);
        break;
    case 3:
        trace.warning(msgReasonInterface);
        break;
    case 8: {
        unsigned short fblockKey = event.m_fblockKey;
        unsigned short functionId = event.m_functionId;
        const char *name = telFunctionName(functionId);
        trace.error(msgReasonMethodTimeout, fblockKey, functionId, name);
        onError(event);
        break;
    }
    case 9: {
        unsigned short fblockKey = event.m_fblockKey;
        unsigned short functionId = event.m_functionId;
        const char *name = telFunctionName(functionId);
        trace.error(msgReasonNotificationTimeout, fblockKey, functionId, name);
        onError(event);
        break;
    }
    case 10: {
        unsigned short fblockKey = event.m_fblockKey;
        unsigned short functionId = event.m_functionId;
        const char *name = telFunctionName(functionId);
        trace.error(msgReasonStatusTimeout, fblockKey, functionId, name);
        onError(event);
        break;
    }
    case 11:
        m_fsm->onAvailable();
        break;
    case 12:
        trace.warning(msgMostNotAvailable);
        m_fsm->onMostNotAvailable();
        break;
    case 13:
        trace.warning(msgReasonInstsChange, event.m_fblockKey);
        m_fsm->onInstancesChange();
        break;
    case 14:
        trace.error(msgReasonErrorInternal);
        break;
    case 5:
    case 6:
        break;
    default: {
        unsigned short fblockKey = event.m_fblockKey;
        unsigned short functionId = event.m_functionId;
        const char *name = telFunctionName(functionId);
        trace.error(msgUnknownReason, reason, fblockKey, functionId, name);
        break;
    }
    }
}

void CTelLogDevListener::onStatus(const CTelLogDevEvent &event)
{
    CHBTrace trace(&traceTelLogDev);
    switch (event.m_functionId) {
    case TEL_LockState:
    case TEL_CallState:
        break;
    default:
        trace.info(msgTriggers, telFunctionName(event.m_functionId));
        break;
    }
    switch (event.m_functionId) {
    case TEL_LockState:
        switch (getLockStateData(m_device)->m_lockState.getState()) {
        case 0:
            trace.info(msgLockStateNoLock);
            m_fsm->onLockStateNoLock();
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            trace.info(msgLockStateLocked);
            m_fsm->onLockStateLocked();
            break;
        case 255:
            trace.info(msgLockStateUnknown);
            m_fsm->onLockStateUnknown();
            break;
        default:
            hbErrorMsg(170, fileNameTelLogDev, msgUnexpectedEnum);
            break;
        }
        break;
    case TEL_CallState:
        m_fsm->onCallStateStatus();
        break;
    case TEL_CallDuration:
        m_fsm->onCallDurationStatus();
        break;
    case TEL_CallInfo:
        m_fsm->onCallInfoStatus();
        break;
    case TEL_NetworkOperators:
        m_fsm->onNetworkOperatorsStatus();
        break;
    case TEL_SignalQuality:
        m_fsm->onSignalQualityStatus();
        break;
    case TEL_LineState:
        m_fsm->onLineStateStatus();
        break;
    case TEL_RegisterState:
        m_fsm->onRegisterStateStatus();
        break;
    case TEL_VoiceMailboxNumber:
        m_fsm->onVoiceMailboxNumberStatus();
        break;
    case TEL_HandsFreeOnOff:
        m_fsm->onHandsFreeOnOffStatus();
        break;
    case TEL_CCConferenceCall:
        m_fsm->onCCConferenceCallStatus();
        break;
    case TEL_Mute:
        m_fsm->onMuteStatus();
        break;
    case TEL_SerialNumber:
        m_fsm->onSerialNumberStatus();
        break;
    case TEL_SimCardReaderInfo:
        m_fsm->onSimCardReaderInfoStatus();
        break;
    case TEL_CallWaitingServiceState:
        m_fsm->onCallWaitingServiceStateStatus();
        break;
    case TEL_CallForwardState:
        m_fsm->onCallForwardStateStatus();
        break;
    case TEL_CallBarringState:
        m_fsm->onCallBarringStateStatus();
        break;
    case TEL_CLIRState:
        m_fsm->onCLIRStateStatus();
        break;
    case TEL_PowerSupply:
        m_fsm->onPowerSupplyStatus();
        break;
    default: {
        const char *name = telFunctionName(event.m_functionId);
        trace.error(msgUnknownStatus, name, event.m_fblockKey, event.m_functionId);
        break;
    }
    }
}

void CTelLogDevListener::onResult(const CTelLogDevEvent &event)
{
    CHBTrace trace(&traceTelLogDev);
    trace.info(msgSuccessful, telFunctionName(event.m_functionId));
    switch (event.m_functionId) {
    case TEL_PhoneEnable:
        m_fsm->onPhoneEnableResult(0);
        break;
    case TEL_ChangeCode:
        m_fsm->onChangeCodeResult(0);
        break;
    case TEL_DialNumber:
        m_fsm->onDialNumberResult(0);
        break;
    case TEL_HangupCall:
        m_fsm->onHangupCallResult(0);
        break;
    case TEL_AcceptCall:
        m_fsm->onAcceptCallResult(0);
        break;
    case TEL_CallHold:
        m_fsm->onCallHoldResult(0);
        break;
    case TEL_ResumeCall:
        m_fsm->onResumeCallResult(0);
        break;
    case TEL_CallForward:
        m_fsm->onCallForwardResult(0);
        break;
    case TEL_CallBarring:
        m_fsm->onCallBarringResult(0);
        break;
    case TEL_CallDeflection:
        m_fsm->onCallDeflectionResult(0);
        break;
    case TEL_VoiceMailboxConnect:
        m_fsm->onVoiceMailboxConnectResult(0);
        break;
    case TEL_SendDTMF:
        m_fsm->onSendDTMFResult(0);
        break;
    case TEL_MPReleaseActiveCallAcceptHeldCall:
        m_fsm->onMPReleaseActiveCallAcceptHeldCallResult(0);
        break;
    case TEL_MPReleaseActiveCallAcceptWaitingCall:
        m_fsm->onAcceptCallResult(0);
        break;
    case TEL_MPSwap:
        m_fsm->onMPSwapResult(0);
        break;
    case TEL_MPReject:
        m_fsm->onHangupCallResult(0);
        break;
    case TEL_MPCallHoldAcceptWaitingCall:
        m_fsm->onAcceptCallResult(0);
        break;
    case TEL_MPReleaseAllCallsExceptWaitingCall:
        trace.error(msgUnhandledResult);
        break;
    case TEL_MPReleaseAllCallsAcceptWaitingCall:
        m_fsm->onAcceptCallResult(0);
        break;
    case TEL_CCSplit:
        m_fsm->onCCSplitResult(0);
        break;
    case TEL_CCJoin:
        m_fsm->onCCJoinResult(0);
        break;
    case TEL_CLIR:
        m_fsm->onCLIRResult(0);
        break;
    case TEL_CallWaitingService:
        m_fsm->onCallWaitingServiceResult(0);
        break;
    default: {
        const char *name = telFunctionName(event.m_functionId);
        trace.error(msgUnknownResult, name, event.m_fblockKey, event.m_functionId);
        break;
    }
    }
}

void CTelLogDevListener::onError(const CTelLogDevEvent &event)
{
    CHBTrace trace(&traceTelLogDev);
    switch (event.m_functionId) {
    case TEL_PhoneEnable:
        trace.warning(msgPhoneEnableError, telErrorText(decodeError(getPhoneEnableProperty(m_device)->getErrorCode(), getPhoneEnableProperty(m_device)->getErrorData())).c_str());
        m_fsm->onPhoneEnableResult(decodeError(getPhoneEnableProperty(m_device)->getErrorCode(), getPhoneEnableProperty(m_device)->getErrorData()));
        break;
    case TEL_ChangeCode:
        trace.warning(msgChangeCodeError, telErrorText(decodeError(getChangeCodeProperty(m_device)->getErrorCode(), getChangeCodeProperty(m_device)->getErrorData())).c_str());
        m_fsm->onChangeCodeResult(decodeError(getChangeCodeProperty(m_device)->getErrorCode(), getChangeCodeProperty(m_device)->getErrorData()));
        break;
    case TEL_DialNumber:
        trace.warning(msgDialNumberError, telErrorText(decodeError(getDialNumberProperty(m_device)->getErrorCode(), getDialNumberProperty(m_device)->getErrorData())).c_str());
        m_fsm->onDialNumberResult(decodeError(getDialNumberProperty(m_device)->getErrorCode(), getDialNumberProperty(m_device)->getErrorData()));
        break;
    case TEL_HangupCall:
        trace.warning(msgHangupCallError, telErrorText(decodeError(getHangupCallProperty(m_device)->getErrorCode(), getHangupCallProperty(m_device)->getErrorData())).c_str());
        m_fsm->onHangupCallResult(decodeError(getHangupCallProperty(m_device)->getErrorCode(), getHangupCallProperty(m_device)->getErrorData()));
        break;
    case TEL_AcceptCall:
        trace.warning(msgAcceptCallError, telErrorText(decodeError(getAcceptCallProperty(m_device)->getErrorCode(), getAcceptCallProperty(m_device)->getErrorData())).c_str());
        m_fsm->onAcceptCallResult(decodeError(getAcceptCallProperty(m_device)->getErrorCode(), getAcceptCallProperty(m_device)->getErrorData()));
        break;
    case TEL_CallHold:
        trace.warning(msgCallHoldError, telErrorText(decodeError(getCallHoldProperty(m_device)->getErrorCode(), getCallHoldProperty(m_device)->getErrorData())).c_str());
        m_fsm->onCallHoldResult(decodeError(getCallHoldProperty(m_device)->getErrorCode(), getCallHoldProperty(m_device)->getErrorData()));
        break;
    case TEL_ResumeCall:
        trace.warning(msgResumeCallError, telErrorText(decodeError(getResumeCallProperty(m_device)->getErrorCode(), getResumeCallProperty(m_device)->getErrorData())).c_str());
        m_fsm->onResumeCallResult(decodeError(getResumeCallProperty(m_device)->getErrorCode(), getResumeCallProperty(m_device)->getErrorData()));
        break;
    case TEL_CallForward:
        trace.warning(msgCallForwardError, telErrorText(decodeError(getCallForwardProperty(m_device)->getErrorCode(), getCallForwardProperty(m_device)->getErrorData())).c_str());
        m_fsm->onCallForwardResult(decodeError(getCallForwardProperty(m_device)->getErrorCode(), getCallForwardProperty(m_device)->getErrorData()));
        break;
    case TEL_CallBarring:
        trace.warning(msgCallBarringError, telErrorText(decodeError(getCallBarringProperty(m_device)->getErrorCode(), getCallBarringProperty(m_device)->getErrorData())).c_str());
        m_fsm->onCallBarringResult(decodeError(getCallBarringProperty(m_device)->getErrorCode(), getCallBarringProperty(m_device)->getErrorData()));
        break;
    case TEL_CallDeflection:
        trace.warning(msgCallDeflectionError, telErrorText(decodeError(getCallDeflectionProperty(m_device)->getErrorCode(), getCallDeflectionProperty(m_device)->getErrorData())).c_str());
        m_fsm->onCallDeflectionResult(decodeError(getCallDeflectionProperty(m_device)->getErrorCode(), getCallDeflectionProperty(m_device)->getErrorData()));
        break;
    case TEL_VoiceMailboxConnect:
        trace.warning(msgVoiceMailboxConnectError, telErrorText(decodeError(getVoiceMailboxConnectProperty(m_device)->getErrorCode(), getVoiceMailboxConnectProperty(m_device)->getErrorData())).c_str());
        m_fsm->onVoiceMailboxConnectResult(decodeError(getVoiceMailboxConnectProperty(m_device)->getErrorCode(), getVoiceMailboxConnectProperty(m_device)->getErrorData()));
        break;
    case TEL_SendDTMF:
        trace.warning(msgSendDTMFError, telErrorText(decodeError(getSendDTMFProperty(m_device)->getErrorCode(), getSendDTMFProperty(m_device)->getErrorData())).c_str());
        m_fsm->onSendDTMFResult(decodeError(getSendDTMFProperty(m_device)->getErrorCode(), getSendDTMFProperty(m_device)->getErrorData()));
        break;
    case TEL_MPReleaseActiveCallAcceptHeldCall:
        trace.warning(msgMPReleaseActiveCallAcceptHeldCallError, telErrorText(decodeError(getMPReleaseActiveCallAcceptHeldCallProperty(m_device)->getErrorCode(), getMPReleaseActiveCallAcceptHeldCallProperty(m_device)->getErrorData())).c_str());
        m_fsm->onMPReleaseActiveCallAcceptHeldCallResult(decodeError(getMPReleaseActiveCallAcceptHeldCallProperty(m_device)->getErrorCode(), getMPReleaseActiveCallAcceptHeldCallProperty(m_device)->getErrorData()));
        break;
    case TEL_MPReleaseActiveCallAcceptWaitingCall:
        trace.warning(msgMPReleaseActiveCallAcceptWaitingCallError, telErrorText(decodeError(getMPReleaseActiveCallAcceptWaitingCallProperty(m_device)->getErrorCode(), getMPReleaseActiveCallAcceptWaitingCallProperty(m_device)->getErrorData())).c_str());
        m_fsm->onAcceptCallResult(decodeError(getMPReleaseActiveCallAcceptWaitingCallProperty(m_device)->getErrorCode(), getMPReleaseActiveCallAcceptWaitingCallProperty(m_device)->getErrorData()));
        break;
    case TEL_MPSwap:
        trace.warning(msgMPSwapError, telErrorText(decodeError(getMPSwapProperty(m_device)->getErrorCode(), getMPSwapProperty(m_device)->getErrorData())).c_str());
        m_fsm->onMPSwapResult(decodeError(getMPSwapProperty(m_device)->getErrorCode(), getMPSwapProperty(m_device)->getErrorData()));
        break;
    case TEL_MPReject:
        trace.warning(msgMPRejectError, telErrorText(decodeError(getMPRejectProperty(m_device)->getErrorCode(), getMPRejectProperty(m_device)->getErrorData())).c_str());
        m_fsm->onHangupCallResult(decodeError(getMPRejectProperty(m_device)->getErrorCode(), getMPRejectProperty(m_device)->getErrorData()));
        break;
    case TEL_MPCallHoldAcceptWaitingCall:
        trace.warning(msgMPCallHoldAcceptWaitingCallError, telErrorText(decodeError(getMPCallHoldAcceptWaitingCallProperty(m_device)->getErrorCode(), getMPCallHoldAcceptWaitingCallProperty(m_device)->getErrorData())).c_str());
        m_fsm->onAcceptCallResult(decodeError(getMPCallHoldAcceptWaitingCallProperty(m_device)->getErrorCode(), getMPCallHoldAcceptWaitingCallProperty(m_device)->getErrorData()));
        break;
    case TEL_MPReleaseAllCallsExceptWaitingCall:
        trace.warning(msgMPReleaseAllCallsExceptWaitingCallError, telErrorText(decodeError(getMPReleaseAllCallsExceptWaitingCallProperty(m_device)->getErrorCode(), getMPReleaseAllCallsExceptWaitingCallProperty(m_device)->getErrorData())).c_str());
        break;
    case TEL_MPReleaseAllCallsAcceptWaitingCall:
        trace.warning(msgMPReleaseAllCallsAcceptWaitingCallError, telErrorText(decodeError(getMPReleaseAllCallsAcceptWaitingCallProperty(m_device)->getErrorCode(), getMPReleaseAllCallsAcceptWaitingCallProperty(m_device)->getErrorData())).c_str());
        m_fsm->onAcceptCallResult(decodeError(getMPReleaseAllCallsAcceptWaitingCallProperty(m_device)->getErrorCode(), getMPReleaseAllCallsAcceptWaitingCallProperty(m_device)->getErrorData()));
        break;
    case TEL_CCSplit:
        trace.warning(msgCCSplitError, telErrorText(decodeError(getCCSplitProperty(m_device)->getErrorCode(), getCCSplitProperty(m_device)->getErrorData())).c_str());
        m_fsm->onCCSplitResult(decodeError(getCCSplitProperty(m_device)->getErrorCode(), getCCSplitProperty(m_device)->getErrorData()));
        break;
    case TEL_CCJoin:
        trace.warning(msgCCJoinError, telErrorText(decodeError(getCCJoinProperty(m_device)->getErrorCode(), getCCJoinProperty(m_device)->getErrorData())).c_str());
        m_fsm->onCCJoinResult(decodeError(getCCJoinProperty(m_device)->getErrorCode(), getCCJoinProperty(m_device)->getErrorData()));
        break;
    case TEL_CLIR:
        trace.warning(msgCLIRError, telErrorText(decodeError(getCLIRProperty(m_device)->getErrorCode(), getCLIRProperty(m_device)->getErrorData())).c_str());
        m_fsm->onCLIRResult(decodeError(getCLIRProperty(m_device)->getErrorCode(), getCLIRProperty(m_device)->getErrorData()));
        break;
    case TEL_CallWaitingService:
        trace.warning(msgCLIRError, telErrorText(decodeError(getCallWaitingServiceProperty(m_device)->getErrorCode(), getCallWaitingServiceProperty(m_device)->getErrorData())).c_str());
        m_fsm->onCallWaitingServiceResult(decodeError(getCallWaitingServiceProperty(m_device)->getErrorCode(), getCallWaitingServiceProperty(m_device)->getErrorData()));
        break;
    case TEL_LockState:
        trace.warning(msgLockStateError, telErrorText(decodeError(getLockStateProperty(m_device)->getErrorCode(), getLockStateProperty(m_device)->getErrorData())).c_str());
        break;
    case TEL_CallState:
        trace.warning(msgCallStateError, telErrorText(decodeError(getCallStateProperty(m_device)->getErrorCode(), getCallStateProperty(m_device)->getErrorData())).c_str());
        break;
    case TEL_CallDuration:
        trace.warning(msgCallDurationError, telErrorText(decodeError(getCallDurationProperty(m_device)->getErrorCode(), getCallDurationProperty(m_device)->getErrorData())).c_str());
        break;
    case TEL_CallInfo:
        trace.warning(msgCallInfoError, telErrorText(decodeError(getCallInfoProperty(m_device)->getErrorCode(), getCallInfoProperty(m_device)->getErrorData())).c_str());
        break;
    case TEL_NetworkOperators:
        trace.warning(msgNetworkOperatorsError, telErrorText(decodeError(getNetworkOperatorsProperty(m_device)->getErrorCode(), getNetworkOperatorsProperty(m_device)->getErrorData())).c_str());
        break;
    case TEL_SignalQuality:
        trace.warning(msgSignalQualityError, telErrorText(decodeError(getSignalQualityProperty(m_device)->getErrorCode(), getSignalQualityProperty(m_device)->getErrorData())).c_str());
        break;
    case TEL_LineState:
        trace.warning(msgLineStateError, telErrorText(decodeError(getLineStateProperty(m_device)->getErrorCode(), getLineStateProperty(m_device)->getErrorData())).c_str());
        break;
    case TEL_RegisterState:
        trace.warning(msgRegisterStateError, telErrorText(decodeError(getRegisterStateProperty(m_device)->getErrorCode(), getRegisterStateProperty(m_device)->getErrorData())).c_str());
        break;
    case TEL_HandsFreeOnOff:
        trace.warning(msgHandsFreeOnOffError, telErrorText(decodeError(getHandsFreeOnOffProperty(m_device)->getErrorCode(), getHandsFreeOnOffProperty(m_device)->getErrorData())).c_str());
        break;
    case TEL_CCConferenceCall:
        trace.warning(msgCCConferenceCallError, telErrorText(decodeError(getCCConferenceCallProperty(m_device)->getErrorCode(), getCCConferenceCallProperty(m_device)->getErrorData())).c_str());
        break;
    case TEL_Mute:
        trace.warning(msgMuteError, telErrorText(decodeError(getMuteProperty(m_device)->getErrorCode(), getMuteProperty(m_device)->getErrorData())).c_str());
        break;
    case TEL_SerialNumber:
        trace.warning(msgSerialNumberError, telErrorText(decodeError(getSerialNumberProperty(m_device)->getErrorCode(), getSerialNumberProperty(m_device)->getErrorData())).c_str());
        break;
    case TEL_SimCardReaderInfo:
        trace.warning(msgSimCardReaderInfoError, telErrorText(decodeError(getSimCardReaderInfoProperty(m_device)->getErrorCode(), getSimCardReaderInfoProperty(m_device)->getErrorData())).c_str());
        break;
    case TEL_CallWaitingServiceState:
        trace.warning(msgCallWaitingServiceStateError, telErrorText(decodeError(getCallWaitingServiceStateProperty(m_device)->getErrorCode(), getCallWaitingServiceStateProperty(m_device)->getErrorData())).c_str());
        break;
    case TEL_CallForwardState:
        trace.warning(msgCallForwardStateError, telErrorText(decodeError(getCallForwardStateProperty(m_device)->getErrorCode(), getCallForwardStateProperty(m_device)->getErrorData())).c_str());
        break;
    case TEL_CallBarringState:
        trace.warning(msgCallBarringStateError, telErrorText(decodeError(getCallBarringStateProperty(m_device)->getErrorCode(), getCallBarringStateProperty(m_device)->getErrorData())).c_str());
        break;
    case TEL_CLIRState:
        trace.warning(msgCLIRStateError, telErrorText(decodeError(getCLIRStateProperty(m_device)->getErrorCode(), getCLIRStateProperty(m_device)->getErrorData())).c_str());
        break;
    case TEL_PowerSupply:
        trace.warning(msgPowerSupplyError, telErrorText(decodeError(getPowerSupplyProperty(m_device)->getErrorCode(), getPowerSupplyProperty(m_device)->getErrorData())).c_str());
        break;
    default: {
        unsigned short fblockKey = event.m_fblockKey;
        unsigned short functionId = event.m_functionId;
        const char *name = telFunctionName(functionId);
        trace.error(msgUnknownError, fblockKey, functionId, name);
        break;
    }
    }
}

int CTelLogDevListener::decodeError(int code, const CTelErrorData &data)
{
    int error = 8;
    if (code == 32) {
        unsigned char info[4];
        if (data.read(info, 2) == 2) {
            switch (info[0]) {
            case 0x30:
                error = 3;
                break;
            case 0x10:
                error = 1;
                break;
            case 0x20:
                error = 2;
                break;
            case 0x40:
                error = 5;
                break;
            case 0x31:
                error = 4;
                break;
            case 0x60:
                error = info[1] == 1 ? 7 : 6;
                break;
            default:
                error = 8;
                break;
            }
        } else {
            hbAssertFailed(494, fileNameTelLogDev);
        }
    }
    return error;
}

void CPBTTelLogDevListener::onStatus(const CTelLogDevEvent &event)
{
    CHBTrace trace(&tracePhoneLogDev);
    switch (event.m_functionId) {
    case TEL_FBlockName:
        m_fsm->onStartupEvent(CPBTPhoneEvent(CPBTPhoneEvent::FBlockName));
        if (*phoneFBlockName == getFBlockNameData(m_device)->getName()) {
            m_fsm->onValidPhone();
        } else {
            trace.error(msgInvalidPhone, getFBlockNameData(m_device)->getName().c_str());
            m_fsm->onInvalidPhone();
        }
        break;
    case TEL_SupportedFeatures:
        m_fsm->onStartupEvent(CPBTPhoneEvent(CPBTPhoneEvent::SupportedFeatures));
        break;
    case TEL_LockState:
        switch (getLockStateData(m_device)->m_lockState.getState()) {
        case 0:
            m_fsm->onPhoneAttached();
            m_fsm->onPowerOn();
            m_fsm->onLockStateNoLock();
            break;
        case 1:
            m_fsm->onPhoneAttached();
            m_fsm->onPowerOn();
            m_fsm->onLockStateLocked();
            break;
        default:
            m_fsm->onPhoneDetached();
            break;
        }
        break;
    default:
        CTelLogDevListener::onStatus(event);
        break;
    }
}

void CPBTTelLogDevListener::onError(const CTelLogDevEvent &event)
{
    CHBTrace trace(&tracePhoneLogDev);
    switch (event.m_functionId) {
    case TEL_FBlockName:
        trace.error(msgFBlockNameError, telErrorText(decodeError(getFBlockNameProperty(m_device)->getErrorCode(), getFBlockNameProperty(m_device)->getErrorData())).c_str());
        break;
    case TEL_SupportedFeatures:
        trace.error(msgSupportedFeaturesError, telErrorText(decodeError(getSupportedFeaturesProperty(m_device)->getErrorCode(), getSupportedFeaturesProperty(m_device)->getErrorData())).c_str());
        break;
    case TEL_SpeedDialling:
        trace.error(msgSpeedDiallingError, telErrorText(decodeError(getSpeedDiallingProperty(m_device)->getErrorCode(), getSpeedDiallingProperty(m_device)->getErrorData())).c_str());
        m_fsm->onSpeedDiallingResult(decodeError(getSpeedDiallingProperty(m_device)->getErrorCode(), getSpeedDiallingProperty(m_device)->getErrorData()));
        break;
    default:
        CTelLogDevListener::onError(event);
        break;
    }
}
