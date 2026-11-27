#pragma interface

#include "CHBList.h"
#include "CHBString.h"
#include "CBTTasks.h"
#include "CEnumName.h"
#include "CBluetoothVariantCodingProviderImpl.h"
#include "CSPHPersistenceClientBase.h"
#include "CSPHCarServiceClientBase.h"

class CServiceList;
class C_09638914_464;

class CInterfaceVersion {
public:
    CInterfaceVersion(short major, short minor);

    short major;
    short minor;
    short patch;
};

struct CBTBthsInstance {
    CBTBthsInstance();

    CHBString address;
    int service;
};

struct CBTBthsDevice {
    CBTBthsDevice();
    CBTBthsDevice &operator=(const CBTBthsDevice &device) __asm__("FUN_0880cbfc");

    CHBString address;
    int removedByUser;
};

struct CBTPriorityObject {
    CBTPriorityObject();
    CBTPriorityObject(const CBTPriorityObject &object);
    ~CBTPriorityObject();
    CBTPriorityObject &operator=(const CBTPriorityObject &object) __asm__("FUN_0880b878");

    CHBString btPriorityName;
    int priority;
    int collisionGroup;
    int service;
    CHBString btDeviceAddress;
    char type;
};

struct CBTPriorityItem {
    CBTPriorityItem();
    CBTPriorityItem(const int &group, const CBTPriorityObject &object);
    ~CBTPriorityItem();
    CBTPriorityItem &operator=(const CBTPriorityItem &item) __asm__("FUN_0880b8c0");

    int collisionGroup;
    CBTPriorityObject object;
};

template <class T> struct CHBCompare {
    CHBCompare();
    CHBCompare(const CHBCompare &compare);
    int compare(const T &a, const T &b) const;
};

template <class T, class C> int hbLowerBound(const T *first, int n, const T &value, const C &compare);

template <class T, class C> class CHBSortedList {
public:
    CHBSortedList(int multi);
    ~CHBSortedList();
    int count() const { return m_list.m_count; }
    const T &operator[](int i) const;
    int find(const T &value) const;
    int insert(const T &value);
    void clear() { m_list.clear(); }

protected:
    CHBList<T> m_list;
    int m_multi;
    C m_compare;
};

class CBTPriorityMap : public CHBSortedList<CBTPriorityItem, CHBCompare<CBTPriorityItem> > {
public:
    CBTPriorityMap();
    ~CBTPriorityMap();
    void insert(const int &group, const CBTPriorityObject &object);
};

class CBluetoothPrioListHandler {
public:
    CBluetoothPrioListHandler();
    virtual ~CBluetoothPrioListHandler();
    int loadPrioList() __asm__("FUN_0880d7e0");
    CHBString getBthsBtDeviceAddress(unsigned char instId) __asm__("FUN_0880b6d0");
    int updateBTHSDeviceList(struct CBTInquiryResult &result, int restricted) __asm__("FUN_0880ce24");
    bool isBTHSDevice(const CHBString &address) __asm__("FUN_0880c800");
    int getBTHSInstID(const CHBString &address) __asm__("FUN_0880bbf0");
    void setPreferredBTHS(const CHBString &address) __asm__("FUN_0880b8e8");
    int allocateBTHSInstID(const CHBString &address, const int &service) __asm__("FUN_0880b95c");
    bool removeInstance(const CHBString &address) __asm__("FUN_0880bb3c");
    int getCollisiongroupByTelDevice(const int &telDevice) __asm__("FUN_0880c4f0");
    int getCollisiongroup_1(const int &service, const CHBString &address, const CHBString &name)
        __asm__("FUN_0880c5e4");
    int getPriority_2(const int &telDevice) __asm__("FUN_0880c350");
    int getPriority(const int &service, const CHBString &address, const CHBString &name) __asm__("FUN_0880c89c");
    void setRemovedByUser(const CHBString &address, const int &removed) __asm__("FUN_0880c750");

private:
    int parseConfigEntry(const char *pEntry) __asm__("FUN_0880bd40");
    void parseConfigLine(char *pLine) __asm__("FUN_0880be94");
    int getIdxOfPriorityName(const CHBString &name) __asm__("FUN_0880c1dc");
    int getPriority_3(const CHBString &name) __asm__("FUN_0880c2a4");
    int getCollisiongroup_2(const CHBString &name) __asm__("FUN_0880c434");
    void updatePriorityList(const CBTPriorityObject &object) __asm__("FUN_0880d280");
    int parsePrioListContent(const char *content) __asm__("FUN_0880d384");

    CHBList<CBTBthsDevice> mBthsDevices;
    CBTBthsInstance mRemoteInst2;
    CBTBthsInstance mRemoteInst1;
    CHBString mPreferredBTHS;
    CBTPriorityObject mObject;
    CBTPriorityMap mPriorityList;
};

class CBTDevice {
public:
    CBTDevice();
    CBTDevice(const CHBString &address);
    ~CBTDevice();
    CBTDevice &operator=(const CBTDevice &device) __asm__("FUN_08f6e78c");
    CHBString getAddress() const __asm__("FUN_08f6e854");

private:
    int m_0[5];
};

struct CBTProfileId {
    unsigned short uuid;
    unsigned short version;
    bool operator==(const CBTProfileId &id) const __asm__("FUN_08f6d3b4");
};

class CBTProfileList {
public:
    int count() const { return m_count; }
    CBTProfileId &operator[](int i) __asm__("FUN_08484010");
    int lastIndexOf(const CBTProfileId &id) const __asm__("FUN_087f8314");

private:
    int m_count;
    int m_capacity;
    CBTProfileId *m_data;
    CBTProfileId m_default;
};

struct CBTConnectionHistoryEntry {
    CBTDevice device;
    CBTProfileId profile;
};

class CBTConnectionHistory {
public:
    int count() const { return m_count; }
    CBTConnectionHistoryEntry &operator[](int i) __asm__("FUN_08483fd8");

private:
    int m_count;
    int m_data[2];
};

struct CBTServiceClass {
    int m_0;
    int id;
    int m_8;
};

class CBTClassOfDevice {
public:
    CBTClassOfDevice(const CBTClassOfDevice &cod);
    ~CBTClassOfDevice();
    unsigned value() const __asm__("FUN_08f6ee72");

private:
    unsigned m_value;
};

struct CBTDeviceRecord {
    CHBString name;
    CBTDevice device;
    CBTClassOfDevice classOfDevice;
    int m_1c;
    int m_20;
    CHBList<CBTServiceClass> serviceClasses;
    int m_3c;
    CHBList<CBTProfileId> profiles;
};

struct CBTInquiryResult {
    CHBString name;
    CBTDevice device;
    CBTClassOfDevice classOfDevice;
    int m_1c;
    int m_20;
    char m_24[0x40 - 0x24];
    CBTProfileList profiles;
    int profileStatus(int profile) __asm__("FUN_08f6ded0");
    CBTDeviceRecord &record() { return *(CBTDeviceRecord *)this; }
};

struct CBTLinkPolicy {
    CBTLinkPolicy(const CBTLinkPolicy &policy);
    ~CBTLinkPolicy();
    int masterSlave;
    int hold;
    int sniff;
    int park;
};

struct CBTPasskeyStatus {
    CBTPasskeyStatus();
    CBTPasskeyStatus(const CBTPasskeyStatus &status);
    ~CBTPasskeyStatus();
    CBTPasskeyStatus &operator=(const CBTPasskeyStatus &status) __asm__("FUN_08faff8c");
    int required;
    CBTDevice device;
    CHBString name;
};

struct CBTIncomingServiceRequest {
    CBTIncomingServiceRequest();
    ~CBTIncomingServiceRequest();
    CHBString btDeviceName;
    CHBString btDeviceAddress;
    int btService;
};

class CBTCompleteList {
public:
    CBTCompleteList();
    ~CBTCompleteList();
    CBTCompleteList &operator=(const CBTCompleteList &list) __asm__("FUN_08f6e4dc");

private:
    int m_0[23];
};

struct CSelfConnectionStep {
    int delay;
    int m_4;
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void stop() __asm__("FUN_08094a38");
    void start(int ms, int singleShot) __asm__("FUN_08094afc");
    int isActive() const { return m_12 != 0; }
    int operator==(const CHBTimer &timer) const __asm__("FUN_080949b0");

private:
    int m_0[3];
    int m_12;
};

#include "CBluetoothPrioManagementImpl.h"

struct CBTPasskeyResponse {
    CBTPasskeyResponse();
    ~CBTPasskeyResponse();
    CHBString btPasskey;
    CHBString btDeviceAddress;
    int btAuthenticationResponse;
};

