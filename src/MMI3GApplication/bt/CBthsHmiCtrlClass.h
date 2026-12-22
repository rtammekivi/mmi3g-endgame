#ifndef CBTHSHMICTRLCLASS_H
#define CBTHSHMICTRLCLASS_H

#include "CHBString.h"
#include "CHBTrace.h"
#include "CHBList.h"
#include "CEnumName.h"
#include "CBthsPhoneBook.h"

struct SApiCall;
struct SApiOperator;
struct SApiServiceState;
struct SApiFacilityLock;
struct SApiCallForward;
struct SApiSmsStorage;
class SSmsStatusList;

struct SNetworkIdentifiers;

class CBthsApi {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual int respGetStates(int result, int userData);
    virtual int respPhoneEnable(int result, int userData);
    virtual int respSwitchOn(int result, int userData);
    virtual int respSwitchOff(int result, int userData);
    virtual void v18();
    virtual int respReadIMEI(const char *imei, int result, int userData);
    virtual int eventIMEI(const char *imei); virtual void v21(); virtual void v22();
    virtual int respReadSIMID(const char *simId, int result, int userData);
    virtual int eventSIMID(const char *simId);
    virtual int respSelectNetworkOperator(int result, int userData);
    virtual int respDialNumber(int callId, int result, int userData); virtual void v27();
    virtual int respHangupCall(int result, int userData);
    virtual void v29();
    virtual int respGetPinCount(int count, int result, int userData);
    virtual int respSetSimState(int result, int userData);
    virtual int respAcceptCall(int result, int userData);
    virtual int respSignalQuality(int quality, int ber, int result, int userData);
    virtual int respRegisterState(int state, int result, int userData);
    virtual void v35();
    virtual int respGetCallList(const SApiCall *calls, int count, int result, int userData);
    virtual int eventCallList(const SApiCall *calls, int count);
    virtual int respHandsFreeOnOff(int result, int userData);
    virtual int respMicMuteOnOff(int result, int userData);
    virtual int respGetHandsFree(int mode, int result, int userData);
    virtual int respSetCradleState(int result, int userData);
    virtual int respGetPowerState(int state, int simState, int pinRequired, int result, int userData);
    virtual int respMPYRelease(int result, int userData);
    virtual int respGetNetworkOperator(const char *longName, const char *shortName, const char *numeric, int mode, int result, int userData);
    virtual void v45();
    virtual int respResume(int result, int userData);
    virtual int respHold(int result, int userData);
    virtual int respMPYSwap(int result, int userData);
    virtual int respMPYReplace(int result, int userData);
    virtual int respMPYConference(int result, int userData);
    virtual int respReadOperatorList(const SApiOperator *list, int count, int result, int userData);
    virtual int respSmsReadStorages(int count, const SApiSmsStorage *storages, int result, int userData); virtual void v53(); virtual void v54(); virtual void v55();
    virtual int eventHandsFreeMode(int mode);
    virtual int eventMicMuteState(int state);
    virtual int eventRegisterState(int state);
    virtual int eventLockState(int state);
    virtual int eventPinCount(int count);
    virtual int eventSignalQuality(int quality, int ber);
    virtual int eventPowerState(int state, int simState, int pinRequired);
    virtual int eventNetworkOperator(const char *longName, const char *shortName, const char *numeric, int mode);
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual int respSmsFolder(int result, int userData);
    virtual int respSmsRead(const void *data, int count, int index, int status, int result, int userData);
    virtual void v74(); virtual int respSmsReadList(int storage, int count, const CBthsIntList &indices, const CBthsStringList &numbers, const CBthsStringList &texts, const SSmsStatusList &states, int result, int userData); virtual int eventSmsReceived(int index, int storage); virtual void v77();
    virtual int eventSmsDeleted(int storage, int count, const CBthsIntList &indices); virtual void v79(); virtual int eventSmsChanged(int storage, int count, const CBthsIntList &indices, const CBthsStringList &numbers, const CBthsStringList &texts, const SSmsStatusList &states); virtual void v81();
    virtual void v82(); virtual int respSmsSend(int index, int result, int userData); virtual void v84(); virtual void v85();
    virtual void v86(); virtual void v87();
    virtual int respSmsDelete(int result, int userData);
    virtual void v89(); virtual void v90();
    virtual int respSmsStatus(int result, int userData);
    virtual void v92();
    virtual int respServiceCode(int result, int userData);
    virtual int respChangeUnlockCode(int result, int userData);
    virtual int respFacilityLock(const SApiFacilityLock *locks, int count, int result, int userData);
    virtual int eventFacilityLock(const SApiFacilityLock *locks, int count);
    virtual int respCallForward(const SApiCallForward *list, int count, int result, int userData);
    virtual int eventCallForward(const SApiCallForward *list, int count);
    virtual int respCallWaitingState(const SApiServiceState *states, int count, int result, int userData);
    virtual int respCallWaiting(int result, int userData);
    virtual int eventCallWaiting(const SApiServiceState *states, int count); virtual int eventServiceData(int state, const CHBString *text);
    virtual int respCLIR(int service, int mode, int result, int userData);
    virtual int eventCLIR(int state, int networkState); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114();
    virtual int respPbkReadEntry(int book, int identifier, const void *entries, int count, int result, int userData);
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127();
    virtual void v128(); virtual int respPbkDeleteEntry(int book, int identifier, int type, int result, int userData); virtual void v130(); virtual void v131();
    virtual int respPbkDelete(int book, int identifier, int result, int userData); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137();
    virtual int eventSwitchAudio(int on, int reason);
    virtual void v139(); virtual int respAddressBookRead(int result, int userData); virtual void v141(); virtual void v142(); virtual int respAddressBookReadNext(int result, int userData);
    virtual int respAddressBookRemove(int result, int userData); virtual void v145(); virtual int respAddressBookSpeller(const char *text, int result, int userData); virtual void v147(); virtual int respAddressBookCreateEntry(int entry, int result, int userData);
    virtual int respAddressBookUpdateEntry(int result, int userData); virtual int respAddressBookGetProfiles(int result, int userData); virtual void v151(); virtual void v152(); virtual int respAddressBookSetProfile(int result, int userData);
    virtual void v154(); virtual int respAddressBookResolve(int count, const CBthsStringList &numbers, const CBthsStringList &names, int result, int userData); virtual int eventAddressBookEntryId(int id, int crc); virtual int eventAddressBookName(int id, int crc, int storage, const CHBString &firstName, const CHBString &lastName); virtual int eventAddressBookOverview(int id, int storage, const CHBString &name);
    virtual int eventAddressBookEntry(int id, int crc, int storage, const CHBString &firstName, const CHBString &lastName, int count, const CBthsStringList &numbers, const CBthsIntList &types, const SCategoryLists &categories); virtual void v160();
    virtual int eventAddressBookProfiles(CBthsIntList ids, CBthsStringList imeis, CBthsStringList imsis, CBthsStringList names, CBthsIntList homes, CBthsIntList sizes, CBthsPinStateList pinStates, int storages, int maxEntries); virtual void v162(); virtual int eventAddressBookAccess(int state);
    virtual void v164(); virtual int eventSWDLFileReady(int file, int ready, int userData); virtual int respSWDLReadFile(const void *data, int count, int result, int userData); virtual void v167(); virtual void v168();
    virtual int eventLanguage(const CHBString &language);
    virtual int eventInterfaceVersion(const CHBString &version);
};

