#ifndef CTELEPHONYPHONE_H
#define CTELEPHONYPHONE_H

#include "CHBString.h"
#include "CHBTrace.h"
#include "CTelList.h"
#include "CPhonebookStorage.h"

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void processTimerEvent(const void *event) = 0;

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void start(int delay, int count) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    int isRunning() const { return m_running != 0; }

private:
    int m_0[3];
    int m_running;
};

enum TelCallState {
    CALL_ACTIVE = 0,
    CALL_HOLD = 1,
    CALL_REPLACE = 3,
    CALL_HANGUP = 4,
    CALL_HOLD_ACCEPT = 5
};

struct CTelCallRequest {
    const int &getState() const { return m_state; }
    const int &getResult() const { return m_result; }
    int isDone() const { return m_done; }

    int m_state;
    int m_result;
    int m_done;
};

enum TelDisconnectReason {
    DREASON_NORMAL = 0,
    DREASON_NOLINE = 1,
    DREASON_SYSTEM_BUSY = 2,
    DREASON_NUMBER_BUSY = 3,
    DREASON_NUMBER_NOT_ASSIGNED = 4,
    DREASON_NUMBER_NOT_REACHABLE = 5,
    DREASON_NETWORK_FAILURE = 6,
    DREASON_CALL_BARRING_ACTIVE = 7,
    DREASON_USER_NOT_RESPONDING = 8,
    DREASON_CALL_REJECTED = 9,
    DREASON_NUMBER_CHANGED = 10,
    DREASON_NUMBER_INVALID_INCOMPLETE = 11,
    DREASON_SERVICE_NOT_AVAILABLE = 12,
    DREASON_NO_INFO_AVAILABLE = 13,
    DREASON_NUMBER_TEMP_FORBIDDEN = 14
};

class CTelephonyCallListFSM {
public:
    void handleEvent(int event) __asm__("FUN_0921c7a4");
    void dialEmergencyCall(const CHBString &number) __asm__("FUN_0921bee8");
    const CTelList<CTelCallRequest> &getRequests() const { return m_requests; }
    const int &getProcessing() const { return m_processing; }
    const int &getLastDisconnectReason() const { return m_lastDisconnectReason; }
    int isHangupAllPending() const { return m_hangupAllPending; }
    void processRequestResult(const int &state, const int &result) __asm__("FUN_0921c050");
    void processCallListUpdate() __asm__("FUN_0921c5b4");
    void processHangupAllResult() __asm__("FUN_0921bdc0");
    void reset() __asm__("FUN_0921cf1c");

    char m_0[0xb0];
    int m_processing;
    int m_lastDisconnectReason;
    CTelList<CTelCallRequest> m_requests;
    int m_hangupAllPending;
    CHBString m_dialNumber;
};

struct CSuppServiceInfo {
    CSuppServiceInfo();
    ~CSuppServiceInfo();

    int m_dialNumberType;
    CHBString m_serviceCode;
    int m_requestType;
};

class CSuppServiceState {
public:
    int isInProgress() __asm__("FUN_089838ac");
    CHBString getServiceCode() __asm__("FUN_0899566c");

private:
    char m_0[4];
};

class CSwitchOffState {
public:
    const int &getState() const { return m_state; }

private:
    char m_0[100];
    int m_state;
};

struct CPINRequest {
    int m_status;
    int m_facility;
    unsigned char m_class;
};

class CPINRequests {
public:
    void removeFailed() __asm__("FUN_08980c5c");
    const CPINRequest &get(int i) const __asm__("FUN_0897ef3c");
    const CPINRequest &first() const { return get(0); }

private:
    char m_0[4];
};

struct CEmergencyNumber {
    CHBString m_number;
};

class CEmergencyNumberList {
public:
    CEmergencyNumberList(int capacity);
    ~CEmergencyNumberList();
    const CEmergencyNumber &operator[](int i) const __asm__("FUN_0806c590");
    void append(const CEmergencyNumber &number) __asm__("FUN_08064d54");

private:
    int m_0[4];
};

struct COperator {
    CHBString m_code;
    CHBString m_name;
    int m_8;
    unsigned m_state;
};

class COperatorList {
public:
    const COperator &operator[](int i) const __asm__("FUN_089909e0");
};

struct CNetworkProvider {
    CNetworkProvider();
    ~CNetworkProvider();

    void setName(const CHBString &name) { m_name = name; }
    void setCode(const CHBString &code) { m_code = code; }
    void setState(int state) { m_state = state; }

    CHBString m_name;
    CHBString m_code;
    int m_state;
};