class CBTTasksManager : public CHBTimerListener {
public:
    CBTTasksManager(CSGBluetooth *proxy, CBluetoothPresCtrl *presCtrl);
    virtual ~CBTTasksManager();
    CHBTimerListener *timerListener() __asm__("FUN_088029dc");
    unsigned append(CBTTask *task) __asm__("FUN_08806908");
    bool isRunning(int type) __asm__("FUN_08805f30");
    unsigned cancel(int type, int onlyPending) __asm__("FUN_088065c8");
    int vf12Of(unsigned id) __asm__("FUN_08805c58");
    unsigned findByTelDevice(int type, const int &telDevice, int start) __asm__("FUN_08805da8");
    int shutdown() __asm__("FUN_08802d2c");
    unsigned find(int type, const CHBString &address) __asm__("FUN_08805e80");
    int processEvent(const CSGEvent &event) __asm__("FUN_08806190");
    int processProxyEvent(const CSGEvent &event) __asm__("FUN_08806240");
    virtual void processTimerEvent(const CSGEvent &event) __asm__("FUN_088063f4");
    void startNextTask() __asm__("FUN_088062f0");
    int currentTaskType() __asm__("FUN_08805fe4");
    int currentTaskState() __asm__("FUN_08805ba8");
    CHBString currentTaskAddress() __asm__("FUN_08805bf0");
    unsigned currentTask() __asm__("FUN_08805f94");
    int abort(unsigned id, int onlyPending) __asm__("FUN_088064c8");
    int endTask(int index) __asm__("FUN_0880602c");
    unsigned find(int type, const CHBString &address, const int &service) __asm__("FUN_08805cd0");
    CServiceList findAll(int type, const int &service) __asm__("FUN_088066ec");

private:
    int m_16;
    int m_20;
    CHBList<CBTTask *> m_list;
    CSGBluetooth *m_proxy;
    CBluetoothPresCtrl *m_presCtrl;
    CHBTimer m_timeout;
    CHBTimer m_decoupledStart;
    unsigned m_nextId;
};

class CSGBluetooth {
public:
    static CSGBluetooth *attach(const char *name) __asm__("FUN_08fb28f4");
    void addListener(int event, C_09638914_464 *listener) __asm__("FUN_08fb2980");
    void removeListener(C_09638914_464 *listener) __asm__("FUN_08fb2994");
    void detach() __asm__("FUN_08fb2938");
    void requestSetUserFriendlyName(const CHBString &name) __asm__("FUN_08fb2e70");
    int requestGetCompleteList(C_09638914_464 *listener) __asm__("FUN_08fb30c0");
    int requestRemoveAuthentication(C_09638914_464 *listener, const CBTDevice &device) __asm__("FUN_08fb2c0c");
    void requestAbortSetPasskey() __asm__("FUN_08fb2b80");
    int requestRejectPasskey(C_09638914_464 *listener, const CBTDevice &device) __asm__("FUN_08fb2b1c");
    int requestSetPasskey(C_09638914_464 *listener, const CBTDevice &device, const CHBString &passkey, int trusted)
        __asm__("FUN_08fb2a98");
    int requestEnableBluetooth(C_09638914_464 *listener, int enable) __asm__("FUN_08fb2a48");
    int requestStartInquiry(C_09638914_464 *listener, unsigned char maxResponses, unsigned short length)
        __asm__("FUN_08fb2dcc");
    void requestSetInquiryMode(const int &mode) __asm__("FUN_08fb2eb4");
    void requestSetAccessibleMode(const int &mode) __asm__("FUN_08fb2eec");
    const CHBString &userFriendlyName() const { return m_userFriendlyName; }
    const int &accessibleMode() const { return m_accessibleMode; }
    const int &serviceAccepted() const { return m_serviceAccepted; }
    const int &serviceDisconnected() const { return m_serviceDisconnected; }
    const int &securityMode() const { return m_securityMode; }
    const int &inquiryState() const { return m_inquiryState; }
    const int &authenticationRemoved() const { return m_authenticationRemoved; }
    const int &btState() const { return m_btState; }
    const short &devicesFound() const { return m_devicesFound; }
    const int &btStatus() const { return m_btStatus; }
    const int &btStatusState() const { return m_btStatusState; }
    const CBTDevice &btDeviceAddress() const { return m_btDeviceAddress; }
    const int &btDeviceAddressState() const { return m_btDeviceAddressState; }
    const int &userFriendlyNameState() const { return m_userFriendlyNameState; }
    const int &accessibleModeState() const { return m_accessibleModeState; }
    const int &inquiryMode() const { return m_inquiryMode; }
    const int &inquiryModeState() const { return m_inquiryModeState; }
    const CBTClassOfDevice &classOfDevice() const { return m_classOfDevice; }
    const int &classOfDeviceState() const { return m_classOfDeviceState; }
    const CBTLinkPolicy &linkPolicy() const { return m_linkPolicy; }
    const int &linkPolicyState() const { return m_linkPolicyState; }
    const CBTLinkPolicy &defaultLinkPolicy() const { return m_defaultLinkPolicy; }
    const int &defaultLinkPolicyState() const { return m_defaultLinkPolicyState; }
    const CBTPasskeyStatus &passkeyStatus() const { return m_passkeyStatus; }
    const int &passkeyStatusState() const { return m_passkeyStatusState; }
    const CBTCompleteList &completeList() const { return m_completeList; }
    const int &completeListState() const { return m_completeListState; }
    CBTInquiryResult &inquiryResult() { return m_inquiryResult; }
    const int &inquiryResultState() const { return m_inquiryResultState; }
    const int &typeOfUpdate() const { return m_typeOfUpdate; }
    const CBTDevice &serviceRequestDevice() const { return m_serviceRequestDevice; }
    const unsigned short &serviceRequestUuid() const { return m_serviceRequestUuid; }
    const int &serviceRequestPending() const { return m_serviceRequestPending; }
    const int &serviceRequestState() const { return m_serviceRequestState; }
    const int &connectResultValid() const { return m_connectResultValid; }
    const int &disconnectResultValid() const { return m_disconnectResultValid; }
    const int &serviceConnected() const { return m_serviceConnected; }
    const int &connectError() const { return m_connectError; }
    void requestSetSecurityMode(const int &mode) __asm__("FUN_08fb2f24");
    void requestAbortInquiry(const int &mode) __asm__("FUN_08fb2e38");
    int requestDisconnectService(C_09638914_464 *listener, const int &serviceClass, unsigned char instance)
        __asm__("FUN_08fb3238");
    int requestAnswerServiceRequest(C_09638914_464 *listener, const CBTDevice &device, const int &serviceClass,
                                    unsigned char instance, const int &answer) __asm__("FUN_08fb3108");
    int requestConnectService(C_09638914_464 *listener, const CBTDevice &device, const unsigned short &uuid,
                              const int &serviceClass, unsigned char instance) __asm__("FUN_08fb3198");

private:
    friend class CBTTaskInquiry;
    char m_0[0x64];
    int m_btStatus;
    CBTDevice m_btDeviceAddress;
    int m_inquiryMode;
    CHBString m_userFriendlyName;
    CBTClassOfDevice m_classOfDevice;
    int m_accessibleMode;
    int m_securityMode;
    CBTLinkPolicy m_linkPolicy;
    CBTLinkPolicy m_defaultLinkPolicy;
    char m_b0[0xe8 - 0xb0];
    CBTPasskeyStatus m_passkeyStatus;
    int m_inquiryModeState;
    int m_btDeviceAddressState;
    int m_userFriendlyNameState;
    int m_accessibleModeState;
    int m_114;
    int m_defaultLinkPolicyState;
    int m_linkPolicyState;
    int m_120;
    int m_btStatusState;
    int m_classOfDeviceState;
    int m_12c[2];
    int m_passkeyStatusState;
    int m_inquiryState;
    int m_completeListState;
    int m_inquiryResultState;
    char m_144[0x168 - 0x144];
    int m_serviceRequestState;
    int m_16c;
    int m_connectResultValid;
    int m_disconnectResultValid;
    char m_178[0x198 - 0x178];
    int m_btState;
    char m_19c[0x1a8 - 0x19c];
    int m_authenticationRemoved;
    int m_serviceConnected;
    int m_serviceDisconnected;
    char m_1b4[0x1b8 - 0x1b4];
    short m_devicesFound;
    char m_1ba[0x1c0 - 0x1ba];
    CBTCompleteList m_completeList;
    CBTInquiryResult m_inquiryResult;
    int m_typeOfUpdate;
    CBTDevice m_serviceRequestDevice;
    unsigned short m_serviceRequestUuid;
    int m_serviceRequestPending;
    int m_serviceAccepted;
    int m_connectError;
};

