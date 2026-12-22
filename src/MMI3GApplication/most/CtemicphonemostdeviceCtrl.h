#ifndef CTEMICPHONEMOSTDEVICECTRL_H
#define CTEMICPHONEMOSTDEVICECTRL_H

#pragma interface

#include "CMostSubSystem.h"

class Ctemicphoneapi {
public:
    virtual ~Ctemicphoneapi();
    virtual void processEvent();
    virtual void getRegistrationMsg();
    virtual void getUnknownName();
    virtual void mapGCFMessageToApi();
    virtual void executeSSSCall();
    virtual void ctrlRegister();
    virtual void ctrlUnregister();
    virtual void ctrlReset();
    virtual void a10();
    virtual const char * getVersion();
    virtual int onUnlock(CtemicMostHandle &h, int type, const CHBString &code);
    virtual int onGetLockState(CtemicMostHandle &h);
    virtual int onDial(CtemicMostHandle &h, const CHBString &number);
    virtual int onRedial(CtemicMostHandle &h);
    virtual int onHangup(CtemicMostHandle &h, int callId);
    virtual int onHangupAll(CtemicMostHandle &h);
    virtual int onAccept(CtemicMostHandle &h);
    virtual int onGetSignalQuality(CtemicMostHandle &h);
    virtual int onGetRegisterState(CtemicMostHandle &h);
    virtual int onSendDTMF(CtemicMostHandle &h, const CHBString &sequence);
    virtual int onGetCallList(CtemicMostHandle &h);
    virtual int onSetHandsfree(CtemicMostHandle &h, bool on);
    virtual int onGetHandsfree(CtemicMostHandle &h);
    virtual int onGetPowerState(CtemicMostHandle &h);
    virtual int onGetCradleState(CtemicMostHandle &h);
    virtual int onMPYReplace(CtemicMostHandle &h);
    virtual int onMPYReject(CtemicMostHandle &h);
    virtual int onGetNetworkOperator(CtemicMostHandle &h);
    virtual int onMemoryDial(CtemicMostHandle &h, int index);
    virtual int onResume(CtemicMostHandle &h);
    virtual int onHold(CtemicMostHandle &h);
    virtual int onMPYSwap(CtemicMostHandle &h);
    virtual int onMPYConference(CtemicMostHandle &h);
    virtual int onSMSPeekDetail(CtemicMostHandle &h, int index);
    virtual int onSMSReadProperty(CtemicMostHandle &h);
    virtual int onSMSDelete(CtemicMostHandle &h, int index);
    virtual int onSMSReadDetail(CtemicMostHandle &h, int index);
    virtual int onSMSSendPDU(CtemicMostHandle &h, const CHBString &pdu);
    virtual int onReadIMEI(CtemicMostHandle &h);
    virtual int onReadIMSI(CtemicMostHandle &h);
    virtual int onReadSIMID(CtemicMostHandle &h);
    virtual int onReadAll(CtemicMostHandle &h);
    virtual int onGetInbandRinging(CtemicMostHandle &h);
    virtual int onGetEchoCancellation(CtemicMostHandle &h);
    virtual int onGetVoiceMailNumber(CtemicMostHandle &h);
    virtual int onMPYSelect(CtemicMostHandle &h, int callId);
    virtual int onMPYCallTransfer(CtemicMostHandle &h);
    virtual int onCLIR(CtemicMostHandle &h, int action, int mode);
    virtual int onCallWaiting(CtemicMostHandle &h, int action, int serviceClass);
    virtual int onSwitchOn(CtemicMostHandle &h);
    virtual int onSwitchOff(CtemicMostHandle &h);
    virtual int onGetBatteryCharge(CtemicMostHandle &h);
};

class CPhoneConnectSyncProperty : public CMostProperty {
public:
    const char *sink() __asm__("FUN_0900d4c4");
    int connection() __asm__("FUN_0900d4a8");
    int setConnection(int v) __asm__("FUN_0900d4e0");
};

class CPhoneDisconnectSyncProperty : public CMostProperty {
public:
    int connection() __asm__("FUN_0900d758");
    int setConnection(int v) __asm__("FUN_0900d774");
};

class CPhonePhoneEnableProperty : public CMostProperty {
public:
    int type() __asm__("FUN_0900e294");
    const CHBString &code() __asm__("FUN_0900e2b0");
};

class CPhoneChangeCodeProperty : public CMostProperty {
public:
    int type() __asm__("FUN_0900e5c0");
    const CHBString &oldCode() __asm__("FUN_0900e5dc");
    const CHBString &newCode() __asm__("FUN_0900e5f8");
};