class CNetworkProviderList {
public:
    CNetworkProviderList();
    ~CNetworkProviderList();
    void append(const CNetworkProvider &provider) __asm__("FUN_089921c8");

private:
    int m_0[6];
};

enum TelFeature {
    FEATURE_INBAND = 1,
    FEATURE_REJECT_CALL = 2,
    FEATURE_RESPONSE_HOLD = 4,
    FEATURE_THREE_WAY = 8,
    FEATURE_ENHANCED_CALL = 16,
    FEATURE_ENHANCED_STATUS = 32,
    FEATURE_ADD_TO_CONFERENCE = 64,
    FEATURE_ENHANCED_CONFERENCE = 128
};

struct CTelSupportedFeatures {
    int m_rejectCall;
    int m_threeWay;
    int m_threeWayActive;
    int m_enhancedCall;
    int m_enhancedCallActive;
    int m_addToConference;
    int m_enhancedConference;
    int m_enhancedStatus;
    int m_responseHold;
};

enum TelDeviceType {
    DEVICE_HFP = 3
};

class CTelRegistrationInfo {
public:
    CTelRegistrationInfo(const CTelRegistrationInfo &info);
    ~CTelRegistrationInfo();

    int m_state;
    CHBString m_provider;
    CHBString m_shortName;
    int m_12;
};

class CTelDeviceInfo {
public:
    CTelDeviceInfo(const CTelDeviceInfo &info);
    ~CTelDeviceInfo();

    int m_state;
    int m_type;
    unsigned char m_features;
    int m_12;
};

enum TelCallListState {
    CALLSTATE_IDLE = 0,
    CALLSTATE_DIALLING = 1,
    CALLSTATE_ALERTING = 2,
    CALLSTATE_RINGING = 3,
    CALLSTATE_ACTIVE = 4,
    CALLSTATE_DISCONNECTING = 5,
    CALLSTATE_HOLD = 6
};

enum TelMpty {
    MPTY_SINGLE = 0,
    MPTY_CONFERENCE = 1
};

enum TelCallType {
    CALLTYPE_VOICE = 0,
    CALLTYPE_EMERGENCY = 3
};

struct CTelCallInformation {
    CTelCallInformation();
    ~CTelCallInformation();
    unsigned char getId() const { return m_id; }
    const int &getState() const { return m_state; }
    const CHBString &getRemName() const { return m_remName; }
    const CHBString &getNumber() const { return m_number; }
    const int &getNameTempInvalid() const { return m_nameTempInvalid; }

    unsigned char m_id;
    int m_state;
    int m_mpty;
    CHBString m_remName;
    CHBString m_number;
    signed char m_numberType;
    int m_callType;
    int m_nameTempInvalid;
};

struct CTelCallDuration {
    CTelCallDuration() { init(); }
    void init() __asm__("FUN_0907bbfc");
    unsigned char getId() const { return m_id; }
    const int &getSeconds() const { return m_seconds; }

    unsigned char m_id;
    int m_seconds;
};

class CTelCallHistory {
public:
    void add(CHBString number, int list, CHBString name) __asm__("FUN_0898a1c0");
    void setLastType(const int &type) __asm__("FUN_091423e8");
    void responseDeleteStorage(const int &result) __asm__("FUN_0898a768");
    void updateCallLists(const CTelCallListDeviceList &lists, int reload, const CPhonebookStorageList &reloadStorages)
        __asm__("FUN_0898b2c0");
    void reset() __asm__("FUN_0898b084");

private:
    char m_0[0xcc0 - 0xaac];
};

class CTelNameResolver {
public:
    void resolve(const CTelList<CHBString> &numbers) __asm__("FUN_089881b0");

private:
    char m_0[0xd04 - 0xcc0];
};

class CTelCallActivity {
public:
    void set(const int &activity) __asm__("FUN_091b6ea8");
    void setConnected(int connected) __asm__("FUN_091b6e88");

private:
    char m_0[0xd84 - 0xd04];
};

class CTelMissedCalls {
public:
    void setIndication(int on) __asm__("FUN_091b5760");
    void setCount(int count) __asm__("FUN_091b5724");
    const int &getCount() const { return m_count; }

private:
    char m_0[120];
    int m_count;
    int m_7c[4];
};

class CTelATHandler {
public:
    int responseEmergencyCall(const CHBString &number) __asm__("FUN_0897bfa0");
    int abortDial() __asm__("FUN_0897c020");
    int requestLockCode(const int &a, const int &mode) __asm__("FUN_0897be90");
    int requestRetryCounter() __asm__("FUN_089989ec");
    void requestStatus() __asm__("FUN_0898e36c");
    int prepareHWInformation() __asm__("FUN_08998a64");