class CBthsTimer {
public:
    void start(int ms, int count) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    ~CBthsTimer() __asm__("FUN_08094ab4");
};

struct CBthsTimerEvent {
    int m_0[5];
    CBthsTimer *m_timer;
};

class CBthsKeyList {
public:
    CBthsKeyList();
    ~CBthsKeyList();
    void resize(int count, const int &fill) __asm__("FUN_0814b1e0");
    void append(const int &key) __asm__("FUN_0806bec8");

    int m_0[4];
};

class CBthsHmiCtrl;
class CBthsUpdate;

class CBthsConverter {
public:
    int powerState(int activation) __asm__("FUN_08836140");
    int forwardCondition(int condition) __asm__("FUN_08836028");
    int forwardMode(int mode) __asm__("FUN_08836044");
    int barringFacility(int facility) __asm__("FUN_08836060");
    int facility(int facility) __asm__("FUN_08836124");
    int disconnectReason(int reason) __asm__("FUN_08836178");
    int simState(int activation) __asm__("FUN_0883615c");

    int m_0;
};

struct SSmsStorage {
    int m_location;
    unsigned short m_used;
    unsigned short m_total;
};

class SSmsStorageList {
public:
    SSmsStorageList(const SSmsStorageList &other);
    ~SSmsStorageList();
    int count() const { return m_count; }
    const SSmsStorage &operator[](int i) const __asm__("FUN_0883446c");

    int m_count;
    int m_capacity;
    SSmsStorage *m_data;
    SSmsStorage m_default;
};

struct SApiSmsStorage {
    int m_0;
    int m_location;
    int m_used;
    int m_total;
};

class SSmsStatusList {
public:
    SSmsStatusList();
    ~SSmsStatusList();
    void append(const int &status) __asm__("FUN_08834ee8");

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

struct SSmsPdu {
    int m_0;
    int m_index;
    int m_status;
    CHBString m_number;
    CHBString m_text;
};

class SSmsPduList {
public:
    int count() const { return m_count; }
    const SSmsPdu &operator[](int i) const __asm__("FUN_08834bd8");

    int m_count;
};

struct CSmsData {
    int storagesState() const { return m_storagesState; }