class CPhoneLockStateProperty : public CMostProperty {
public:
    unsigned char state() __asm__("FUN_0900e7a8");
    int setState(unsigned char v) __asm__("FUN_0900e74c");
};

class CPhoneDialNumberProperty : public CMostProperty {
public:
    const CHBString &number() __asm__("FUN_0900ea5c");
    int setCallId(unsigned char id) __asm__("FUN_0900ea78");
};

class CPhoneHangupProperty : public CMostProperty {
public:
    int callId() __asm__("FUN_0900ecf0");
};

class CPhoneCallStateProperty : public CMostProperty {
public:
    int setMode(unsigned i, unsigned char v) __asm__("FUN_09019d34");
    int setState(unsigned i, unsigned char v) __asm__("FUN_09019dd8");
    void resize(unsigned count) __asm__("FUN_080a905e");
    int startSending(int interval, int a, int b) __asm__("FUN_080ab100");
    
    char m_58[144];
    unsigned char m_capacity;
    unsigned char m_count;
};

class CPhoneCallDurationProperty : public CMostProperty {
public:
    void resize(unsigned count) __asm__("FUN_08c736dc");
    int duration(unsigned i) __asm__("FUN_09019440");
    int setDuration(unsigned i, unsigned short seconds) __asm__("FUN_09019c64");
    
    char m_58[144];
    unsigned m_count;
};

class CPhoneCallInfoProperty : public CMostProperty {
public:
    int setNumber(unsigned i, const CHBString &s) __asm__("FUN_0901aac8");
    int setName(unsigned i, const CHBString &s) __asm__("FUN_0901aa28");
    void resize(unsigned count) __asm__("FUN_080a905e");
    int startSending(int interval, int a, int b) __asm__("FUN_080ab100");
    
    char m_58[144];
    unsigned char m_capacity;
    unsigned char m_count;
};

class CPhoneCLIRProperty : public CMostProperty {
public:
    int mode() __asm__("FUN_090100e0");
    int setMode(unsigned char v) __asm__("FUN_090100fc");
    int setStatus(unsigned char v) __asm__("FUN_09010158");
};

class CPhoneNetworkOperatorsProperty : public CMostProperty {
public:
    unsigned char count() const { return m_count; }
    void resize(unsigned count) __asm__("FUN_080a905e");
    int startSending(int interval, int a, int b) __asm__("FUN_080ab100");
    struct Entry { char *m_code; };
    const Entry &entry(unsigned i) __asm__("FUN_09019474");
    int setName(unsigned i, const CHBString &s) __asm__("FUN_0901a7b0");
    int setCode(unsigned i, const CHBString &s) __asm__("FUN_0901a8ac");
    int setAvailability(unsigned i, unsigned char v) __asm__("FUN_09019bc4");
    int setTechnology(unsigned i, unsigned char v) __asm__("FUN_09019b20");
    int setCodeCoding(unsigned i, unsigned char v) __asm__("FUN_0901a850");
    int setNameCoding(unsigned i, unsigned char v) __asm__("FUN_0901a754");
    
    char m_58[144];
    unsigned char m_count;
};

class CPhoneSignalQualityProperty : public CMostProperty {
public:
    int setPercent(unsigned char v) __asm__("FUN_09010a68");
};

class CPhoneSerialNumberProperty : public CMostProperty {
public:
    int setNumber(const CHBString &s) __asm__("FUN_09010cac");
    int setType(unsigned char v) __asm__("FUN_09010d04");
};

class CPhoneLineStateProperty : public CMostProperty {
public:
    int setState(unsigned char v) __asm__("FUN_09010e98");
};

class CPhoneRegisterStateProperty : public CMostProperty {
public:
    int setState(unsigned char v) __asm__("FUN_0901102c");
};

class CPhoneVoiceMailNumberProperty : public CMostProperty {
public:
    const CHBString &number() __asm__("FUN_09011424");
    int setNumber(const CHBString &s) __asm__("FUN_09011440");
    int setType(unsigned char v) __asm__("FUN_09011498");
};

class CPhoneVoiceMailDialProperty : public CMostProperty {
public:
    int setCallId(unsigned char id) __asm__("FUN_090116cc");
};

class CPhoneSendDTMFProperty : public CMostProperty {
public:
    const CHBString &sequence() __asm__("FUN_09011964");
};