    char m_0[20];
    struct CTelATCallList *m_callList;
};

struct CTelATCallList {
    char m_0[0x9c];
    CTelList<int> m_ids;
    char m_ac[0x194 - 0xac];
    int m_action;
};

struct CTelPhoneIdentity {
    CTelPhoneIdentity(const CTelPhoneIdentity &identity);
    ~CTelPhoneIdentity();

    CHBString m_imsi;
    CHBString m_simId;
    CHBString m_imei;
    CHBString m_meImei;
    CHBString m_bdAddr;
    int m_imsiValidity;
    int m_simIdValidity;
    int m_imeiValidity;
    int m_meImeiValidity;
    int m_bdAddrValidity;
};

struct CTelEnteredPin {
    CTelEnteredPin();
    ~CTelEnteredPin();
    CTelEnteredPin &operator=(const CTelEnteredPin &other) __asm__("FUN_09229154");
    const int &getType() const { return m_type; }
    int isUserCode() const { return m_type == 1 || m_type == 2 || m_type == 5; }

    CHBString m_code;
    CHBString m_newCode;
    int m_type;
    CHBString m_imsi;
    CHBString m_simId;
    CHBString m_imei;
    CHBString m_meImei;
    CHBString m_bdAddr;
};

struct CTelLockStatus {
    CTelLockStatus();
    ~CTelLockStatus();

    int m_state;
    int m_retryCounter;
};

class CTelephonyPhoneFSM {
public:
    void onPowerOn() __asm__("FUN_092278b0");
    void onPowerOff() __asm__("FUN_092274f4");
    void onPowerOnPending() __asm__("FUN_09228ba8");
    void onPowerOffPending() __asm__("FUN_092267b0");
    void onIdentityUpdate() __asm__("FUN_09223610");
    void onDeviceConnected() __asm__("FUN_09225cfc");
    void onLockStatusUpdate() __asm__("FUN_09228a20");
    void disable() __asm__("FUN_09225aac");
    void switchState(int event) __asm__("FUN_09223808");
    void onTemperatureCritical() __asm__("FUN_09228ddc");

    const CTelEnteredPin &getPin() const { return m_pin; }
    void setPin(const CTelEnteredPin &pin) { m_pin = pin; }
    const int &getPowerStatus() const { return m_powerStatus; }
    const int &getLockState() const { return m_lockState; }
    const int &getReportedDevice() const { return m_reportedDevice; }
    const int &getCurrentDevice() const { return m_currentDevice; }
    void setConnectionActive(int active) { m_connectionActive = active; }
    void setDefaultIdentifiers(int pending) { m_defaultIdentifiers = pending; }
    void setEmergencyNumber(const CHBString &number) { m_emergencyNumber = number; }
    void setPowerStatus(int status) { m_powerStatus = status; }

    char m_0[0x1f8];
    CTelEnteredPin m_pin;
    int m_nadReset;
    int m_connectionActive;
    int m_lockState;
    int m_retryCounter;
    int m_228;
    int m_reportedDevice;
    int m_currentDevice;
    int m_reset;
    CHBString m_simId;
    CHBString m_imsi;
    CHBString m_nadImei;
    CHBString m_meImei;
    CHBString m_bdAddr;
    int m_defaultIdentifiers;
    int m_powerStatus;
    CHBString m_emergencyNumber;
};

struct CTelDeviceStatus {
    const int &getAttachState() const { return m_attachState; }
    const int &getAttachState(int &validity) const
    {
        validity = m_linkState;
        return m_attachState;
    }
    const int &getPowerStatus() const { return m_powerStatus; }
    const int &getLockState() const { return m_lockState; }
    const int &getLockState(int &validity) const
    {
        validity = m_lockStateValidity;
        return m_lockState;
    }
    const int &getLinkState() const { return m_linkState; }

    char m_0[0x78];
    int m_attachState;
    int m_7c;
    int m_powerStatus;
    int m_lockState;
    char m_88[8];
    unsigned short m_signalQuality;
    char m_92[0x23c - 0x92];
    int m_linkState;
    int m_powerStatusValidity;
    int m_lockStateValidity;
    char m_248[0x254 - 0x248];
    int m_signalQualityValidity;
};

class CTelephonyDevice {
public:
    int requestCode(const int &type, const CHBString &code, const CHBString &newCode) __asm__("FUN_0897bbcc");