    int m_0[29];
    SSmsStorageList m_storages;
    int m_88[17];
    int m_storagesState;
};

class CSmsStub {
public:
    int setRead(int index) __asm__("FUN_08832168");

    int m_0[5];
    CSmsData *m_data;
    int m_18[5];
};

class CBthsSms {
public:
    void informationChanged(const int &change, const int &storage, int index, const int &status,
                            const CHBString &number, const CHBString &text) __asm__("FUN_08835118");
    int readStorages() __asm__("FUN_08834930");
    void responseGetList(const int &res, const SSmsPduList &messages) __asm__("FUN_08835348");
    void start() __asm__("FUN_088323f0");
    void stop() __asm__("FUN_08832478");
    void updateState() __asm__("FUN_08835050");
    int readFolder(int a, int b) __asm__("FUN_08832500");
    int readNextFolder(int a, int b) __asm__("FUN_088327d8");
    int read(int a, int b, int c) __asm__("FUN_08832a34");
    int readNext(int a, int b, int c) __asm__("FUN_08832be4");
    int remove(int a, int b) __asm__("FUN_08832e5c");
    int setStatus(int a, int b, int c) __asm__("FUN_088331c8");

    int m_0[5];
    CSmsStub m_stub;
    int m_40[3];
    CBthsHmiCtrl *m_ctrl;
    int m_request;
    int m_statusFilter;
    int m_index;
    int m_sentIndex;
    int m_sending;
    int m_markRead;
    int m_68;
    CBthsIntList m_unread;
    int m_7c[5];
};

struct SRegisterState {
    SRegisterState();
    ~SRegisterState();
    SRegisterState &operator=(const SRegisterState &other)
    {
        m_state = other.m_state;
        m_longName = other.m_longName;
        m_shortName = other.m_shortName;
        m_mode = other.m_mode;
        return *this;
    }
    int m_state;
    CHBString m_longName;
    CHBString m_shortName;
    int m_mode;
};

struct SRegistration {
    SRegistration();
    ~SRegistration();
    CHBString m_longName;
    CHBString m_shortName;
    int m_mode;
};

struct SNetworkOperator {
    SNetworkOperator();
    SNetworkOperator(const SNetworkOperator &other);
    ~SNetworkOperator();
    CHBString m_shortName;
    CHBString m_longName;
    int m_mode;
};

struct STelStates {
    int m_micMute;
    int m_callList;
    int m_durationList;
    int m_c;
    int m_signalQuality;
};

struct SCall {
    unsigned char m_id;
    int m_state;
    int m_multiParty;
    CHBString m_name;
    CHBString m_number;
    unsigned char m_type;
    int m_kind;
    int m_1c;
};

class SCallList {
public:
    SCallList();
    SCallList(const SCallList &other);
    ~SCallList();
    SCallList &operator=(const SCallList &other) __asm__("FUN_08732f30");
    int count() const { return m_count; }
    SCall &operator[](int i) __asm__("FUN_0882b630");
    const SCall &operator[](int i) const __asm__("FUN_0882c740");

    int m_count;
    int m_capacity;
    SCall *m_data;
    int m_default[8];
};

struct SCallDuration {
    unsigned char m_id;
    int m_seconds;
};

class SDurationList {
public:
    SDurationList(const SDurationList &other);
    ~SDurationList();
    int count() const { return m_count; }
    SCallDuration &operator[](int i) __asm__("FUN_0882c708");
    const SCallDuration &operator[](int i) const __asm__("FUN_0882c584");

    int m_count;
    int m_capacity;
    SCallDuration *m_data;
    SCallDuration m_default;
};

struct SOperator {
    CHBString m_longName;
    CHBString m_shortName;
    int m_mode;
};

class SOperatorList {
public:
    int count() const { return m_count; }
    const SOperator &operator[](int i) const __asm__("FUN_0882b668");

    int m_count;
};

struct SServiceState {
    int m_active;
    unsigned char m_service;
};

class SServiceStateList {
public:
    int count() const { return m_count; }
    const SServiceState &operator[](int i) const __asm__("FUN_0882bcf8");

    int m_count;
    int m_capacity;
    SServiceState *m_data;
    SServiceState m_default;
};

struct SCallForward {
    SCallForward();

    int m_active;
    int m_condition;
    CHBString m_number;
    unsigned char m_service;
    unsigned char m_numberType;
    unsigned char m_time;
};

class SCallForwardList {
public:
    SCallForwardList();
    SCallForwardList(int capacity);
    ~SCallForwardList();
    int count() const { return m_count; }
    void append(const SCallForward &entry) __asm__("FUN_0882d9dc");
    const SCallForward &operator[](int i) const __asm__("FUN_0882ba94");

    int m_count;
    int m_capacity;
    SCallForward *m_data;
    SCallForward m_default;
};

struct SFacilityLock {
    int m_active;
    int m_facility;
    unsigned char m_service;
};

class SFacilityLockList {
public:
    int count() const { return m_count; }
    const SFacilityLock &operator[](int i) const __asm__("FUN_0882b824");