class CPhoneHandsfreeProperty : public CMostProperty {
public:
    int muted() __asm__("FUN_09011ab8");
    int setMuted(unsigned char v) __asm__("FUN_09011ad4");
};

class CPhoneSIMCardReaderProperty : public CMostProperty {
public:
    void resize(unsigned count) __asm__("FUN_08c736dc");
    int startSending(int interval, int count) __asm__("FUN_08c73800");
    int setInserted(unsigned i, unsigned char v) __asm__("FUN_0901a07c");

    char m_58[144];
    unsigned m_count;
};

class CPhoneBatteryChargeProperty : public CMostProperty {
public:
    int setLevel(unsigned char v) __asm__("FUN_09011cec");
    int setCharging(unsigned char v) __asm__("FUN_09011d44");
};

class CPhoneSMSListProperty : public CMostProperty {
public:
    int setIndex(unsigned i, unsigned short v) __asm__("FUN_09019a80");
    int setStatus(unsigned i, unsigned char v) __asm__("FUN_090199dc");
    int setAddress(unsigned i, const CHBString &s) __asm__("FUN_0901a5b0");
    int setAddressCoding(unsigned i, unsigned char v) __asm__("FUN_0901a554");
    int setDate(unsigned i, const CHBString &s) __asm__("FUN_0901a4b4");
    int setDateCoding(unsigned i, unsigned char v) __asm__("FUN_0901a458");
    int setText(unsigned i, const CHBString &s) __asm__("FUN_0901a3b8");
    int setTextCoding(unsigned i, unsigned char v) __asm__("FUN_0901a35c");
    void resize(unsigned count) __asm__("FUN_080a905e");
    
    char m_58[144];
    unsigned char m_count;
};

class CPhoneSMSShowDetailsProperty : public CMostProperty {
public:
    int index() __asm__("FUN_0901266c");
    int setIndex(int v) __asm__("FUN_09012688");
    int setAddress(const CHBString &s) __asm__("FUN_090126e0");
    int setAddressCoding(unsigned char v) __asm__("FUN_09012738");
    int setName(const CHBString &s) __asm__("FUN_09012754");
    int setNameCoding(unsigned char v) __asm__("FUN_090127ac");
    int setServiceCenter(const CHBString &s) __asm__("FUN_090127c8");
    int setServiceCenterCoding(unsigned char v) __asm__("FUN_09012820");
    int setText(const CHBString &s) __asm__("FUN_0901283c");
    int setTextCoding(unsigned char v) __asm__("FUN_09012894");
    int setDate(const CHBString &s) __asm__("FUN_090128b0");
    int setDateCoding(unsigned char v) __asm__("FUN_09012908");
    int setTime(const CHBString &s) __asm__("FUN_09012924");
    int setTimeCoding(unsigned char v) __asm__("FUN_0901297c");
    int setStatus(unsigned char v) __asm__("FUN_09012998");
};

class CPhoneSMSSendProperty : public CMostProperty {
public:
    const CHBString &address() __asm__("FUN_09012e48");
    const CHBString &serviceCenter() __asm__("FUN_09012e64");
    const CHBString &text() __asm__("FUN_09012e80");
    int replyPath() __asm__("FUN_09012e9c");
    const CHBString &validity() __asm__("FUN_09012eb8");
    int kind() __asm__("FUN_09012ed4");
    int statusReport() __asm__("FUN_09012ef0");
};

class CPhoneSMSReadDetailProperty : public CMostProperty {
public:
    unsigned short index() __asm__("FUN_09013820");
    int storage() __asm__("FUN_0901383c");
};

class CPhoneSMSDeleteProperty : public CMostProperty {
public:
    unsigned short index() __asm__("FUN_09013a78");
};

class CPhoneSMSStoragesProperty : public CMostProperty {
public:
    int setKind(unsigned i, unsigned char v) __asm__("FUN_09019728");
    int setUsed(unsigned i, unsigned short v) __asm__("FUN_09019684");
    int setTotal(unsigned i, unsigned short v) __asm__("FUN_090195e0");
    int resize(unsigned count) __asm__("FUN_080a905e");
};

class CPhoneConferenceCallProperty : public CMostProperty {
public:
    int setMember(unsigned i, unsigned char v) __asm__("FUN_09019fb0");
    void resize(unsigned count) __asm__("FUN_08c736dc");
    int startSending(int interval, int count) __asm__("FUN_08c73800");
};

class CPhoneMPYSelectProperty : public CMostProperty {
public:
    unsigned char callId() __asm__("FUN_090150c4");
};