    int enterCode(const int &type, const CTelEnteredPin &pin) __asm__("FUN_0897bb88");
    int switchPower(const int &on) __asm__("FUN_0897bb48");

    CTelDeviceStatus *const &getStatus() const { return m_status; }

    char m_0[20];
    CTelDeviceStatus *m_status;
};

class CTelEngineeringData {
public:
    void read(int nameSpace, int key, int flags) __asm__("FUN_08589018");
    void write(int nameSpace, int key, int flags, int value) __asm__("FUN_08588fe0");
    void write(int nameSpace, int key, int flags, const CHBString &value) __asm__("FUN_0860a070");

private:
    char m_0[36];
};

struct CTelTemperature {
    CTelTemperature();
    ~CTelTemperature();
    CTelTemperature &operator=(const CTelTemperature &other) __asm__("FUN_0873678e");

    short m_temperature;
    int m_level;
};

struct CTelDriverInfo {
    CTelDriverInfo(const CTelDriverInfo &other);
    ~CTelDriverInfo();
    CTelDriverInfo &operator=(const CTelDriverInfo &other) __asm__("FUN_091996d2");

    int m_temperature;
    int m_minimum;
    int m_maximum;
    int m_12;
    int m_16;
};

class CTelephonyDriverStub {
public:
    void notify(unsigned id) __asm__("FUN_09199e18");
    void updateInfo(const CTelDriverInfo &info) __asm__("FUN_0919a098");
    const CTelDriverInfo &getInfo() const { return m_info; }

    char m_0[124];
    CTelDriverInfo m_info;
};

class CTelBluetoothListener {
private:
    char m_0[0x3b8 - 0x394];
};

class CTelBluetoothProxy {
public:
    void registerListener(unsigned id, const CTelBluetoothListener &listener) __asm__("FUN_0913bd18");
    void deregisterListener(unsigned id, const CTelBluetoothListener &listener) __asm__("FUN_0913bd2c");
    void requestLockState(const int &device, const int &mode) __asm__("FUN_0913bda8");
};

class CTelConnectionNotifier {
public:
    void notify(unsigned id, int connected) __asm__("FUN_09133534");

private:
    char m_0[0x25c - 0x21c];
};

class CTelNadStatus {
public:
    char m_0[100];
    int m_hardwareStatus;
    char m_68[0x17c - 0x68];
    int m_hardwareStatusValidity;

    const int &getHardwareStatus() const { return m_hardwareStatus; }
};

class CTelPhonebookDownload {
public:
    void start() __asm__("FUN_089a2888");

private:
    char m_0[0xaac - 0x6f8];
};

enum TelNadType {
    NAD_NONE = 0,
    NAD_ACTIVE = 1,
    NAD_DEACTIVATED = 2
};