    int m_count;
    int m_capacity;
    SFacilityLock *m_data;
    SFacilityLock m_default;
};

struct SCallBarring {
    SCallBarring();

    int m_mode;
    int m_facility;
    CHBString m_password;
    unsigned char m_service;
};

class SCallBarringList {
public:
    SCallBarringList();
    SCallBarringList(int capacity);
    ~SCallBarringList();
    void append(const SCallBarring &entry) __asm__("FUN_0882dd08");

    int m_count;
    int m_capacity;
    SCallBarring *m_data;
    SCallBarring m_default;
};

struct SServiceData {
    SServiceStateList m_callWaiting;
    SCallForwardList m_callForward;
    SFacilityLockList m_facilityLock;
    int m_clirState;
    int m_clirNetworkState;
    int m_ussdState;
    CHBString m_ussdText;
};

struct SDialService {
    int m_kind;
    CHBString m_service;
    int m_operation;
};

struct SApiOperator {
    int m_mode;
    const char *m_longName;
    const char *m_shortName;
    const char *m_numeric;
};

struct SApiFacilityLock {
    int m_active;
    int m_facility;
    int m_service;
};

struct SApiCallForward {
    SApiCallForward();

    int m_active;
    int m_condition;
    int m_service;
    CHBString m_number;
    int m_numberType;
    int m_time;
};

struct SApiServiceState {
    int m_active;
    int m_service;
};

struct SApiCall {
    int m_id;
    int m_state;
    int m_multiParty;
    int m_type;
    const char *m_number;
    const char *m_name;
    int m_kindValid;
    int m_duration;
    int m_20;
};

struct SActivation {
    SActivation();
    SActivation(const SActivation &other);
    ~SActivation();
    SActivation &operator=(const SActivation &other) __asm__("FUN_087366bc");
    int m_state;
    CHBString m_text4;
    CHBString m_text8;
    CHBString m_textC;
};

struct SNetworkIdentifiers {
    SNetworkIdentifiers(const SNetworkIdentifiers &other);
    ~SNetworkIdentifiers();
    int m_0;
    CHBString m_simId;
    int m_8[8];
};

struct SLockState {
    SLockState(const SLockState &other);
    ~SLockState();
    int m_state;
    int m_count;
};

struct CTelData {
    const int &activation() const { return m_activation.m_state; }
    const SActivation &activationData() const { return m_activation; }
    const SLockState &lock() const { return m_lock; }
    const SNetworkIdentifiers &identifiers() const { return m_identifiers; }
    void getActivationState(int &state) const { state = m_activationState; }
    void getLockState(int &state) const { state = m_pinCountState; }
    void getRegisterStateState(int &state) const { state = m_registerStateState; }
    void getIdentifiersState(int &state) const { state = m_simIdState; }
    const int &pinCount() const { return m_lock.m_count; }
    const int &signalQuality() const { return m_signalQuality; }
    const SRegisterState &registerState() const { return m_registerState; }
    const SNetworkOperator &networkOperator() const { return m_networkOperator; }
    const CHBString &simId() const { return m_identifiers.m_simId; }
    const SCallList &calls() const { return m_calls; }
    const int &handsFree() const { return m_handsFree; }
    const int &micMute() const { return m_micMute; }
    int activationDataState() const { return m_activationState; }
    int lockDataState() const { return m_pinCountState; }
    int registerDataState() const { return m_registerStateState; }
    const int &activationState() const { return m_activationState; }
    const int &pinCountState() const { return m_pinCountState; }
    const int &registerStateState() const { return m_registerStateState; }
    const int &networkOperatorState() const { return m_networkOperatorState; }
    const int &handsFreeState() const { return m_handsFreeState; }
    const STelStates &states() const { return m_states; }
    int micMuteState() const { return m_states.m_micMute; }
    int durationListState() const { return m_states.m_durationList; }
    const SDurationList &durations() const { return m_durations; }
    const int &disconnectReason() const { return m_disconnectReason; }
    int disconnectReasonState() const { return m_disconnectReasonState; }
    int callListState() const { return m_states.m_callList; }
    const SCallList &calls(int &state) const
    {
        state = m_states.m_callList;
        return m_calls;
    }
    int signalQualityState() const { return m_states.m_signalQuality; }
    void getSignalQualityState(int &state) const { state = m_states.m_signalQuality; }
    const SDialService &dialService() const { return m_dialService; }
    int dialServiceState() const { return m_dialServiceState; }
    const int &simIdState() const { return m_simIdState; }