class CBTPersistenceData : public CHBClient_0871a370 {
public:
    CBTPersistenceData();
    virtual ~CBTPersistenceData();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0880afc0");
    void saveUserFriendlyName(const CHBString &name) __asm__("FUN_0880b184");
    CHBString getUserFriendlyName() __asm__("FUN_0880ac08");
    void shutdown() __asm__("FUN_087f40de");
    void setBTEnabled(int enabled) __asm__("FUN_0880a9a0");
    int isBTEnabled() __asm__("FUN_0880a8f0");
    CHBString getPreferredBTHS() __asm__("FUN_0880a9b0");
    void savePreferredBTHS(const CHBString &address) __asm__("FUN_0880aff8");
    int isBTAllowed() __asm__("FUN_0880a948");
    void saveBTState(int on) __asm__("FUN_0880a758");
    void loadHFPAllowed() __asm__("FUN_0880a7e8");
    void loadBTAllowed() __asm__("FUN_0880a840");
    void loadBTState() __asm__("FUN_0880a898");
    void loadPreferredBTHS() __asm__("FUN_0880aa68");
    void loadUserFriendlyName() __asm__("FUN_0880aac0");
    void eventHandler(const CSGEvent &event) __asm__("FUN_0880ac74");

private:
    void logEvent(const char *text) __asm__("FUN_0880a718");

    CHBString mUserFriendlyName;
    CHBString mPreferredBTHS;
    int mBTState;
    int mBTAllowed;
    int mHFPAllowed;
    int m_shutdown;
    CSPHPersistenceClientBaseBroker *m_persistence;
};

class CBTSDPRecord {
public:
    CBTSDPRecord();
    ~CBTSDPRecord();
    CBTSDPRecord &operator=(const CBTSDPRecord &r) __asm__("FUN_0848921e");

    unsigned short uuid;
    int m_4;
};

class CBTSDPRecordList {
public:
    CBTSDPRecordList();
    ~CBTSDPRecordList();
    void append(const CBTSDPRecord &record) __asm__("FUN_0848126c");
    CBTSDPRecord &at(int i) __asm__("FUN_08483fa0");
    int count() const { return m_count; }
    CBTSDPRecord &operator[](int i) __asm__("FUN_084806a8");
    CBTSDPRecordList &operator=(const CBTSDPRecordList &l) __asm__("FUN_08489fe8");

private:
    int m_count;
    int m_4;
    CBTSDPRecord *m_data;
    CBTSDPRecord m_default;
};

class CBTTaskSetSDPRecords : public CBTTask {
public:
    CBTTaskSetSDPRecords(const CBTSDPRecordList &records);
    virtual bool taskStart() __asm__("FUN_08805860");
    virtual bool processEvent(const CSGEvent &event) __asm__("FUN_088058e0");
    virtual const char *toString() __asm__("FUN_08805a60");

private:
    CBTSDPRecordList m_records;
};

struct CBTServiceInfo {
    CBTServiceInfo();
    ~CBTServiceInfo();
    CBTServiceInfo &operator=(const CBTServiceInfo &info) __asm__("FUN_09075340");

    CHBString address;
    int service;
    int state;
    int m_12;
    CHBString role;
};

typedef CHBList<CBTServiceInfo> CBTServiceList;

class CBTPairedDevice;

class CHBStringList {
public:
    CHBStringList();
    ~CHBStringList();
    int count() const { return m_count; }
    void append(const CHBString &s) __asm__("FUN_08064d54");
    int indexOf(const CHBString &s) const __asm__("FUN_080af8b8");
    CHBString &operator[](int i) __asm__("FUN_080643b4");
    void clear() __asm__("FUN_0806e1c4");

private:
    int m_count;
    int m_data[3];
};

class CServiceList {
public:
    CServiceList();
    ~CServiceList();
    int count() const { return m_data[0]; }
    int &operator[](int i) __asm__("FUN_0806baf8");
    void append(const int &value) __asm__("FUN_0806bec8");
    void resize(int n, const int &fill) __asm__("FUN_0814b1e0");

private:
    int m_data[4];
};

struct CBTDiscoveredDevice {
    CBTDiscoveredDevice();
    CBTDiscoveredDevice(const CBTDiscoveredDevice &d);
    ~CBTDiscoveredDevice();
    CBTDiscoveredDevice &operator=(const CBTDiscoveredDevice &d) __asm__("FUN_09075624");

    CHBString m_0;
    CHBString address;
    CHBString name;
    CServiceList btServiceList;
};

class CBTPairedDevice {
public:
    CBTPairedDevice();
    CBTPairedDevice(const CBTPairedDevice &d);
    ~CBTPairedDevice();
    CBTPairedDevice &operator=(const CBTPairedDevice &d) __asm__("FUN_0907547c");

    CHBString m_0;
    CHBString address;
    CHBString m_8;
    int m_12[3];
};

typedef CHBList<CBTPairedDevice> CBTPairedDeviceList;

typedef CHBList<CBTDiscoveredDevice> CBTDiscoveredDeviceList;

struct CReconnectElement {
    CReconnectElement();
    CReconnectElement &operator=(const CReconnectElement &element) __asm__("FUN_0880f6c8");
    CHBString address;
    int service;
};

typedef CHBList<CReconnectElement> CReconnectElementList;
typedef CHBList<CBTConnectionHistoryEntry> CBTConnectionHistoryList;

class CReconnectListHandler {
public:
    CReconnectListHandler();
    virtual ~CReconnectListHandler();
    int fetchReconnectingServices() __asm__("FUN_0880f968");
    void logAll() __asm__("FUN_0880fbb0");
    int getLRUHeadset(CHBString &address) __asm__("FUN_0880fc70");
    bool getNextValidElement(CReconnectElement &element) __asm__("FUN_08810220");
    void deleteElement(const CHBString &address, const int &services) __asm__("FUN_088104f8");
    void removeUntrustedDevices() __asm__("FUN_08810660");
    void reconnectListsRemove(int mask) __asm__("FUN_088106e8");
    void deleteAllReconnectTasks() __asm__("FUN_08810a80");
    void removeFromReconnectLists(const CHBString &address, const int &service) __asm__("FUN_08810b04");
    void addReconnectTask(const CHBString &address, const int &service) __asm__("FUN_08810dc4");
    void reconnectListsRestore(int mask) __asm__("FUN_088110e8");
    int isFirstReconnectStage() __asm__("FUN_088096e0");
    int isFirstReconnectAttempt() __asm__("FUN_088096f8");

private:
    void nextReconnectStage() __asm__("FUN_0880f6f0");
    void logReconnectLists() __asm__("FUN_0880fa30");
    bool getNextListElement(const CReconnectElementList &list, int &index, CReconnectElement &element, int &listEnd)
        __asm__("FUN_0880fe38");
    bool getNextElement31Loop(CReconnectElement &element) __asm__("FUN_0880ff00");
    bool getNextElement32Loop(CReconnectElement &element) __asm__("FUN_0880ffc4");
    bool getNextElement3X31(CReconnectElement &element) __asm__("FUN_08810088");
    bool getNextElementHighPrio(CReconnectElement &element) __asm__("FUN_08810144");
    void deleteElement(const CHBString &address, const unsigned &services, CReconnectElementList &list, int &index)
        __asm__("FUN_08810408");
    void removeUntrustedDevices(CReconnectElementList &list, int &index) __asm__("FUN_088105b4");

    CBTConnectionHistoryList mHistory;
    CHBList<CBTPairedDevice> mTrustedDevices;
    int mCounter;
    int mCurrentList;
    unsigned mReconnectStage;
    CReconnectElementList mList1;
    int mIndex1;
    CReconnectElementList mList2;
    int mIndex2;
    CReconnectElementList mList31;
    int mIndex31;
    CReconnectElementList mList32;
    int mIndex32;
};

class CBTReconnect : public CHBTimerListener {
public:
    CBTReconnect(CBluetoothPresCtrl *presCtrl);
    virtual ~CBTReconnect();
    virtual void processTimerEvent(const CSGEvent &event) __asm__("FUN_08809fd8");
    void setTrustedDevices(const CHBList<CBTPairedDevice> &devices) __asm__("FUN_0880a310");
    void onSimStateValidChanged() __asm__("FUN_08809c04");
    void handleBtConnectionLost(const CHBString &address, const int &service) __asm__("FUN_08809c48");
    void setSContactOn(int on) __asm__("FUN_087f40f0");
    void reconnectListsRemove(int mask) __asm__("FUN_088097e4");
    int indicator() __asm__("FUN_0880983c");
    int getLRUHeadset(CHBString &address) __asm__("FUN_08809d64");
    int reconnectListsRestore(int mask) __asm__("FUN_08809988");
    void stopReconnect(int keep) __asm__("FUN_08809774");
    unsigned postponeReconnect() __asm__("FUN_08809b68");
    void setConnectionHistory(CBTConnectionHistory &history) __asm__("FUN_0880a2e0");
    int isReconnectTask(unsigned task) __asm__("FUN_0880a050");
    void updateReconnectLists(const CHBString &address, const int &service, unsigned taskID, int success, int result)
        __asm__("FUN_08809a60");
    void logAll() __asm__("FUN_0880a0c4");

private:
    void stopReconnectTimer(int notify) __asm__("FUN_08809710");
    void startReconnectTimer(int reason) __asm__("FUN_08809854");
    int startNextValidReconnectTask() __asm__("FUN_08809d94");
    void restartReconnect() __asm__("FUN_08809f40");