class CTelephonyPhone {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void updateDeviceInfo(const CTelDeviceInfo &info);
    virtual void v5();
    virtual void updateTemperature(const CTelTemperature &temperature);
    virtual void updateLockState(const CTelLockStatus &status);
    virtual void updateSignalQuality(unsigned short quality);
    virtual void updateRegistration(const CTelRegistrationInfo &info);
    virtual void v10();
    virtual void v11();
    virtual void updateIdentity(const CTelPhoneIdentity &identity);
    virtual void updateCallList(const CTelList<CTelCallInformation> &calls);
    virtual void updateCallDurations(const CTelList<CTelCallDuration> &durations);
    virtual void v15();
    virtual void updateHandsFreeStatus(const int &status);
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void updateSuppServiceInfo(const CSuppServiceInfo &info);
    virtual void v21();
    virtual void v22();
    virtual void updateEmergencyNumbers(const CEmergencyNumberList &numbers);
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void responseNetworkSearch(const CNetworkProviderList &providers, const int &result);
    virtual void responseAbortNetworkSearch(const int &result);
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void responsePhoneEnable(const int &result);
    virtual void responseChangeCode(const int &codeType, const int &result);
    virtual void responseRestoreFactorySettings(const int &result);
    virtual void v64();
    virtual void v65();
    virtual void responsePINActivation(const CPINRequests &request, const int &result);
    virtual void v67();
    virtual void responseSwitchPhonePower(const int &result);
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void requestHangupCall(const int &id);
    virtual void updateLockStatus();
    void notify(unsigned id) __asm__("FUN_091b39c0");
    void notifyReset(unsigned id) __asm__("FUN_091b2b04");
    void setActivationState(const int &state) __asm__("FUN_0897c640");
    void resetData() __asm__("FUN_08981968");
    void connectNad() __asm__("FUN_089819e8");
    void connectBluetooth() __asm__("FUN_08982078");
    CTelephonyPhoneFSM *const &getPhoneFSM() const { return m_phoneFSM; }
    void setRequestId(int id) __asm__("FUN_0806f7f0");
    int getSuppServiceCount() __asm__("FUN_08990a18");
    int getActiveCallCount() __asm__("FUN_0897e5f4");
    int getHoldCallCount() __asm__("FUN_0897e7dc");
    int isDialInProgress() __asm__("FUN_0897e8a8");
    void setCallActive(int active) __asm__("FUN_0897ddb4");
    void responseCallRequest(const int &state, const int &result) __asm__("FUN_0897e0ac");
    CTelephonyCallListFSM *const &getCallListFSM() const { return m_callListFSM; }
    CTelATHandler *const &getATHandler() const { return m_atHandler; }
    const int &getNadType() const { return m_nadType; }
    int getNetworkMode() const { return m_networkMode; }
    int isResponseHoldEnabled() const { return m_responseHoldEnabled; }
    const int &getNetworkType() const { return m_88; }
    const CTelDeviceInfo &getDeviceInfo() const { return m_deviceInfo; }
    void requestChangeCode(const int &lockCode, const CHBString &oldCode, const CHBString &newCode)
        __asm__("FUN_0897d120");
    const int &getRegistration() const { return m_registration; }
    const CTelTemperature &getTemperature() const { return m_temperature; }
    CTelephonyDriverStub &getDriverStub() { return m_driverStub; }
    const CTelRegistrationInfo &getRegistrationInfo() const { return *(const CTelRegistrationInfo *)&m_registration; }
    CTelephonyDevice *getDevice() const { return m_device; }
    int isSignalQualityAvailable() const { return m_signalQualityAvailable; }
    const int &getCause() const { return m_cause; }
    CTelPhoneIdentity &getIdentity() { return m_identity; }
    CTelList<CTelCallDuration> &getCallDurations() { return m_callDurations; }

    char m_4[104];
    CTelDeviceInfo m_deviceInfo;
    int m_nadType;
    CTelTemperature m_temperature;
    int m_88;
    int m_8c;
    int m_cause;
    int m_registration;
    CHBString m_provider;
    char m_9c[0xb4 - 0x9c];
    CTelPhoneIdentity m_identity;
    CTelList<CTelCallInformation> m_callList;
    CTelList<CTelCallDuration> m_callDurations;
    int m_disconnectReason;
    char m_120[0x198 - 0x120];
    CTelList<CHBString> m_emergencyNumbers;
    int m_networkMode;
    char m_1ac[0x21c - 0x1ac];
    CTelConnectionNotifier m_connectionNotifier;
    CSuppServiceState m_suppService;
    char m_260[0x394 - 0x260];
    CTelBluetoothListener m_bluetoothListener;
    CSwitchOffState *m_switchOffState;
    char m_3bc[0x3fc - 0x3bc];
    CTelephonyDevice m_nad;
    char m_414[0x420 - 0x414];
    CTelephonyDevice *m_device;
    char m_424[0x498 - 0x424];
    CTelNadStatus *m_nadStatus;
    char m_49c[0x4e4 - 0x49c];
    CTelATHandler *m_atHandler;
    char m_4e8[0x4f4 - 0x4e8];
    CTelephonyPhoneFSM *m_phoneFSM;
    char m_4f8[0x5d0 - 0x4f8];
    CTelephonyCallListFSM *m_callListFSM;
    CTelBluetoothProxy *m_bluetoothProxy;
    char m_5d8[0x6f8 - 0x5d8];
    CTelPhonebookDownload m_phonebookDownload;
    CTelCallHistory m_callHistory;
    CTelNameResolver m_nameResolver;
    CTelCallActivity m_callActivity;
    CTelEngineeringData m_engineering;
    CTelephonyDriverStub m_driverStub;
    char m_e38[0xe58 - 0xe38];
    CTelMissedCalls m_missedCalls;
    CHBTimer m_callDurationTimer;
    char m_ef4[0xf40 - 0xef4];
    int m_callAccepted;
    char m_f44[4];
    CPINRequests m_pinRequests;
    char m_f4c[0xf60 - 0xf4c];
    int m_changeCodeType;
    int m_changeCodeDialled;
    char m_f68[4];
    int m_ready;
    int m_signalQualityAvailable;
    int m_responseHoldEnabled;
    char m_f78[0xff4 - 0xf78];
    int m_busyCount;
    CHBTimer m_driverTimer;
    int m_lockCodeMode;
};

#endif