    char m_0[100];
    SActivation m_activation;
    int m_74[3];
    SLockState m_lock;
    int m_signalQuality;
    SRegisterState m_registerState;
    SNetworkOperator m_networkOperator;
    int m_a8;
    SNetworkIdentifiers m_identifiers;
    SCallList m_calls;
    SDurationList m_durations;
    int m_disconnectReason;
    int m_handsFree;
    int m_micMute;
    char m_120[0x17c - 0x120];
    SDialService m_dialService;
    char m_188[0x1a4 - 0x188];
    int m_activationState;
    int m_pinCountState;
    int m_registerStateState;
    int m_disconnectReasonState;
    int m_networkOperatorState;
    int m_handsFreeState;
    STelStates m_states;
    int m_1d0;
    int m_simIdState;
    int m_1d8[3];
    int m_dialServiceState;
};

struct CBtData {
    const CHBString &deviceAddress() const { return m_deviceAddress; }
    const int &deviceType() const { return m_deviceType; }
    int deviceAddressState() const { return m_deviceAddressState; }
    int deviceTypeState() const { return m_deviceTypeState; }

    char m_0[0x68];
    CHBString m_deviceAddress;
    char m_6c[0x80 - 0x6c];
    int m_deviceType;
    int m_84;
    int m_deviceAddressState;
    int m_8c[2];
    int m_deviceTypeState;
};

class CCradleStub {
public:
    int requestVersion() __asm__("FUN_088250c4");
    int setBthsNumber(unsigned char number) __asm__("FUN_08825100");

    int m_0[7];
};

class CPrioStub {
public:
    void notify(unsigned id, int on) __asm__("FUN_0919cb6c");

    int m_0[7];
};

class CBtStub {
public:
    void notify(unsigned id, int on) __asm__("FUN_0913af84");
    void setSimState(const int &device, const int &state) __asm__("FUN_08825090");

    int m_0[5];
    CBtData *m_data;
    int m_18;

    const CBtData &data() const { return *m_data; }
};

class CTelStub {
public:
    const CTelData &data() const { return *m_data; }
    void notify(unsigned id, int on) __asm__("FUN_087309c8");
    int requestNetworkSearch() __asm__("FUN_08824cdc");
    int selectOperator(const CHBString &name, const int &mode) __asm__("FUN_08824c98");
    int dial(const CHBString &number, const int &callType) __asm__("FUN_08824d18");
    int enterCode(const int &type, const CHBString &code, const CHBString &newCode) __asm__("FUN_08824ef0");
    int changeCode(const int &type, const CHBString &newCode, const CHBString &code) __asm__("FUN_08824f38");
    void setMicMute(const int &mute) __asm__("FUN_08824e10");
    void setHandsFree(const int &mode) __asm__("FUN_08824ddc");
    int hold() __asm__("FUN_08824e44");
    int joinCalls() __asm__("FUN_08824e80");
    int acceptCall(const int &replace) __asm__("FUN_08824d5c");
    void callWaiting(const int &mode, unsigned char on) __asm__("FUN_08824f80");
    void clir(const int &mode) __asm__("FUN_0882501c");
    void callForward(const SCallForwardList &list) __asm__("FUN_08824fb4");
    void callBarring(const SCallBarringList &list) __asm__("FUN_08824fe8");
    int telPower(const int &on) __asm__("FUN_08825050");

    int m_0[5];
    CTelData *m_data;
    int m_18;
};

struct CBthsApiAccess {
    int bthsId() const { return m_bthsId; }
    CBthsApi *api() const { return m_api; }

    void processEvent(const CBthsTimerEvent &event) __asm__("FUN_08fbb8d4");
    int open(unsigned char bthsId, const CHBString &name) __asm__("FUN_08fbb990");
    int startUpdate(CBthsUpdate *update) __asm__("FUN_08fbd140");

    int m_0[5];
    unsigned char m_bthsId;
    int m_18[2];
    CBthsApi *m_api;
};

struct CBthsRequest {
    unsigned char m_durationUpdates;
    unsigned char m_bthsNumber;
    int m_userData;
    int m_state;
    unsigned char m_dialId;
    int m_maxOperators;
    int m_audioRequest;
    CBthsTimer *m_timer;
    CBthsTimer *m_serviceTimer;
    unsigned m_testState;
    int m_started;
    int m_powerState;
};

class SDeviceList {
public:
    SDeviceList(const SDeviceList &other);
    ~SDeviceList();
    SDeviceList &operator=(const SDeviceList &other) __asm__("FUN_080d6bd4");
    int count() const { return m_count; }
    const unsigned &operator[](int i) const __asm__("FUN_0806baf8");

    int m_count;
    int m_capacity;
    unsigned *m_data;
    unsigned m_default;
};

class SProfileList {
public:
    SProfileList(const SProfileList &other);
    ~SProfileList();
    SProfileList &operator=(const SProfileList &other) __asm__("FUN_080b1208");