class CPhonePowerStateProperty : public CMostProperty {
public:
    int setState(unsigned char v) __asm__("FUN_09016360");
};

class CPhoneCradleStateProperty : public CMostProperty {
public:
    int setState(unsigned char v) __asm__("FUN_0901652c");
};

class CPhoneSwitchOnOffProperty : public CMostProperty {
public:
    int on() __asm__("FUN_09016798");
};

class CPhoneMemoryDialProperty : public CMostProperty {
public:
    int index() __asm__("FUN_09016a20");
    int setCallId(unsigned char id) __asm__("FUN_09016a3c");
};

class CPhoneSMSNotificationProperty : public CMostProperty {
public:
    int setIndex(unsigned short v) __asm__("FUN_09016c54");
    int setKind(unsigned char v) __asm__("FUN_09016cac");
};

class CPhoneAudioPropertiesProperty : public CMostProperty {
public:
    int setInbandRinging(unsigned char v) __asm__("FUN_09016e70");
    int setSignalAvailable(unsigned char v) __asm__("FUN_09016eb4");
    int setEchoCancellation(unsigned char v) __asm__("FUN_09016ef8");
};

class CPhoneCallWaitingStatusProperty : public CMostProperty {
public:
    int setVoice(unsigned char v) __asm__("FUN_09017418");
    int setData(unsigned char v) __asm__("FUN_09017474");
    int setFax(unsigned char v) __asm__("FUN_090174d0");
};

class CPhoneCallWaitingProperty : public CMostProperty {
public:
    int action() __asm__("FUN_09017794");
    int serviceClass() __asm__("FUN_090177b0");
};

class CPhoneCLIRStatusProperty : public CMostProperty {
public:
    int setMode(unsigned char v) __asm__("FUN_09017bcc");
    int setStatus(unsigned char v) __asm__("FUN_09017c28");
};

class CPhoneVersionProperty : public CMostProperty {
public:
    int setVersion(const CHBString &s) __asm__("FUN_09017fc4");
};

struct CTelephoneFblock {
    void registerClient(void *client) __asm__("FUN_0808eec8");
    void unregisterClient(void *client) __asm__("FUN_0808fecc");
    void unregisterNotification(void *client) __asm__("FUN_0808ee78");

    char m_0[5464];
    CMostProperty property1;
    char m_15b0[660];
    CMostProperty property2;
    char m_189c[360];
    CPhoneConnectSyncProperty connectSync;
    char m_1a5c[384];
    CPhoneDisconnectSyncProperty disconnectSync;
    char m_1c34[292];
    CMostProperty property3;
    char m_1db0[288];
    CMostProperty property4;
    char m_1f28[744];
    CMostProperty property5;
    char m_2268[292];
    CMostProperty property6;
    char m_23e4[660];
    CPhonePhoneEnableProperty phoneEnable;
    char m_26d0[340];
    CPhoneChangeCodeProperty changeCode;
    char m_287c[388];
    CPhoneLockStateProperty lockState;
    char m_2a58[188];
    CPhoneDialNumberProperty dialNumber;
    char m_2b6c[340];
    CPhoneHangupProperty hangup;
    char m_2d18[292];
    CMostProperty property7;
    char m_2e94[212];
    CPhoneCallStateProperty callState;
    char m_3054[140];
    CPhoneCallDurationProperty callDuration;
    char m_31cc[320];
    CMostProperty accept;
    char m_3364[292];
    CPhoneCallInfoProperty callInfo;
    char m_3574[140];
    CMostProperty hold;
    char m_3658[268];
    CMostProperty resume;
    char m_37bc[2320];
    CPhoneCLIRProperty clir;
    char m_4124[1396];
    CPhoneNetworkOperatorsProperty networkOperators;
    char m_4784[472];
    CPhoneSignalQualityProperty signalQuality;
    char m_49b4[188];
    CPhoneSerialNumberProperty serialNumber;
    char m_4ac8[700];
    CPhoneLineStateProperty lineState;
    char m_4ddc[188];
    CPhoneRegisterStateProperty registerState;
    char m_4ef0[592];
    CPhoneVoiceMailNumberProperty voiceMailNumber;
    char m_5198[212];
    CPhoneVoiceMailDialProperty voiceMailDial;
    char m_52c4[292];
    CPhoneSendDTMFProperty sendDTMF;
    char m_5440[316];
    CPhoneHandsfreeProperty handsfree;
    char m_55d4[184];
    CPhoneSIMCardReaderProperty simCardReader;
    char m_5778[208];
    CPhoneBatteryChargeProperty batteryCharge;
    char m_58a0[1148];
    CPhoneSMSListProperty smsList;
    char m_5e08[188];
    CPhoneSMSShowDetailsProperty smsShowDetails;
    char m_5f1c[604];
    CPhoneSMSSendProperty smsSend;
    char m_61d0[1936];
    CPhoneSMSReadDetailProperty smsReadDetail;
    char m_69b8[312];
    CPhoneSMSDeleteProperty smsDelete;
    char m_6b48[1596];
    CPhoneSMSStoragesProperty smsStorages;
    char m_71dc[2556];
    CMostProperty mpyReplace;
    char m_7c30[268];
    CMostProperty mpyReleaseReplace;
    char m_7d94[268];
    CMostProperty mpySwap;
    char m_7ef8[268];
    CMostProperty mpyCallHoldAccept;
    char m_805c[980];
    CMostProperty mpyCallTransfer;
    char m_8488[268];
    CPhoneConferenceCallProperty conferenceCall;
    char m_85ec[436];
    CPhoneMPYSelectProperty mpySelect;
    char m_87f8[292];
    CMostProperty mpyConference;
    char m_8974[3520];
    CPhonePowerStateProperty powerState;
    char m_978c[268];
    CPhoneCradleStateProperty cradleState;
    char m_98f0[268];
    CPhoneSwitchOnOffProperty switchOnOff;
    char m_9a54[288];
    CPhoneMemoryDialProperty memoryDial;
    char m_9bcc[316];
    CPhoneSMSNotificationProperty smsNotification;
    char m_9d60[292];
    CPhoneAudioPropertiesProperty audioProperties;
    char m_9edc[804];
    CPhoneCallWaitingStatusProperty callWaitingStatus;
    char m_a258[324];
    CPhoneCallWaitingProperty callWaiting;
    char m_a3f4[748];
    CPhoneCLIRStatusProperty clirStatus;
    char m_a738[300];
    CMostProperty mpyReject;
    char m_a8bc[660];
    CPhoneVersionProperty version;
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void onTimeout() = 0;

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void start(int interval, int count) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    int isRunning() const { return m_handle != 0; }

private:
    int m_0[3];
    int m_handle;
};