    int mbSContactOn;
    int mReconnectState;
    unsigned mReconnectionTaskID;
    CHBString m_address;
    int m_service;
    CReconnectListHandler mLists;
    CHBTimer mReconnectTimer;
    CBluetoothPresCtrl *m_presCtrl;
};

class CSGOnOffListener {
public:
    CSGOnOffListener();
    virtual ~CSGOnOffListener();
    virtual void processOnOffEvent(const CSGEvent &event) = 0;

private:
    int m_4[3];
};

class CSGOnOff {
public:
    static CSGOnOff *attach(const char *name) __asm__("FUN_0876b654");
    void release() __asm__("FUN_0876b6c8");
    void request(int id, CSGOnOffListener *listener) __asm__("FUN_0876b728");
    void detach(CSGOnOffListener *listener) __asm__("FUN_0876b750");
    const int &state() const { return m_state; }
    const int &mmiState() const { return mMMIState; }
    int stateValidity() const { return m_stateValidity; }

private:
    char m_0[116];
    int m_state;
    int mMMIState;
    char m_124[48];
    int m_stateValidity;
};

class CSPHPowerManagementListener {
public:
    CSPHPowerManagementListener();
    virtual ~CSPHPowerManagementListener();
    virtual void processPowerManagementEvent(const CSGEvent &event) = 0;

private:
    int m_4[3];
};

class CSPHPowerManagement {
public:
    static CSPHPowerManagement *attach(const char *name) __asm__("FUN_0919d270");
    void release() __asm__("FUN_0919d2e4");
    void request(int id, CSPHPowerManagementListener *listener) __asm__("FUN_0919d344");
    void detach(CSPHPowerManagementListener *listener) __asm__("FUN_0919d36c");
    const int &state() const { return m_state; }

private:
    char m_0[100];
    int m_state;
};

class CVehicleIdentificationNumber {
public:
    int count() const { return m_count; }
    const char &operator[](int i) const __asm__("FUN_08085ec0");

private:
    int m_count;
};

class CBTCarInfoNotificationHandler : public CSPHCarServiceClientBase,
                                      public CSGOnOffListener,
                                      public CSPHPowerManagementListener {
public:
    CBTCarInfoNotificationHandler(CBluetoothPresCtrl *presCtrl);
    virtual ~CBTCarInfoNotificationHandler();
    virtual void onVINUpdate(const CVehicleIdentificationNumber &vin, const int &validity) __asm__("FUN_08809478");
    virtual void onClampSignalUpdate(const int &clampS, const int &validity) __asm__("FUN_08809310");
    virtual void processOnOffEvent(const CSGEvent &event) __asm__("FUN_08809194");
    virtual void processPowerManagementEvent(const CSGEvent &event) __asm__("FUN_0880924c");
    bool isNormalOperation() __asm__("FUN_088093e8");
    CHBString getVIN() const __asm__("FUN_087f4100");

private:
    CBluetoothPresCtrl *m_presCtrl;
    CSGOnOff *m_onOff;
    CSPHPowerManagement *m_powerManagement;
    int mbSContactOn;
    int mbPowerOn;
    CHBString m_vin;
};

class CCallListValue {
public:
    int size() const { return m_size; }

private:
    int m_size;
};

struct CBTPasskeyRequest {
    CBTPasskeyRequest();
    ~CBTPasskeyRequest();
    CBTPasskeyRequest &operator=(const CBTPasskeyRequest &request) __asm__("FUN_0880786c");
    CHBString address;
    CHBString passkey;
};

struct CBTPairingRequest {
    CBTPairingRequest();
    ~CBTPairingRequest();
    int state;
    CHBString address;
    CHBString name;
    CHBString passkey;
};

class C_099d3570 {
public:
    static C_099d3570 *attach(const char *name) __asm__("FUN_09140684");
    void setInstance(int instance) __asm__("FUN_091407a0");
    void detach() __asm__("FUN_091406c8");
};

class CHandleList {
public:
    CHandleList();
    ~CHandleList();
    int count() const { return m_count; }
    int &operator[](int i) __asm__("FUN_08073230");
    void append(const int &value) __asm__("FUN_0806dfe8");
    void resize(int n, const int &fill) __asm__("FUN_0806de7c");

private:
    int m_count;
    int m_data[3];
};

class CBthsCradle : public CHBTimerListener, public CSPHPersistenceClientBase {
public:
    CBthsCradle(CBluetoothPresCtrl *presCtrl);
    virtual ~CBthsCradle();
    virtual void processEvent(const CSGEvent &event) __asm__("FUN_088088f8");
    virtual void responseReadInt(int nameSpace, long long key, int value, const int &error) __asm__("FUN_08807994");
    virtual void switchOn() __asm__("FUN_08807d24");
    virtual void responseVBatt(unsigned value) __asm__("FUN_08808400");
    virtual void responseCradleCount(unsigned value) __asm__("FUN_0880834c");
    void getBthsInCradleCount(int handle) __asm__("FUN_08807e78");
    void getCradleCount(int handle) __asm__("FUN_08807f08");
    void onIoctrlError() __asm__("FUN_08807f98");
    int getBthsCount() __asm__("FUN_087f40cc");
    void onBthsConnected(const CHBString &address, unsigned short connectedBths) __asm__("FUN_08808674");
    bool isAutopairingRunning() __asm__("FUN_088075c4");
    const CBTPasskeyRequest *onPasskeyResp(const CHBString &address) __asm__("FUN_088078a0");
    const CBTPasskeyRequest *onPasskeyReq(const CHBString &address) __asm__("FUN_08807780");
    int addAutopairingRequest(int handle) __asm__("FUN_08807e54");
    int onIoctrlResponse(int value) __asm__("FUN_08808488");
    int requestBthsAutopairing(int handle, const char *address, const char *passkey, unsigned short connected)
        __asm__("FUN_08808a14");

private:
    void parseAddress(const char *text, unsigned char *out) __asm__("FUN_08807654");
    int parseHex(const char *text, int count, unsigned char *out) __asm__("FUN_088076f0");
    unsigned difference(unsigned a, unsigned b) __asm__("FUN_088079e8");
    int getCounts(unsigned adHuc, unsigned vBatt) __asm__("FUN_08807a04");
    void requestMeassurement(unsigned mask) __asm__("FUN_08807da0");
    int meassurementFsm() __asm__("FUN_0880814c");
    int startAutopairing() __asm__("FUN_08808700");

    CBluetoothPresCtrl *m_presCtrl;
    CHBTimer mTimerCradle;
    unsigned short mCountExpected;
    unsigned short mConnectedBths;
    unsigned short mRetrailCounter;
    unsigned short mMeassurementCounter;
    unsigned short mSequence;
    CHBString mPassKey;
    CBTPasskeyRequest mCurrentPasskeyReq;
    CBTPasskeyRequest mPendingPasskeyReq;
    CHBString mBtDevAddress;
    unsigned short mIsMeassurementRunning;
    int mTimerRunning;
    int mAutopairingState;
    int mWaitForPowerUp;
    CHandleList mAutopairingRequests;
    CHandleList mCradleCountRequests;
    CHandleList mBthsCountRequests;
    int mMeassurementCount;
    unsigned mCradleCount;
    unsigned mBthsCount;
    unsigned mVBatt;
    unsigned mAdIndex;
    unsigned mAd[2];
};

class CTelActivationState {
public:
    CTelActivationState(const CTelActivationState &s);
    ~CTelActivationState();

    int value;
    int m_4;
    int m_8;
    CHBString m_12;
};

struct CSPHTelephonyBroker {
    char m_0[100];
    CTelActivationState activationState;
    char m_74[0x1a4 - 0x74];
    int telState;
    char m_1a8[0x1c8 - 0x1a8];
    int state;
};