    int m_0[4];
};

struct SVersionInfo {
    SVersionInfo(const SVersionInfo &other);
    ~SVersionInfo();
    SVersionInfo &operator=(const SVersionInfo &other)
    {
        m_0 = other.m_0;
        m_text4 = other.m_text4;
        m_text8 = other.m_text8;
        m_textC = other.m_textC;
        m_text10 = other.m_text10;
        m_text14 = other.m_text14;
        m_text18 = other.m_text18;
        m_text1c = other.m_text1c;
        m_text20 = other.m_text20;
        m_devices = other.m_devices;
        m_profiles = other.m_profiles;
        m_services = other.m_services;
        return *this;
    }

    int m_0;
    CHBString m_text4;
    CHBString m_text8;
    CHBString m_textC;
    CHBString m_text10;
    CHBString m_text14;
    CHBString m_text18;
    CHBString m_text1c;
    CHBString m_text20;
    SDeviceList m_devices;
    SProfileList m_profiles;
    SDeviceList m_services;
};

class CBthsUpdate {
public:
    void init() __asm__("FUN_0882fd60");
};

class CPersistenceStub {
public:
    void notify(unsigned id, int on) __asm__("FUN_08718b30");

    int m_0[7];
};

class CTelephonyRequestStub {
public:
    void notify(unsigned id, int on) __asm__("FUN_091b52e8");

    int m_0[7];
};

class CByteList {
public:
    unsigned count() const { return m_count; }
    const char &operator[](int i) const __asm__("FUN_0832be04");

    unsigned m_count;
};

class CBthsPersistence {
public:
    void start() __asm__("FUN_0882f644");
    void stop() __asm__("FUN_0882f6ec");
    void updateState() __asm__("FUN_0882f804");
    void requestLanguage() __asm__("FUN_0882f7bc");
    void responseReadBuffer(unsigned nameSpace, unsigned long long key, const CByteList &buffer, const int &error)
        __asm__("FUN_0882f958");

    CPersistenceStub m_persistence;
    CTelephonyRequestStub m_telephony;
    CBthsHmiCtrl *m_ctrl;
    CHBString m_language;
    int m_statesRequested;
};

class CBthsUpdater {
public:
    CBthsUpdater(int index, const SVersionInfo &version);