inline int anyMissing(int a, int b)
{
    return a | b;
}

struct CHBTimerEvent {
    int m_0[5];
    int m_id;
};

struct CPhoneCall {
    int m_callId;
    int m_state;
    int m_mode;
    int m_c;
    const char *m_number;
    const char *m_name;
    int m_multiparty;
    int m_line;
};

struct CHBSyncEvent {
    char m_0[28];
    int m_type;
};

class CHBSyncClient {
public:
    CHBSyncClient();
    virtual ~CHBSyncClient();
    virtual void onSyncEvent();

private:
    char m_4[12];
};

class CSyncRequest {
public:
    int value() const { return m_value; }

private:
    int m_0;
    int m_value;
};

class CSyncConnection {
public:
    static CSyncConnection *find(const char *name) __asm__("FUN_08de7b48");
    int connect(CHBSyncClient *client, const CHBString &source, const char *sink, const CMostPayload &payload) __asm__("FUN_08de7cac");
    int disconnect(CHBSyncClient *client, const CHBString &source) __asm__("FUN_08de7d2c");
    void getStatus(int &status) const { status = m_status; }

    char m_0[112];
    int m_status;
    int m_state;
    char m_78[24];
    CHBString m_client;
    CSyncRequest m_request;
};

class CPhoneSyncSource {
public:
    CPhoneSyncSource(const CHBString &source, int kind, const CHBString &sink, int a, int b, int c);
    ~CPhoneSyncSource();

private:
    int m_0[5];
};

class CSyncSourceMap {
public:
    CSyncSourceMap();
    CSyncSourceMap(const CSyncSourceMap &other);
    ~CSyncSourceMap();
    int insert(const unsigned char &id, const CPhoneSyncSource &source) __asm__("FUN_081c4668");

private:
    int m_0[11];
};

class CPhoneSyncSources : public CSyncSourceMap {
public:
    CPhoneSyncSources();
    CSyncSourceMap sources() const __asm__("FUN_089e98ac");
};

class CSyncClientConfig {
public:
    CSyncClientConfig(int id, const char *connection, int flags, const CSyncSourceMap &sources);
    virtual ~CSyncClientConfig();
    virtual void c0();

private:
    int m_4[14];
};