class CSPHBluetoothStub {
public:
    CSPHBluetoothStub();
    virtual ~CSPHBluetoothStub();
    virtual void vf2_099d2944() __asm__("FUN_09135bdc");
    virtual CInterfaceVersion getInterfaceVersion() __asm__("FUN_09133f8c");
    virtual void setAccessibleMode(const unsigned &mode) __asm__("FUN_09135720");
    virtual void setBTState(const int &state) __asm__("FUN_091356e0");
    virtual void setDiscoveredDevices(const CBTDiscoveredDevice &device) __asm__("FUN_091356b4");
    virtual void setTranslate(const CBTServiceList &services) __asm__("FUN_09135684");
    virtual void setTrustedDevices(const CBTPairedDeviceList &devices) __asm__("FUN_09135760");
    virtual void setPasskeyState(const int &state) __asm__("FUN_09135654");
    virtual void vf10_099d2944() __asm__("FUN_09135624");
    virtual void setUserFriendlyName(const CHBString &name) __asm__("FUN_091355c4");
    virtual void setReconnectIndicator(int services) __asm__("FUN_09135588");
    virtual void setIncomingServiceRequest(const CBTIncomingServiceRequest &request) __asm__("FUN_09135558");
    virtual void setSupportedBTProfiles(int profiles) __asm__("FUN_09135538");
    virtual void setCurrentSDPRecord(int record) __asm__("FUN_091354fc");
    virtual void vf16_099d2944() __asm__("FUN_0913549c");
    virtual void requestSetAccessibleMode(const int &mode) = 0;
    virtual void requestConnectService(const CHBString &address, const int &service) = 0;
    virtual void requestAbortConnectService(const CHBString &address) = 0;
    virtual void requestDisconnectService_1(const CHBString &address, const int &service) = 0;
    virtual void requestGetServices(const CHBString &address) = 0;
    virtual void requestInquiry(const unsigned &length, const int &responses, const int &mode) = 0;
    virtual void requestAbortInquiry() = 0;
    virtual void requestPasskeyResponse(const CHBString &passkey, const CHBString &address, const int &response, const int &trustMode) = 0;
    virtual void requestRemoveAuthentication(const CHBString &address) = 0;
    virtual void requestSetUserFriendlyName(const CHBString &name) = 0;
    virtual void requestSwitchBTState(const int &target) = 0;
    virtual void requestReconnectAbort() = 0;
    virtual void requestReconnectContinue() = 0;
    virtual void requestRestoreFactorySettings() = 0;
    virtual void requestAcceptIncomingServiceRequest(const CHBString &address, const int &service, const int &accept) = 0;
    virtual void requestSetCurrentSDPRecord(const int &record) = 0;
    virtual void responseConnectService(const CHBString &address, const CHBString &name, const int &service, const int &result) __asm__("FUN_09134f2c");
    virtual void responseAbortConnectService(const int &result) __asm__("FUN_09134e94");
    virtual void responseDisconnectService(const CHBString &address, const int &service, const int &result) __asm__("FUN_09134dd4");
    virtual void responseGetServices(const CHBString &address, const CHBString &name, const CServiceList &services, const int &result) __asm__("FUN_09134cf4");
    virtual void responseInquiry(const int &count, const int &result) __asm__("FUN_09134c4c");
    virtual void responseAbortInquiry(const int &result) __asm__("FUN_09134bb4");
    virtual void responsePasskeyResponse(const CHBString &address, const CHBString &name, const int &result) __asm__("FUN_09134aec");
    virtual void responseRemoveAuthentication(const CHBString &address, const CHBString &name, const int &result) __asm__("FUN_09134a24");
    virtual void responseSwitchBTState(const int &result) __asm__("FUN_0913498c");
    virtual void vf42_099d2944(const int &result) __asm__("FUN_091348f4");
    virtual void responseReconnectContinue(const int &result) __asm__("FUN_0913485c");
    virtual void responseRestoreFactorySettings(const int &result) __asm__("FUN_091347c4");
    virtual void responseAcceptIncomingServiceRequest(const int &result) __asm__("FUN_0913472c");
    virtual void responseSetCurrentSDPRecord(const int &result) __asm__("FUN_09134694");
    virtual void vf47_099d2944() __asm__("FUN_087f4094");
    virtual void vf48_099d2944() __asm__("FUN_087f40a2");
    const int &getCurrentSDPRecord() const { return m_currentSDPRecord; }
    const int &getBTState() const { return m_btState; }

protected:
    int m_4[27];
    int m_btState;
    int m_74[36];
    int m_104;
    int m_currentSDPRecord;
    int m_10c[16];
};

class CSPHBtPresCtrlStub {
public:
    CSPHBtPresCtrlStub();
    virtual ~CSPHBtPresCtrlStub();
    virtual void vf2_PHBtPresCtrlStub() __asm__("FUN_091395f0");
    virtual CInterfaceVersion getInterfaceVersion() __asm__("FUN_09138a30");
    virtual void vf4_PHBtPresCtrlStub() __asm__("FUN_09139384");
    virtual void setBtDeviceAddress(const CHBString &address) __asm__("FUN_09139328");
    virtual void setShutdownState(const int &state) __asm__("FUN_09139304");
    virtual void vf7_PHBtPresCtrlStub() = 0;
    virtual void requestGetBthsInCradleCount() = 0;
    virtual void requestGetCradleCount() = 0;
    virtual void requestDisableHFPIfNoCradle() = 0;
    virtual void vf11_PHBtPresCtrlStub(const int &mode) = 0;
    virtual void vf12_PHBtPresCtrlStub(const unsigned char &instId) = 0;
    virtual void requestEnableBT(const int &enable) = 0;
    virtual void requestDisconnectService_2(const int &service) = 0;
    virtual void requestBthsCheckConnection() = 0;
    virtual void requestShutdown() = 0;
    virtual void requestForceShutdown(const int &timeout) = 0;
    virtual void vf18_PHBtPresCtrlStub() __asm__("FUN_09139148");
    virtual void responseGetBthsInCradleCount(const unsigned char &count) __asm__("FUN_091390b4");
    virtual void responseGetCradleCount(const unsigned char &count) __asm__("FUN_09139020");
    virtual void vf21_PHBtPresCtrlStub() __asm__("FUN_09138f8c");
    virtual void vf22_PHBtPresCtrlStub(const CHBString &address, const CHBString &name, const int &services) __asm__("FUN_09138ed0");
    virtual void responseEnableBT(const int &result) __asm__("FUN_09138e3c");
    virtual void responseDisconnectService_2(const int &service, const int &result) __asm__("FUN_09138d9c");
    virtual void responseShutdown(const int &result) __asm__("FUN_09138d08");
    virtual void vf26_PHBtPresCtrlStub() __asm__("FUN_087f40b0");
    virtual void vf27_PHBtPresCtrlStub() __asm__("FUN_087f40be");
    int deferRequest() __asm__("FUN_0806fb00");
    void responseBthsAutopairing(const unsigned char &count) __asm__("FUN_09139148");
    const CHBString &getBthsAddress() const { return m_bthsAddress; }
    const int &getShutdownState() const { return m_shutdown; }
    void resumeRequest(int handle) __asm__("FUN_0806f7f0");

protected:
    int m_data[27];
    CHBString m_bthsAddress;
    int m_shutdown;
    int m_78[3];
};

class C_09638914_464 {
public:
    C_09638914_464();
    virtual ~C_09638914_464();
    virtual void SGBluetoothProcessEvent(const CSGEvent &event) = 0;

protected:
    int m_data[3];
};

class C_09638914_480 {
public:
    C_09638914_480();
    virtual ~C_09638914_480();

protected:
    int m_data[4];
};

class C_09638914_500 {
public:
    C_09638914_500();
    virtual ~C_09638914_500();
    virtual void processEvent(const CSGEvent &event) = 0;

protected:
    int m_data[3];
};

class CBTSDPRecordList;
class CSGBluetoothDeviceClientBase;

class CSGBluetoothDeviceBroker {
public:
    int requestSetEnabledServices(CSGBluetoothDeviceClientBase *client, const CBTSDPRecordList &records) __asm__("FUN_0848ac88");
    int requestSendHCICommand(CSGBluetoothDeviceClientBase *client, const CHBString &command) __asm__("FUN_0848a93c");
};

class C_09638914_516 {
public:
    C_09638914_516();
    virtual ~C_09638914_516();

protected:
    int m_data[3];
};

class C_09638914_532 {
public:
    C_09638914_532();
    virtual ~C_09638914_532();
    virtual void vf2_09638914_532() __asm__("FUN_08fd1a2c");
    virtual void vf3_09638914_532() __asm__("FUN_08fd1a48");
};