    int m_0[84];
    CBthsUpdate *m_update;
    char m_154[568 - 340];
};

struct CBthsPhoneState {
    int m_localSimState;
    int m_simState;
    int m_inconsistent;
    int m_lockState;
    int m_callActive;
};

struct CBthsInfo {
    CBthsInfo(const CBthsInfo &other);
    ~CBthsInfo();
    CBthsInfo();
    CHBString m_serialNumber;
    CHBString m_partNumber;
    CHBString m_versionNumber;
    CHBString m_hardwareNumber;
    CHBString m_softwareVersion;
    CHBString m_systemName;
    CHBString m_name;
};

struct SNetworkProvider {
    CHBString m_shortName;
    CHBString m_longName;
    int m_mode;
};

enum ClirMode { CLIR_DEFAULT, CLIR_ON, CLIR_OFF };

enum CallWaitingMode { CALL_WAITING_OFF, CALL_WAITING_ON, CALL_WAITING_QUERY };

class CBthsHmiCtrl {
public:
    int onSwitchOn(int userData) __asm__("FUN_0882585c");
    int onCallWaiting(CallWaitingMode mode, int on, int userData) __asm__("FUN_08826bc0");
    int onCLIR(ClirMode mode, int userData) __asm__("FUN_08826ce8");
    int onResume(int userData) __asm__("FUN_08827000");
    int onHold(int userData) __asm__("FUN_088270dc");
    int onMPYReplace(int userData) __asm__("FUN_088271b8");
    int onMPYSwap(int userData) __asm__("FUN_0882729c");
    int onMPYConference(int userData) __asm__("FUN_08827378");
    int onAcceptCall(int userData) __asm__("FUN_08827454");
    int onReadOperatorList(int max, int userData) __asm__("FUN_08827cd4");
    void responsePhoneEnable(const int &res) __asm__("FUN_0882a570");
    void responseChangeCode(const int &type, const int &res) __asm__("FUN_0882a68c");
    void responseAcceptCall(const int &res) __asm__("FUN_0882a72c");
    void responseJoinCalls(const int &res) __asm__("FUN_0882a840");
    void responseSwapCalls(const int &res) __asm__("FUN_0882a924");
    void responseHangupCall(const int &res) __asm__("FUN_0882aa7c");
    void responseCLIR(const int &service, const int &mode, const int &res) __asm__("FUN_0882ab90");
    void responseServiceCode(const int &res) __asm__("FUN_0882acb4");
    void responseNetworkRegistration(const int &res) __asm__("FUN_0882ad8c");
    void responseTelPower(const int &res) __asm__("FUN_0882ae60");
    int onReadSIMID(int userData) __asm__("FUN_08825a1c");
    int onReadIMEI(int userData) __asm__("FUN_08825b40");
    int onSignalQuality(int userData) __asm__("FUN_08827dbc");
    int onRegisterState(int userData) __asm__("FUN_08827ee4");
    int onGetHandsFree(int userData) __asm__("FUN_08828018");
    int onGetPinCount(int userData) __asm__("FUN_088281a0");
    int onGetNetworkOperator(int userData) __asm__("FUN_0882b098");
    int onGetPowerState(int userData) __asm__("FUN_08829978");
    int onGetCallList(int userData) __asm__("FUN_0882d210");
    void onSignalQualityUpdate(const int &quality, const int &state) __asm__("FUN_08828478");
    void onRegisterStateUpdate(const SRegisterState &reg, const int &state) __asm__("FUN_08828560");
    void onHandsFreeModeUpdate(const int &mode, const int &state) __asm__("FUN_088286bc");
    void onMICMuteStateUpdate(const int &mute, const int &state) __asm__("FUN_0882885c");
    void onLockStateUpdate(const SLockState &lock, const int &state) __asm__("FUN_0882830c");
    void onNetworkProviderUpdate(const SNetworkProvider &provider, const int &state) __asm__("FUN_0882af8c");
    void onActivationStateUpdate(const int &activation, const int &state) __asm__("FUN_088295a4");
    void responseBthsInfo(const CHBString &bthsName, const CHBString &name) __asm__("FUN_088289cc");
    const CBthsInfo &ownInfo() const { return m_ownInfo; }
    int onSelectNetworkOperator(int mode, const CHBString &name, int userData) __asm__("FUN_08825ee8");
    int onDialNumber(const CHBString &number, int userData) __asm__("FUN_08825ff8");
    int onPhoneEnable(int type, const CHBString &code, int userData) __asm__("FUN_08827538");
    int onChangeUnlockCode(int type, const char *oldCode, const char *newCode, int userData) __asm__("FUN_088276a0");
    int onHandsFreeOnOff(int mode, int userData) __asm__("FUN_088278d0");
    int onMicMuteOnOff(int mute, int userData) __asm__("FUN_08827b34");
    void onRespAudio(int result) __asm__("FUN_088255b4");
    void requestSwitchAudio(const int &on) __asm__("FUN_0882541c");
    void responseSwitchAudio(const int &result) __asm__("FUN_0913ff98");
    int onPbkReadEntry(int book, int first, int count, int userData) __asm__("FUN_08828be4");
    int onSmsFolder(int a, int b, int userData) __asm__("FUN_088290fc");
    int onSmsFolderNext(int a, int b, int userData) __asm__("FUN_08829160");
    int onSmsRead(int a, int b, int c, int userData) __asm__("FUN_08829224");
    int onSmsReadNext(int a, int b, int c, int userData) __asm__("FUN_08829294");
    int onSmsDelete(int a, int b, int userData) __asm__("FUN_08829330");
    int onSmsStatus(int a, int b, int c, int userData) __asm__("FUN_088293c0");
    int convertPowerState(const int &activation, int &powerState) __asm__("FUN_08829540");
    int convertSimState(const int &activation, int &powerState) __asm__("FUN_08829aac");
    int onSetCradleState(int state, int userData) __asm__("FUN_0882c964");
    void onCallDurationListUpdate(const SDurationList &durations, const int &state) __asm__("FUN_0882cfb0");
    void onCallListUpdate(const SCallList &calls, const int &state) __asm__("FUN_0882d104");
    void responseNetworkSearch(const SOperatorList &operators, const int &res) __asm__("FUN_0882b6b0");
    void responseCallWaiting(const SServiceStateList &states, const int &res) __asm__("FUN_0882bd40");
    int addDurations(const SDurationList &durations, SApiCall *&calls, unsigned &count) __asm__("FUN_0882c5bc");
    int convertCalls(const SCallList &calls, SApiCall *&apiCalls, unsigned &count) __asm__("FUN_0882cb58");
    int onPbkRemoveEntries(SEntryIndexList &indices, int userData) __asm__("FUN_0882b2c4");
    int onPbkWriteEntry(const SPhoneBookEntry &entry, int userData) __asm__("FUN_0882e0d4");
    int onPbkInsertEntry(const SPhoneBookEntry &entry, int userData) __asm__("FUN_0882e134");
    void onNetworkIdentifiersUpdate(const SNetworkIdentifiers &identifiers, const int &state) __asm__("FUN_08825c64");
    int onGetStates(int userData) __asm__("FUN_08829750");
    void onActiveConnectionEvaluatedUpdate(const int &device, const int &state) __asm__("FUN_08829b28");
    int onSetSimState(int inserted, int userData) __asm__("FUN_08829dd4");
    void onEventBthsAvailable(int available) __asm__("FUN_0882a0a4");
    void responseFacilityLock(const SFacilityLockList &locks, const int &res) __asm__("FUN_0882b86c");
    void responseCallForward(const SCallForwardList &forwards, const int &res) __asm__("FUN_0882badc");
    void responseDialNumber(const int &res, const SServiceData &data) __asm__("FUN_0882bee4");
    int onCallForward(int condition, int mode, const char *number, int numberType, int service,
                      int time, int userData) __asm__("FUN_0882da08");
    int onCallBarring(int facility, int mode, const char *password, int service, int userData) __asm__("FUN_0882dd34");
    void startup(const unsigned char &bthsId) __asm__("FUN_088251ec");
    void onEventVersion(const SVersionInfo &version) __asm__("FUN_0882c788");
    void responseGetCradleCount(int count) __asm__("FUN_0882b44c");
    int isActive() __asm__("FUN_08828258");
    int convertRegisterState(const int &in, int &out) __asm__("FUN_08827e88");
    int convertHandsFree(const int &in, int &out) __asm__("FUN_08827fd4");
    int convertLockState(const int &in, int &out) __asm__("FUN_08828288");
    int convertOperatorMode(const int &mode) __asm__("FUN_0882af60");
    int convertResult(const int &res) __asm__("FUN_0882a42c");
    int releaseCalls(int type) __asm__("FUN_08825658");
    void processTimerEvent(const CBthsTimerEvent &event) __asm__("FUN_0882d2f4");
    int bthsId() const __asm__("FUN_08825314");
    void endRequest()
    {
        m_request.m_userData = 0;
        m_request.m_state = -1;
    }
    void notifyListeners(unsigned id) __asm__("FUN_0913fe90");
    void setServiceRequest(int active) __asm__("FUN_08826b20");