class CPhoneSyncClientConfig : public CSyncClientConfig {
public:
    CPhoneSyncClientConfig(int id, const char *connection, int flags, CSyncSourceMap sources);
    virtual ~CPhoneSyncClientConfig();
    virtual void c0();
};

class CSyncClient {
public:
    CSyncClient(const CPhoneSyncClientConfig &config);
    ~CSyncClient();
    CTelephoneFblock *fblock() const { return m_fblock; }
    void processEvent(const CHBSyncEvent &event) __asm__("FUN_081c8470");

private:
    char m_0[20];
    CTelephoneFblock *m_fblock;
    char m_18[200];
};

const char *mostSubSystemName() __asm__("FUN_0897a788");
int compareText(const char *a, const char *b) __asm__("FUN_0804bcd4");

class CTelephoneSubSystem {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual int setSMSStatus(int a, int b);
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual int setPhoneActive(int active);
    virtual int setPinRequired(int required);
    virtual int setPukRequired(int required);
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual int setVoiceMail(int available);
};

class CtemicphoneListener {
public:
    CtemicphoneListener();
    virtual void l0();
    virtual void l1();
    virtual void l2();
    virtual void l3();
    virtual void l4();
    virtual void l5();
    virtual void l6();
    virtual void l7();
    virtual void l8();
    virtual void l9();
    virtual void l10();
    virtual void l11();
    virtual void l12();
    virtual void l13();
    virtual void l14();
    virtual void l15();
    virtual void l16();
    virtual void l17();
    virtual void l18();
    virtual void l19();
    virtual void l20();
    virtual void l21();
    virtual void l22();
    virtual void l23();
    virtual void l24();
    virtual void l25();
    virtual void l26();
    virtual void l27();
    virtual void l28();
    virtual void l29();
    virtual void l30();
    virtual void l31();
    virtual void l32();
    virtual void l33();
    virtual void l34();
    virtual void l35();
    virtual void l36();
    virtual void l37();
    virtual void l38();
    virtual void l39();
    virtual void l40();
    virtual void l41();
    virtual void l42();
    virtual void l43();
};