class CSGBluetoothDeviceClientBase : public C_09638914_516, public C_09638914_532 {
public:
    CSGBluetoothDeviceClientBase(void *context);
    void request(int id, bool start) __asm__("FUN_08fd17f0");
    virtual ~CSGBluetoothDeviceClientBase();
    virtual void CSGBluetoothDeviceProcessEvent(const CSGEvent &event) __asm__("FUN_08fd1a64");
    virtual void vf3_GBluetoothDeviceClientBase() __asm__("FUN_08fd1838");
    virtual void vf4_GBluetoothDeviceClientBase() __asm__("FUN_08fd184c");
    virtual void vf5_GBluetoothDeviceClientBase() __asm__("FUN_08fd1860");
    virtual void vf6_GBluetoothDeviceClientBase() __asm__("FUN_08fd1874");
    virtual void vf7_GBluetoothDeviceClientBase() __asm__("FUN_08fd1888");
    virtual void responseGetConnectionHistory(const int &error, CBTConnectionHistory &history)
        __asm__("FUN_08fd189c");
    virtual void vf9_GBluetoothDeviceClientBase() __asm__("FUN_08fd18b0");
    virtual void vf10_GBluetoothDeviceClientBase() __asm__("FUN_08fd18c4");
    virtual void vf11_GBluetoothDeviceClientBase() __asm__("FUN_08fd18d8");
    virtual void responseStoreDatabase(const int &result) __asm__("FUN_08fd18ec");
    virtual void vf13_GBluetoothDeviceClientBase() __asm__("FUN_08fd1900");
    virtual void vf14_GBluetoothDeviceClientBase() __asm__("FUN_08fd1914");
    virtual void informationHciFatalError() __asm__("FUN_08fd1928");
    virtual void vf16_GBluetoothDeviceClientBase() __asm__("FUN_08fd193c");
    virtual void vf17_GBluetoothDeviceClientBase() __asm__("FUN_08fd1950");
    virtual void vf18_GBluetoothDeviceClientBase() __asm__("FUN_08fd1964");
    virtual void requestSetEnabledServicesFailed(int result) __asm__("FUN_08fd1978");
    virtual void responseSetEnabledServices(const int &result) __asm__("FUN_08fd198c");
    virtual void vf21_GBluetoothDeviceClientBase() __asm__("FUN_08fd19a0");
    virtual void responseGetSupportedServices(CBTSDPRecordList &services, const int &error) __asm__("FUN_08fd19b4");
    virtual void vf23_GBluetoothDeviceClientBase() __asm__("FUN_08fd19c8");
    virtual void responseSendHCICommand(const CHBString &hciResult, const int &result) __asm__("FUN_08fd19dc");
    virtual void informationPairingError(const CBTDevice &device, const int &error) __asm__("FUN_08fd19f0");
    virtual void informationPairingComplete(const CBTDevice &device) __asm__("FUN_08fd1a04");
    virtual void vf27_GBluetoothDeviceClientBase() __asm__("FUN_08fd1a18");
    virtual void vf28_GBluetoothDeviceClientBase() __asm__("FUN_08fd1a38");
    virtual void vf29_GBluetoothDeviceClientBase() __asm__("FUN_08fd1a54");
    int requestGetConnectionHistory() __asm__("FUN_087f3f60");
    int requestStoreDatabase() __asm__("FUN_087f3f9c");
    int requestRemoveConnectionHistoryEntry(const CBTDevice &device, const CBTProfileId &profile)
        __asm__("FUN_087f3fd8");
    int requestSendHCICommand(const CHBString &command) __asm__("FUN_08802cc0");
    int requestSetEnabledServices(const CBTSDPRecordList &records) __asm__("FUN_08802c80");
    int requestGetSupportedServices() __asm__("FUN_087f401c");

protected:
    int m_20[2];

private:
    CSGBluetoothDeviceBroker *broker() const { return *(CSGBluetoothDeviceBroker *const *)((const char *)this + 20); }
};

class C_09638914_544 {
public:
    C_09638914_544();
    virtual ~C_09638914_544();

protected:
    int m_data[3];
};

class C_09638914_560 {
public:
    C_09638914_560();
    virtual ~C_09638914_560();
    virtual void vf2_09638914_560() __asm__("FUN_09180b8c");
    virtual void vf3_09638914_560() __asm__("FUN_09180ba8");
};

class CSPHIOControllerClientBase : public C_09638914_544, public C_09638914_560 {
public:
    CSPHIOControllerClientBase(void *context);
    void request(int id, bool start) __asm__("FUN_09180af4");
    void requestIoctrl(int type, int id, int command, const CSPHPersistenceData &data) __asm__("FUN_088075dc");
    virtual ~CSPHIOControllerClientBase();
    virtual void vf2_PHIOControllerClientBase() __asm__("FUN_09180bc4");
    virtual void vf3_PHIOControllerClientBase() __asm__("FUN_09180b3c");
    virtual void requestIoctrlFailed(int error) __asm__("FUN_09180b50");
    virtual void responseIoctrl(int type, int status, int command, const int &error, int value) __asm__("FUN_09180b64");
    virtual void vf6_PHIOControllerClientBase() __asm__("FUN_09180b78");
    virtual void vf7_PHIOControllerClientBase() __asm__("FUN_09180b98");
    virtual void vf8_PHIOControllerClientBase() __asm__("FUN_09180bb4");

protected:
    int m_20[2];
};

class C_09638914_572 {
public:
    C_09638914_572();
    virtual ~C_09638914_572();

protected:
    int m_data[3];
};

class C_09638914_588 {
public:
    C_09638914_588();
    virtual ~C_09638914_588();
    virtual void vf2_09638914_588() __asm__("FUN_08730f60");
    virtual void vf3_09638914_588() __asm__("FUN_08730f7c");
};

class CSPHTelephonyClientBase : public C_09638914_572, public C_09638914_588 {
public:
    CSPHTelephonyClientBase(void *context);
    void request(int id, bool start) __asm__("FUN_087309c8");
    virtual ~CSPHTelephonyClientBase();
    virtual void vf2_PHTelephonyClientBase() __asm__("FUN_08730f98");
    virtual void onActivationStateUpdate(const int &state, const int &telState) __asm__("FUN_08730a10");
    virtual void onNADStateUpdate(const int &builtIn) __asm__("FUN_08730a24");
    virtual void vf5_PHTelephonyClientBase() __asm__("FUN_08730a38");
    virtual void vf6_PHTelephonyClientBase() __asm__("FUN_08730a4c");
    virtual void vf7_PHTelephonyClientBase() __asm__("FUN_08730a60");
    virtual void vf8_PHTelephonyClientBase() __asm__("FUN_08730a74");
    virtual void vf9_PHTelephonyClientBase() __asm__("FUN_08730a88");
    virtual void vf10_PHTelephonyClientBase() __asm__("FUN_08730a9c");
    virtual void vf11_PHTelephonyClientBase() __asm__("FUN_08730ab0");
    virtual void onCallListUpdate(const CCallListValue &calls) __asm__("FUN_08730ac4");
    virtual void vf13_PHTelephonyClientBase() __asm__("FUN_08730ad8");
    virtual void vf14_PHTelephonyClientBase() __asm__("FUN_08730aec");
    virtual void vf15_PHTelephonyClientBase() __asm__("FUN_08730b00");
    virtual void vf16_PHTelephonyClientBase() __asm__("FUN_08730b14");
    virtual void vf17_PHTelephonyClientBase() __asm__("FUN_08730b28");
    virtual void vf18_PHTelephonyClientBase() __asm__("FUN_08730b3c");
    virtual void vf19_PHTelephonyClientBase() __asm__("FUN_08730b50");
    virtual void vf20_PHTelephonyClientBase() __asm__("FUN_08730b64");
    virtual void vf21_PHTelephonyClientBase() __asm__("FUN_08730b78");
    virtual void vf22_PHTelephonyClientBase() __asm__("FUN_08730b8c");
    virtual void vf23_PHTelephonyClientBase() __asm__("FUN_08730ba0");
    virtual void vf24_PHTelephonyClientBase() __asm__("FUN_08730bb4");
    virtual void vf25_PHTelephonyClientBase() __asm__("FUN_08730bc8");
    virtual void vf26_PHTelephonyClientBase() __asm__("FUN_08730bdc");
    virtual void vf27_PHTelephonyClientBase() __asm__("FUN_08730bf0");
    virtual void vf28_PHTelephonyClientBase() __asm__("FUN_08730c04");
    virtual void vf29_PHTelephonyClientBase() __asm__("FUN_08730c18");
    virtual void vf30_PHTelephonyClientBase() __asm__("FUN_08730c2c");
    virtual void vf31_PHTelephonyClientBase() __asm__("FUN_08730c40");
    virtual void vf32_PHTelephonyClientBase() __asm__("FUN_08730c54");
    virtual void vf33_PHTelephonyClientBase() __asm__("FUN_08730c68");
    virtual void vf34_PHTelephonyClientBase() __asm__("FUN_08730c7c");
    virtual void vf35_PHTelephonyClientBase() __asm__("FUN_08730c90");
    virtual void vf36_PHTelephonyClientBase() __asm__("FUN_08730ca4");
    virtual void vf37_PHTelephonyClientBase() __asm__("FUN_08730cb8");
    virtual void vf38_PHTelephonyClientBase() __asm__("FUN_08730ccc");
    virtual void vf39_PHTelephonyClientBase() __asm__("FUN_08730ce0");
    virtual void vf40_PHTelephonyClientBase() __asm__("FUN_08730cf4");
    virtual void vf41_PHTelephonyClientBase() __asm__("FUN_08730d08");
    virtual void vf42_PHTelephonyClientBase() __asm__("FUN_08730d1c");
    virtual void vf43_PHTelephonyClientBase() __asm__("FUN_08730d30");
    virtual void vf44_PHTelephonyClientBase() __asm__("FUN_08730d44");
    virtual void vf45_PHTelephonyClientBase() __asm__("FUN_08730d58");
    virtual void vf46_PHTelephonyClientBase() __asm__("FUN_08730d6c");
    virtual void vf47_PHTelephonyClientBase() __asm__("FUN_08730d80");
    virtual void vf48_PHTelephonyClientBase() __asm__("FUN_08730d94");
    virtual void vf49_PHTelephonyClientBase() __asm__("FUN_08730da8");
    virtual void vf50_PHTelephonyClientBase() __asm__("FUN_08730dbc");
    virtual void vf51_PHTelephonyClientBase() __asm__("FUN_08730dd0");
    virtual void vf52_PHTelephonyClientBase() __asm__("FUN_08730de4");
    virtual void vf53_PHTelephonyClientBase() __asm__("FUN_08730df8");
    virtual void vf54_PHTelephonyClientBase() __asm__("FUN_08730e0c");
    virtual void vf55_PHTelephonyClientBase() __asm__("FUN_08730e20");
    virtual void vf56_PHTelephonyClientBase() __asm__("FUN_08730e34");
    virtual void vf57_PHTelephonyClientBase() __asm__("FUN_08730e48");
    virtual void vf58_PHTelephonyClientBase() __asm__("FUN_08730e5c");
    virtual void vf59_PHTelephonyClientBase() __asm__("FUN_08730e70");
    virtual void vf60_PHTelephonyClientBase() __asm__("FUN_08730e84");
    virtual void vf61_PHTelephonyClientBase() __asm__("FUN_08730e98");
    virtual void vf62_PHTelephonyClientBase() __asm__("FUN_08730eac");
    virtual void vf63_PHTelephonyClientBase() __asm__("FUN_08730ec0");
    virtual void vf64_PHTelephonyClientBase() __asm__("FUN_08730ed4");
    virtual void vf65_PHTelephonyClientBase() __asm__("FUN_08730ee8");
    virtual void vf66_PHTelephonyClientBase() __asm__("FUN_08730efc");
    virtual void vf67_PHTelephonyClientBase() __asm__("FUN_08730f10");
    virtual void vf68_PHTelephonyClientBase() __asm__("FUN_08730f24");
    virtual void vf69_PHTelephonyClientBase() __asm__("FUN_08730f38");
    virtual void vf70_PHTelephonyClientBase() __asm__("FUN_08730f4c");
    virtual void vf71_PHTelephonyClientBase() __asm__("FUN_08730f6c");
    virtual void vf72_PHTelephonyClientBase() __asm__("FUN_08730f88");

protected:
    CSPHTelephonyBroker *m_telephonyBroker;
    int m_24;
};