    virtual void w0();
    virtual void w1();
    virtual void w2();
    virtual void w3();
    virtual void sendCradleState(const int &state);
    virtual void bthsInfoEvent(const CBthsInfo &info);
    virtual void signalQualityEvent(int quality);
    virtual void bthsInfoReceived(const CHBString &name);
    virtual void w8(); virtual void w9(); virtual void w10(); virtual void w11(); virtual void w12();
    virtual void w13(); virtual void w14(); virtual void w15(); virtual void w16();
    virtual void w17(); virtual void w18(); virtual void w19(); virtual void w20();
    virtual void w21(); virtual void w22(); virtual void w23(); virtual void w24();
    virtual void w25(); virtual void w26(); virtual void w27(); virtual void w28();
    virtual void w29(); virtual void w30(); virtual void w31(); virtual void w32();
    virtual void w33(); virtual void w34(); virtual void w35(); virtual void w36();
    virtual void w37(); virtual void w38(); virtual void w39(); virtual int requestCallForward(int condition, int mode, const char *number, int numberType, int service, int time, int userData);
    virtual int disableCallForward(int condition, int service, int userData) __asm__("FUN_08826cac"); virtual void w42(); virtual void w43(); virtual void w44();
    virtual void w45(); virtual void w46(); virtual void w47(); virtual void w48();
    virtual void w49(); virtual void w50(); virtual void w51(); virtual void w52();
    virtual void w53(); virtual void w54(); virtual void w55(); virtual void w56();
    virtual void w57(); virtual void w58(); virtual int requestDial(int a, int b, const CHBString &number, int c, int d); virtual void w60();
    virtual void w61(); virtual void w62(); virtual void w63(); virtual void w64();
    virtual void w65(); virtual void w66(); virtual void w67(); virtual void w68();
    virtual void w69(); virtual void w70(); virtual void w71(); virtual void w72();
    virtual void w73(); virtual void w74(); virtual void w75(); virtual void w76();
    virtual void w77(); virtual void w78(); virtual void w79(); virtual void w80();
    virtual void w81(); virtual void w82(); virtual void w83(); virtual void w84();
    virtual void w85(); virtual void w86(); virtual void w87(); virtual void w88();
    virtual void w89(); virtual void w90(); virtual void w91(); virtual void w92();
    virtual void sendSignalQuality(const int &quality, const int &state);
    virtual void w94();
    virtual void sendRegisterState(const SRegistration &registration, const int &dataState);
    virtual void sendNetworkIdentifiers(const SNetworkIdentifiers &identifiers, const int &dataState);

    char m_4[0x6c - 4];
    int m_audioConnected;
    CBthsInfo m_ownInfo;
    char m_8c[8];
    int m_audioState;
    char m_98[0xa4 - 0x98];
    CTelStub m_stub;
    CBtStub m_btStub;
    CCradleStub m_cradle;
    CPrioStub m_prio;
    CBthsApiAccess m_access;
    char m_138[0x18c - 0x138];
    CBthsPhoneBook m_phoneBook;
    CBthsConverter m_converter;
    char m_49c[0x4ac - 0x49c];
    CBthsSms m_sms;
    CBthsUpdater *m_updater;
    CBthsPersistence m_persistence;
    CBthsRequest m_request;
    SVersionInfo m_version;
    CBthsPhoneState m_phoneState;
};

#endif