class CtemicphonemostdeviceCtrl : public CMostSubSystem,
                                  public CtemicphoneListener,
                                  public CHBSyncClient,
                                  public CHBTimerListener {
public:
    CtemicphonemostdeviceCtrl(const char *name, int id, void *service, const char *version);
    virtual ~CtemicphonemostdeviceCtrl();
    virtual int onCommand(void *client, const CMostMessage &msg) __asm__("FUN_089df2b8");
    virtual void v8(Ctemicphoneapi *api, const CMostMessage &msg);
    virtual void v9(Ctemicphoneapi *api, const CMostMessage &msg);
    virtual void v10(Ctemicphoneapi *api, const CMostMessage &msg);
    virtual void onConnectSync(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089dfbf8");
    virtual void onDisconnectSync(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089dfd40");
    virtual void v13(Ctemicphoneapi *api, const CMostMessage &msg);
    virtual void v14(Ctemicphoneapi *api, const CMostMessage &msg);
    virtual void v15(Ctemicphoneapi *api, const CMostMessage &msg);
    virtual void v16(Ctemicphoneapi *api, const CMostMessage &msg);
    virtual void v17(Ctemicphoneapi *api, const CMostMessage &msg);
    virtual void onPhoneEnable(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089dffc8");
    virtual void onChangeCode(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e0544");
    virtual void onLockState(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e0d84");
    virtual void onDialNumber(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e1820");
    virtual void onHangup(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e1b94");
    virtual void onCurrentNumber(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e1df0");
    virtual void onCallState(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e1e64");
    virtual void onCallDuration(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e1fac");
    virtual void onAccept(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e20b4");
    virtual void onCallInfo(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e28a8");
    virtual void onHold(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e29f0");
    virtual void onResume(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e2c34");
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void onCLIR(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e22f4");
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void onNetworkOperators(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e2ecc");
    virtual void v38();
    virtual void onSignalQuality(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e3554");
    virtual void v40();
    virtual void v41();
    virtual void onLineState(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e3ac0");
    virtual void onRegisterState(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e3c1c");
    virtual void v44();
    virtual void onVoiceMailNumber(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e32cc");
    virtual void onVoiceMailDial(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e3ef4");
    virtual void onSendDTMF(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e40ac");
    virtual void onHandsfree(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e431c");
    virtual void onSIMCardReader(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e45c0");
    virtual void onBatteryCharge(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e4648");
    virtual void v51();
    virtual void v52();
    virtual void onSMSList(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e4930");
    virtual void onSMSShowDetails(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e49e4");
    virtual void onSMSSend(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e86c0");
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void onSMSReadDetail(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e4e98");
    virtual void onSMSDelete(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e51c0");
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void onSMSStorages(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e5494");
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void onMPYReplace(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e5518");
    virtual void onMPYReleaseReplace(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e0888");
    virtual void onMPYSwap(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e563c");
    virtual void onMPYCallHoldAccept(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e5930");
    virtual void v74();
    virtual void v75();
    virtual void onMPYCallTransfer(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e5a74");
    virtual void onMPYReject(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e0b44");
    virtual void onConferenceCall(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e5cb4");
    virtual void onMPYSelect(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e5dfc");
    virtual void onMPYConference(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e6030");
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual int RespPhoneEnable(int result, CHBDeviceInfoData *info) __asm__("FUN_089e02d8");
    virtual int RespDialNumber(int callId, int result, CHBDeviceInfoData *info) __asm__("FUN_089e19e0");
    virtual int RespHangup(int result, CHBDeviceInfoData *info) __asm__("FUN_089e1ce4");
    virtual int RespLockState(int state, int result, CHBDeviceInfoData *info) __asm__("FUN_089e0ed4");
    virtual int RespSIMState(int state, int result, CHBDeviceInfoData *info) __asm__("FUN_089e10c0");
    virtual int RespAccept(int result, CHBDeviceInfoData *info) __asm__("FUN_089e21e8");
    virtual int RespSignalQuality(int rssi, int ber, int result, CHBDeviceInfoData *info) __asm__("FUN_089e36a8");
    virtual int RespRegisterState(int state, int result, CHBDeviceInfoData *info) __asm__("FUN_089e3d70");
    virtual int RespSendDTMF(int result, CHBDeviceInfoData *info) __asm__("FUN_089e4210");
    virtual int RespGetCallList(int result, CHBDeviceInfoData *info, const CPhoneCall *calls, unsigned count) __asm__("FUN_089e62c4");
    virtual int RespHandsfree(int mode, int result, CHBDeviceInfoData *info) __asm__("FUN_089e4488");
    virtual int RespCradleState(int state, int result, CHBDeviceInfoData *info) __asm__("FUN_089e7800");
    virtual int RespPowerState(int state, int result, CHBDeviceInfoData *info) __asm__("FUN_089e753c");
    virtual int RespMPYReplace(int result, CHBDeviceInfoData *info) __asm__("FUN_089e09b8");
    virtual int RespMPYReject(int result, CHBDeviceInfoData *info) __asm__("FUN_089e0c78");
    virtual int RespMemoryDial(int callId, int result, CHBDeviceInfoData *info) __asm__("FUN_089e7d14");
    virtual int RespResume(int result, CHBDeviceInfoData *info) __asm__("FUN_089e2d6c");
    virtual int RespHold(int result, CHBDeviceInfoData *info) __asm__("FUN_089e2b28");
    virtual int RespMPYSwap(int result, CHBDeviceInfoData *info) __asm__("FUN_089e576c");
    virtual int RespMPYConference(int result, CHBDeviceInfoData *info) __asm__("FUN_089e6164");
    virtual int RespNetworkOperator(const char *code, const char *name, int mode, int result, CHBDeviceInfoData *info) __asm__("FUN_089e2ff0");
    virtual int RespNewSMS(int index) __asm__("FUN_089e7f2c");
    virtual int RespSMSShowDetails(const char *text, const char *address, const char *name, const char *serviceCenter, int year,
                                   int month, int day, int hour, int minute, int second, int kind, int status, int result,
                                   CHBDeviceInfoData *info) __asm__("FUN_089e4b38");
    virtual int RespSMSStorages(unsigned count, unsigned total, int result, CHBDeviceInfoData *info) __asm__("FUN_089e1610");
    virtual int RespSMSDelete(int result, CHBDeviceInfoData *info) __asm__("FUN_089e5318");
    virtual int RespSMSReadDetail(const char *text, const char *address, const char *name, const char *serviceCenter, int year,
                                  int month, int day, int hour, int minute, int second, int kind, int status, int result,
                                  CHBDeviceInfoData *info) __asm__("FUN_089e5000");
    virtual int RespSerialNumberIMEI(const char *number, int result) __asm__("FUN_089e3810");
    virtual int RespSerialNumberIMSI(const char *number, int result) __asm__("FUN_089e38f4");
    virtual int RespSerialNumberSIMID(const char *number, int result) __asm__("FUN_089e39d8");
    virtual int RespInbandRinging(int mode, int result, CHBDeviceInfoData *info) __asm__("FUN_089e8198");
    virtual int RespEchoCancellation(int mode, int result, CHBDeviceInfoData *info) __asm__("FUN_089e82a4");
    virtual int RespVoiceMailNumber(const char *number, int type, int result, CHBDeviceInfoData *info) __asm__("FUN_089e3420");
    virtual int RespMPYSelect(int result, CHBDeviceInfoData *info) __asm__("FUN_089e5f40");
    virtual int RespMPYCallTransfer(int result, CHBDeviceInfoData *info) __asm__("FUN_089e5ba8");
    virtual int RespCLIR(int result, CHBDeviceInfoData *info) __asm__("FUN_089e2488");
    virtual int RespCallWaiting(int result, CHBDeviceInfoData *info) __asm__("FUN_089e279c");
    virtual int RespCLIRStatus(int mode, int status, int result, CHBDeviceInfoData *info) __asm__("FUN_089e83a0");
    virtual int RespCallWaitingStatus(int status, int serviceClass, int result, CHBDeviceInfoData *info) __asm__("FUN_089e8530");
    virtual int RespSwitchOnOff(int result, CHBDeviceInfoData *info) __asm__("FUN_089e7ad0");
    virtual int RespBatteryCharge(int level, int result, CHBDeviceInfoData *info) __asm__("FUN_089e47a0");
    virtual int RespSMSSend(int reference, int result, CHBDeviceInfoData *info) __asm__("FUN_089e8df0");
    virtual void onPowerState(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e73e8");
    virtual void onCradleState(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e76ac");
    virtual void onSwitchOnOff(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e795c");
    virtual void onMemoryDial(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e7bdc");
    virtual void onSMSNotification(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e7e30");
    virtual void onAudioProperties(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e7ffc");
    virtual void onVersion(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e8f10");
    virtual void onCallWaitingService(Ctemicphoneapi *api, const CMostMessage &msg) __asm__("FUN_089e25ac");
    virtual int getErrorCode(int result) __asm__("FUN_089dfa4c");
    virtual CMostPayload getErrorInfo(int result) __asm__("FUN_089dfaa8");
    virtual void processSyncResponse(const CHBSyncEvent &event) __asm__("FUN_089e9074");
    virtual void processTimer(const CHBTimerEvent &event) __asm__("FUN_089e95a4");
    virtual void v141();
    virtual int RespLineState(int result, const CMostMessage *msg, const CPhoneCall *calls, unsigned count, int &active) __asm__("FUN_089e66b4");
    virtual int RespCallState(int result, const CMostMessage *msg, const CPhoneCall *calls, unsigned count) __asm__("FUN_089e689c");
    virtual int RespCallInfo(int result, const CMostMessage *msg, const CPhoneCall *calls, unsigned count) __asm__("FUN_089e6c90");
    virtual int updateCallDuration(const CPhoneCall *calls, unsigned count) __asm__("FUN_089e65b8");
    virtual int RespConferenceCall(int result, const CMostMessage *msg, const CPhoneCall *calls, unsigned count) __asm__("FUN_089e7168");
    virtual int RespSIMCardReader(int state, int result, CHBDeviceInfoData *info) __asm__("FUN_089e14c0");
    virtual void lineReleased();
    virtual unsigned char mapCallState(unsigned state) __asm__("FUN_089e6c1c");
    virtual unsigned char mapCallMode(int mode) __asm__("FUN_089e6c60");
    virtual void processDisconnectSyncDeinitResource(const int &status, const int &request) __asm__("FUN_089e92f0");
    virtual void processConnectSyncInitResource(const int &status, const int &request) __asm__("FUN_089e91a4");
    CTelephoneSubSystem *mostSubSystem() __asm__("FUN_089ed8d0");

private:
    void *m_service;
    CSyncConnection *m_connection;
    CHBString m_output;
    CMostPayload m_syncPayload;
    int m_connectReceiver;
    int m_disconnectReceiver;
    CPhoneSyncSources m_sources;
    CPhoneSyncClientConfig m_config;
    CSyncClient m_syncClient;
    CTelephoneFblock *m_fblock;
    int m_1bc;
    int m_syncState;
    unsigned short m_smsDeleteIndex;
    unsigned short m_smsReadIndex;
    unsigned char m_callCount;
    CHBString m_code;
    CHBTimer *m_callTimer;
    int m_phoneType;
};

extern const CHBTraceInfo phoneTrace __asm__("d_09d08e40");

#endif