class C_09638914_600 {
public:
    C_09638914_600();
    virtual ~C_09638914_600();

protected:
    int m_data[3];
};

class C_09638914_616 {
public:
    C_09638914_616();
    virtual ~C_09638914_616();
    virtual void vf2_09638914_616() __asm__("FUN_091b6c10");
    virtual void vf3_09638914_616() __asm__("FUN_091b6c2c");
};

class CSPHTelephonyStatesClientBase : public C_09638914_600, public C_09638914_616 {
public:
    CSPHTelephonyStatesClientBase(void *context);
    void request(int id, bool start) __asm__("FUN_091b6b8c");
    virtual ~CSPHTelephonyStatesClientBase();
    virtual void vf2_PHTelephonyStatesClientBase() __asm__("FUN_091b6c48");
    virtual void vf3_PHTelephonyStatesClientBase() __asm__("FUN_091b6bd4");
    virtual void onTelPowerUpdate(const int &power, const int &state) __asm__("FUN_091b6be8");
    virtual void vf5_PHTelephonyStatesClientBase() __asm__("FUN_091b6bfc");
    virtual void vf6_PHTelephonyStatesClientBase() __asm__("FUN_091b6c1c");
    virtual void vf7_PHTelephonyStatesClientBase() __asm__("FUN_091b6c38");

protected:
    int m_20[2];
};

class C_09638914_628 {
public:
    C_09638914_628();
    virtual ~C_09638914_628();

protected:
    int m_data[3];
};

class C_09638914_644 {
public:
    C_09638914_644();
    virtual ~C_09638914_644();
    virtual void vf2_09638914_644() __asm__("FUN_09166e88");
    virtual void vf3_09638914_644() __asm__("FUN_09166ea4");
};

class CSPHConManClientBase : public C_09638914_628, public C_09638914_644 {
public:
    CSPHConManClientBase(void *context);
    int requestStartup() __asm__("FUN_087f4058");
    virtual ~CSPHConManClientBase();
    virtual void vf2_PHConManClientBase() __asm__("FUN_09166ec0");
    virtual void vf3_PHConManClientBase() __asm__("FUN_09166e4c");
    virtual void responseStartup() __asm__("FUN_09166e60");
    virtual void vf5_PHConManClientBase() __asm__("FUN_09166e74");
    virtual void vf6_PHConManClientBase() __asm__("FUN_09166e94");
    virtual void vf7_PHConManClientBase() __asm__("FUN_09166eb0");

protected:
    int m_20[2];
};

class CBluetoothPresCtrl : public CSPHBluetoothStub, public CSPHBtPresCtrlStub, public C_09638914_464, public C_09638914_480, public C_09638914_500, public CSGBluetoothDeviceClientBase, public CSPHIOControllerClientBase, public CSPHTelephonyClientBase, public CSPHTelephonyStatesClientBase, public CSPHConManClientBase {
public:
    CBluetoothPresCtrl();
    virtual ~CBluetoothPresCtrl();
    virtual CInterfaceVersion getInterfaceVersion() __asm__("FUN_087f4f30");
    virtual void requestSetAccessibleMode(const int &mode) __asm__("FUN_087f4f54");
    virtual void requestConnectService(const CHBString &address, const int &service) __asm__("FUN_087fa690");
    virtual void requestAbortConnectService(const CHBString &address) __asm__("FUN_087fb93c");
    virtual void requestDisconnectService_1(const CHBString &address, const int &service) __asm__("FUN_087fa528");
    virtual void requestGetServices(const CHBString &address) __asm__("FUN_087f8a48");
    virtual void requestInquiry(const unsigned &length, const int &responses, const int &mode) __asm__("FUN_087fedfc");
    virtual void requestAbortInquiry() __asm__("FUN_087f51b4");
    virtual void requestPasskeyResponse(const CHBString &passkey, const CHBString &address, const int &response, const int &trustMode) __asm__("FUN_087fb830");
    virtual void requestRemoveAuthentication(const CHBString &address) __asm__("FUN_087fe5e8");
    virtual void requestSetUserFriendlyName(const CHBString &name) __asm__("FUN_087f5234");
    virtual void requestSwitchBTState(const int &target) __asm__("FUN_087f534c");
    virtual void requestReconnectAbort() __asm__("FUN_087f5648");
    virtual void requestReconnectContinue() __asm__("FUN_087f56c4");
    virtual void requestRestoreFactorySettings() __asm__("FUN_087f6b4c");
    virtual void requestAcceptIncomingServiceRequest(const CHBString &address, const int &service, const int &accept) __asm__("FUN_087f680c");
    virtual void requestSetCurrentSDPRecord(const int &record) __asm__("FUN_087fdc24");
    virtual void processEvent(const CSGEvent &event) __asm__("FUN_087fc158");
    virtual void SGBluetoothProcessEvent(const CSGEvent &event) __asm__("FUN_087ffcb4");
    virtual void CSGBluetoothDeviceProcessEvent(const CSGEvent &event) __asm__("FUN_087f4dfc");
    virtual void requestDisconnectService_2(const int &service) __asm__("FUN_087faab0");
    virtual void requestAbortGetServices() __asm__("FUN_087f5178");
    virtual void informationPairingError(const CBTDevice &device, const int &error) __asm__("FUN_087f6f9c");
    virtual void informationPairingComplete(const CBTDevice &device) __asm__("FUN_087f71cc");
    virtual void requestServiceResponse() __asm__("FUN_087f52d4");
    virtual void requestAbortServiceResponse() __asm__("FUN_087f5310");
    virtual void handleReconnectIndicator(int indicator, int reason) __asm__("FUN_087f5834");
    virtual void requestShutdown() __asm__("FUN_087f6024");
    virtual void requestForceShutdown(const int &timeout) __asm__("FUN_087f6144");
    virtual void onCallListUpdate(const CCallListValue &calls) __asm__("FUN_087f9bc8");
    virtual void onNADStateUpdate(const int &builtIn) __asm__("FUN_087f62e8");
    virtual void onTelPowerUpdate(const int &power, const int &state) __asm__("FUN_087fc7c4");
    virtual void onActivationStateUpdate(const int &state, const int &telState) __asm__("FUN_087f6364");
    virtual void responseGetConnectionHistory(const int &error, CBTConnectionHistory &history)
        __asm__("FUN_087fe938");
    virtual void vf7_GBluetoothDeviceClientBase() __asm__("FUN_087f4208");
    virtual void vf18_GBluetoothDeviceClientBase() __asm__("FUN_087f4228");
    virtual void vf17_GBluetoothDeviceClientBase() __asm__("FUN_087f4248");
    virtual void responseStoreDatabase(const int &result) __asm__("FUN_087f6df0");
    virtual void vf11_GBluetoothDeviceClientBase() __asm__("FUN_087f4268");
    virtual void responseGetSupportedServices(CBTSDPRecordList &services, const int &error) __asm__("FUN_087fd32c");
    virtual void vf21_GBluetoothDeviceClientBase() __asm__("FUN_087f4288");
    virtual void responseSetEnabledServices(const int &result) __asm__("FUN_087f61f4");
    virtual void requestSetEnabledServicesFailed(int result) __asm__("FUN_087f6258");
    virtual void responseSendHCICommand(const CHBString &hciResult, const int &result) __asm__("FUN_087f73b0");
    virtual void vf23_GBluetoothDeviceClientBase() __asm__("FUN_087f42a8");
    virtual void informationHciFatalError() __asm__("FUN_087f6e88");
    virtual void vf7_PHBtPresCtrlStub() __asm__("FUN_087fd8d8");
    virtual void requestBthsCheckConnection() __asm__("FUN_087fd870");
    virtual void requestGetBthsInCradleCount() __asm__("FUN_087f5a48");
    virtual void requestGetCradleCount() __asm__("FUN_087f5b10");
    virtual void requestDisableHFPIfNoCradle() __asm__("FUN_087f5bd8");
    virtual void requestEnableBT(const int &enable) __asm__("FUN_087f5c14");
    virtual void vf11_PHBtPresCtrlStub(const int &mode) __asm__("FUN_087f8bb8");
    virtual void vf12_PHBtPresCtrlStub(const unsigned char &instId) __asm__("FUN_087fa99c");
    virtual void responseStartup() __asm__("FUN_087f7374");
    virtual void requestIoctrlFailed(int error) __asm__("FUN_087f5d5c");
    virtual void responseIoctrl(int type, int status, int command, const int &error, int value) __asm__("FUN_087f5ddc");
    void handleMMIshutdown() __asm__("FUN_087f5fe8");
    void handleMMIshutdown(bool shutdown) __asm__("FUN_087f5fe8");
    void onFirstReconnectAttemptFinished() __asm__("FUN_087f5e80");
    bool isSimStateValid() __asm__("FUN_087f5ee0");
    void onSimStateValidChanged() __asm__("FUN_087f5f5c");
    void responseGetBthsInCradleCount(int handle, int count) __asm__("FUN_087f5aa0");
    void responseGetCradleCount(int handle, int count) __asm__("FUN_087f5b68");
    void onFinishedBthsAutopairing() __asm__("FUN_087fd4a0");
    void requestBthsAutopairing(const int &mode) __asm__("FUN_087fd510");
    void sendHCICommand(CHBString command) __asm__("FUN_087f4cc8");
    bool isPairedDevice(const CHBString &address) __asm__("FUN_087f890c");
    int isServiceInSDPRecord_1(const unsigned &service) __asm__("FUN_087fbb5c");
    int isServiceInSDPRecord_2(const unsigned short &uuid) __asm__("FUN_087fba88");
    CHBString deviceRecordToString(CBTDeviceRecord &record) __asm__("FUN_087fcb8c");
    void updateServiceList(CBTInquiryResult &result, CServiceList &services) __asm__("FUN_087fd004");
    int updatePrioManagement(const int &service, const CHBString &address) __asm__("FUN_087fa2c4");
    void deleteTranslateElements(const CHBString &address) __asm__("FUN_087fa8b4");
    void updateInquiryList(const CBTDiscoveredDevice &device) __asm__("FUN_087fe2f4");
    void updateDiscoveredElement(CBTInquiryResult &result) __asm__("FUN_087fe3d0");
    int isConnectionAllowed(const CHBString &address, const int &service) __asm__("FUN_087f6cc8");
    void CbTaskFinished(int type, const int &result, const CHBString &address, const int &service) __asm__("FUN_087fa4e0");
    void connectWithDiscoveredDevice(int index) __asm__("FUN_087f8678");
    CSGBluetooth *getBluetooth() __asm__("FUN_087f4314");
    unsigned char connectedBthsCount() __asm__("FUN_087f9034");
    bool canConnectService(int service) __asm__("FUN_087f90b8");
    int isConnected(const CHBString &address) __asm__("FUN_087f8f18");
    int isConnected_2(const CHBString &address, int services) __asm__("FUN_087f9eb4");
    int isServiceConnected(const CHBString &address) __asm__("FUN_087fa004");
    void answerServiceRequest(const CHBString &address, const short &uuid, int accept) __asm__("FUN_087f64e0");
    CHBString getFactoryName() __asm__("FUN_087f6a7c");
    void logAllVars() __asm__("FUN_087f4a74");
    void updateActiveServices() __asm__("FUN_087fc664");
    void handleSContact(int on) __asm__("FUN_087fc96c");
    void logAllLists() __asm__("FUN_087facf0");
    void updateBTDeviceListLogEntry() __asm__("FUN_087f87ec");
    void setDiscoveredElements() __asm__("FUN_087fe1c4");
    CHBString getDeviceName(const CHBString &address) __asm__("FUN_087f8974");
    void disconnectDevice(const CHBString &address) __asm__("FUN_087f8e28");
    void updateTranslateService(const CHBString &address, int service, int add) __asm__("FUN_087ff168");
    void updateTranslateElements(CBTInquiryResult &result) __asm__("FUN_087ff788");
    void updateTrustedElement(CBTInquiryResult &result) __asm__("FUN_087ff950");
    void handleBTConnection(int success, int result) __asm__("FUN_087f98d4");
    void responseBthsAutopairing(int handle) __asm__("FUN_087f9cdc");
    void requestBthsAutopairing(int handle, const CHBString &address) __asm__("FUN_087f9d6c");
    CBthsCradle *cradle() const { return m_cradle; }
    CBluetoothPrioListHandler *prioList() const { return m_prioList; }
    void addTask(CBTTask *task) { m_tasks.append(task); }
    void addAutopairingRequest(int handle) { m_cradle->addAutopairingRequest(handle); }
    int removePrioInstance(const CHBString &address, int service) __asm__("FUN_087f9e68");
    int discoveredCount() __asm__("FUN_08802d00");
    void enableSimStateReporting() __asm__("FUN_087f5ec4");
    int getTelDeviceFromST(const int &service, const CHBString &address) __asm__("FUN_087f6410");
    int getInstId(const CHBString &address, const int &service) __asm__("FUN_087f691c");
    void setPasskeyResponse(const CHBString &passkey, const CHBString &address, const int &trusted) __asm__("FUN_087fb094");
    int buildBTConnection(const CHBString &address, const int &service, const int &mode) __asm__("FUN_087f90e0");
    int checkTelephoneConnection(int newTelDevice) __asm__("FUN_087f94a8");
    int isServiceConnected(const CHBString &address, int service) __asm__("FUN_087fa1ac");
    bool isServiceConnected(int service) __asm__("FUN_087fa0f8");
    void setSDPRecord(const int &service, int record) __asm__("FUN_087fd17c");
    void setSDPRecord(const int &record) __asm__("FUN_087fd958");
    void handlePasskeyStatus(CBTPasskeyStatus status) __asm__("FUN_087fb2c4");
    void handleServiceRequest(const CHBString &address, const unsigned short &uuid, const int &pending)
        __asm__("FUN_087fbbf4");

private:
    CBthsCradle *m_cradle;
    int mStartUp;
    int mbBTStateReceived;
    int mbUserFriendlyNameUpdated;
    int mbNeedCompleteDeviceList;
    int mbGotConnectionHistory;
    int mbSContactOn;
    int mTelOn;
    int mbActiveCalls;
    CHBTimer mTimerBluetoothState;
    CHBTimer m_timerAccessibleMode;
    int m_accessibleMode;
    int mServiceUpgradeTaskID;
    CBTDiscoveredDeviceList mDiscoveredDevices;
    CBTPairedDeviceList mPairedDevices;
    CBTServiceList m_services;
    CHBStringList m_inquiryList;
    CHBStringList m_linkkeyList;
    CBTSDPRecordList m_supportedServices;
    int mActiveServices;
    CBTPairingRequest m_pairing;
    CHBTimer m_timerPasskeyResponse;
    CSGBluetooth *m_bluetooth;
    CBluetoothPrioManagementImpl *m_prioManagement;
    CBluetoothPrioListHandler *m_prioList;
    CBTCarInfoNotificationHandler m_carInfo;
    CBTTasksManager m_tasks;
    char m_tasksPad[0x454 - 0x400 - sizeof(CBTTasksManager)];
    CBTPasskeyResponse mPasskeyResponse;
    int m_460;
    C_099d3570 *m_bths1;
    C_099d3570 *m_bths2;
    CBTPersistenceData m_persistence;
    CBTReconnect m_reconnect;
    unsigned char m_selfConnectionStep;
    CHBTimer m_timerSelfConnection;
    CHBString m_selfConnectionAddress;
    CHBTimer m_reconnectTimer;
    CHBTimer mTimerBthsSwitchOn;
    int m_5c0;
    CBluetoothVariantCodingProviderImpl m_variantCoding;
};

static inline C_09638914_464 *asListener(CBluetoothPresCtrl *p)
{
    C_09638914_464 *l = 0;
    if (p)
        l = p;
    return l;
}
