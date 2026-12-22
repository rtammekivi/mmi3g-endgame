#ifndef CTEMICBLUETOOTHMOSTDEVICECTRL_H
#define CTEMICBLUETOOTHMOSTDEVICECTRL_H

#pragma interface

#include "CMostSubSystem.h"
#include "CBluetoothFblock.h"
#include "CTemicBTConnectionList.h"
#include "CtemicbluetoothDeviceInfo.h"

typedef struct _iobuf FILE;

extern const CHBTraceInfo bluetoothTrace __asm__("d_09d08d5c");

struct CBluetoothSendData {
    const char *m_name;
    unsigned char m_profile;
    unsigned char m_instance;
};

class CBluetoothPending {
public:
    CBluetoothPending &operator=(const CBluetoothPending &other) __asm__("FUN_089d2750");

    CBluetoothPending();
    ~CBluetoothPending();

    CBluetoothAddress m_address;
    unsigned short m_instance;
    int m_receiver;
    CHBString m_service;
};

class CBluetoothPendingList {
public:
    CBluetoothPendingList(int capacity);
    ~CBluetoothPendingList();
    void setDefault(const CBluetoothPending &value) { m_default = value; }
    void append(const CBluetoothPending &pending) __asm__("FUN_089d3de4");
    const CBluetoothPending &operator[](int i) const __asm__("FUN_089d2794");
    void remove(int first, int last) __asm__("FUN_089d2dbc");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[2];
    CBluetoothPending m_default;
};

struct CBluetoothServiceInstance {
    CBluetoothServiceInstance();
    ~CBluetoothServiceInstance();
    CBluetoothServiceInstance &operator=(const CBluetoothServiceInstance &other) __asm__("FUN_089d17ac");
    int isEmpty() const { return m_address.isEmpty(); }
    bool isUnknown() const { return m_address.isEmpty(); }

    CHBString m_address;
    CHBString m_service;
};

class CBluetoothServiceInstances {
public:
    CBluetoothServiceInstances();
    ~CBluetoothServiceInstances();
    const CBluetoothServiceInstance &operator[](int i) const __asm__("FUN_089d2d10");
    void remove(const CBluetoothServiceInstance &instance) __asm__("FUN_089d315c");
    void append(const CBluetoothServiceInstance &instance) __asm__("FUN_089d58fc");
    int count() const { return m_count; }

private:
    int m_count;
    char m_4[16];
};

class CHBStringList {
public:
    CHBStringList();
    CHBStringList(int capacity);
    ~CHBStringList();
    CHBStringList &operator=(const CHBStringList &other) __asm__("FUN_080b1208");
    const CHBString &operator[](int i) const __asm__("FUN_080643b4");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

struct CHBSyncEvent {
    char m_0[24];
    int m_request;
    unsigned m_type;
};

struct CSyncConnection {
    char m_0[100];
    int m_status;
    CHBString m_value;

    static void list(CHBStringList &names) __asm__("FUN_09031628");
    static CSyncConnection *open(const char *name) __asm__("FUN_09031668");
    int setClient(class CSyncClient *client) __asm__("FUN_0903172c");
    void close() __asm__("FUN_09031694");
};

class CSyncValue {
public:
    int value() const { return m_value; }

private:
    int m_value;
};

class CtemicbluetoothserviceProxy {
public:
    int open(const void *client, const int &handle, const CHBStringList &filter) __asm__("FUN_0922dc4c");
    int execute(const void *client, const CHBStringList &values) __asm__("FUN_0922dbe8");
    int close(const void *client) __asm__("FUN_0922d73c");

    char m_0[124];
    CSyncValue m_result;
    CSyncValue m_state;
    char m_84[16];
    CHBStringList m_values;
};

CtemicbluetoothserviceProxy *findSyncService(const char *name) __asm__("FUN_0922d690");

class CtemicbluetoothPlatform {
public:
    virtual ~CtemicbluetoothPlatform();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void p6();
    virtual void p7();
    virtual void p8();
    virtual void p9();
    virtual void p10();
    virtual void p11();
    virtual int notifyOpened(int result);
    virtual int notifyName(int result, const CHBString &name);
    virtual int notifyDeviceClass(int result, unsigned deviceClass);
    virtual int notifyVisibility(int result, int visibility);
    virtual int notifyAccessibility(int result, int accessibility);
    virtual int notifyPower(int result, int power);
    virtual int notifyProfiles(int result, CBluetoothDeviceFlags supported, CBluetoothDeviceFlags active);
    virtual void p19();
    virtual void p20();
    virtual void p21();
    virtual void p22();
    virtual void p23();
    virtual void p24();
    virtual void p25();
    virtual void p26();
    virtual void p27();
    virtual void p28();
    virtual void p29();
    virtual int rejectService(const CtemicbluetoothDeviceInfo &info, const CHBString &address, const CHBString &service);
    virtual void p31();
    virtual int disconnectService(const CtemicbluetoothDeviceInfo &info, const CHBString &address, const CHBString &name, const CHBString &service, int instance);
};

class CtemicbluetoothListener {
public:
    CtemicbluetoothListener();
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
};

class CtemicbluetoothserviceClient {
public:
    CtemicbluetoothserviceClient();
    virtual ~CtemicbluetoothserviceClient();
    virtual void onDisconnected();

private:
    char m_4[12];
};

class CSyncClient {
public:
    CSyncClient();
    virtual ~CSyncClient();

private:
    char m_4[12];
};

class CHBMutexPair {
public:
    CHBMutexPair(int a, int b);
    ~CHBMutexPair();

private:
    int m_0[2];
};

class CtemicbluetoothmostdeviceCtrl : public CMostSubSystem,
                                      public CtemicbluetoothListener,
                                      public CtemicbluetoothserviceClient,
                                      public CSyncClient {
public:
    CtemicbluetoothmostdeviceCtrl(const char *name);
    virtual ~CtemicbluetoothmostdeviceCtrl();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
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
    int RespDeviceDisconnect(int result, CHBDeviceInfoData *info) __asm__("FUN_089d0068");
    int EvntServiceConnect(int result, const CHBString &instance, const CHBString &address, const CHBString &service, CHBDeviceInfoData *info) __asm__("FUN_089d017c");
    int EvntDeviceListChanged(int result, const void *devices, int count, int info) __asm__("FUN_089d01f4");
    int EvntPasskeyRequired(int result, const CHBString &address, const CHBString &name, CHBDeviceInfoData *info) __asm__("FUN_089d027c");
    int EvntPairingComplete(int result, const CHBString &address, CHBDeviceInfoData *info) __asm__("FUN_089d0394");
    int EvntPairingError(int result, const CHBString &address, int reason, CHBDeviceInfoData *info) __asm__("FUN_089d04bc");
    int EvntServiceListChanged(int result, const CHBString &address, const void *services, int count, const void *names, int nameCount, CHBDeviceInfoData *info) __asm__("FUN_089d0618");
    void clearDeviceLists() __asm__("FUN_089d076c");
    CBluetoothAddress readAddressFile() __asm__("FUN_089d08ac");
    int writeAddressFile(CBluetoothAddress address) __asm__("FUN_089d0a10");
    void updateLocalAddress(const CBluetoothAddress &address) __asm__("FUN_089d0b50");
    void processSyncResponse(const CHBSyncEvent &event) __asm__("FUN_089d0d34");
    void setInstanceName(unsigned short instance, const CHBString &name, unsigned char state) __asm__("FUN_089d0e50");
    int EvntSendData(int result, const CBluetoothSendData *data, unsigned length, int info) __asm__("FUN_089d0f34");
    void setInstanceState(unsigned short instance, unsigned char state) __asm__("FUN_089d1000");
    void setInstanceService(unsigned short instance, const CBluetoothAddress &address, const CHBString &service, int state) __asm__("FUN_089d10c0");
    void setConnectionState(const CBluetoothAddress &address, const CHBString &name, const CHBString &service, int state) __asm__("FUN_089d11ac");
    int findInstance(CTemicBTConnectionListEntry &entry, unsigned short instance) __asm__("FUN_089d12a4");
    void sendConnections() __asm__("FUN_089d1390");
    int EvntServiceState(int result, const CHBString &name, const CHBString &address, const CHBString &service, int state, int info) __asm__("FUN_089d1580");
    int processTranslateCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089d16d8");
    void initProperties() __asm__("FUN_089d17e0");
    int RespOpen(int result, CHBDeviceInfoData *info) __asm__("FUN_089d1d6c");
    int processCheckAntennaStatusCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089d251c");
    int findAddress(const CBluetoothPendingList &list, const CBluetoothAddress &address) __asm__("FUN_089d27cc");
    int findPending(const CBluetoothPendingList &list, unsigned short instance) __asm__("FUN_089d281c");
    void findServiceInstance(const CHBString &address, CBluetoothServiceInstance &instance) __asm__("FUN_089d2d48");
    int RespServiceDisconnect(int result, CHBDeviceInfoData *info) __asm__("FUN_089d2e40");
    int RespServiceReject(int result, CHBDeviceInfoData *info) __asm__("FUN_089d36d0");
    int RespServiceConnect(int result, CHBDeviceInfoData *info) __asm__("FUN_089d31a0");
    void processEvent(const CHBSyncEvent &event) __asm__("FUN_089d38c8");
    int processDisconnectBTPhoneConnectorCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089d3e00");
    int processConnectBTPhoneConnectorCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089d400c");
    int processDisconnectServiceCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089d42f0");
    int processConnectServiceCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089d4510");
    int processKickDefaultDeviceCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089d49b4");
    int processSetDefaultDeviceCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089d4bc4");
    int processServiceResponseCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089d4ea8");
    int EvntServiceRequest(int result, const CHBString &name, const CHBString &address, const CHBString &service, int state, CHBDeviceInfoData *info) __asm__("FUN_089d5924");
    int onCommand(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089d52a0");
    int processBluetoothStatusCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089cc48c");
    int processBD_AddressCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089cc728");
    int processInquiryCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089cc870");
    int processDeviceListCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089cc618");
    int processRemoveAuthenticationCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089cca0c");
    int processSetPasskeyCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089ccb50");
    int processClassOfDeviceCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089ccd24");
    int processUserFriendlyNameCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089ccecc");
    int processPasskeyRequiredCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089cd01c");
    int processAccessibleModeCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089cd104");
    int processConnectDeviceCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089cd248");
    int processDisconnectDeviceCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089cd374");
    int processServiceRequestCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089cc2c4");
    int processSetBluetoothEnableCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089cd6c4");
    int processSecurityModeCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089cd890");
    int processLinkPolicyCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089cd9d8");
    int processConnectionRoleCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089cdb94");
    int processSetDeviceNameCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089cdcc8");
    int processAddDeviceCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089cc3e4");
    int processSetDeviceTrustCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089cde34");
    int processInquiryModeCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089cdf78");
    int processServiceListGetCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089ce0c0");
    int processHWSWInfoCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089cc26c");
    int processConnectionsStatusListCtrl(CtemicbluetoothPlatform *api, const CMostMessage &msg) __asm__("FUN_089cc53c");
    int connectService(const CtemicbluetoothDeviceInfo &info, const CHBString &address, const CHBString &name, const CHBString &service, int instance) __asm__("FUN_089cd52c");
    void updateState() __asm__("FUN_089ced34");
    const CMostMessage *messageOf(CHBDeviceInfoData *info) __asm__("FUN_089ce1e4");
    void sendDeviceList(int kind, int a, int b, int c, const void *devices, int count) __asm__("FUN_089ce57c");
    void fillServices(CMostPayload &payload, const void *services, int count, const void *names, int nameCount) __asm__("FUN_089cf8e0");
    void storeAddress() __asm__("FUN_089cd7d0");

private:
    static int pairingError(int result, int reason)
    {
        if (result == 0) {
            if (reason == 0)
                return 29;
            if (reason == 1)
                return 30;
        }
        return 31;
    }
    void sendDeviceList(const void *devices, int count) { sendDeviceList(0, -1, -1, -1, devices, count); }
    CtemicbluetoothPlatform *platform() __asm__("FUN_089ed8d0");

    static CBluetoothFblock *fblock(int instance, void *client, int flags) __asm__("FUN_089d2654");

    int m_44;
    int m_48;
    CBluetoothFblock *m_fblock;
    CTemicBTConnectionList m_connections;
    CBluetoothPendingList m_connecting;
    CBluetoothPendingList m_disconnecting;
    CBluetoothServiceInstances m_serviceInstances;
    int m_visibility;
    CBluetoothDeviceClass m_deviceClass;
    int m_accessibility;
    int m_power;
    int m_autoConnect;
    CHBString m_name;
    CSyncConnection *m_connection;
    int m_128;
    int m_addressValid;
    CBluetoothAddress m_address;
    int m_notify[7];
    int m_15c;
    int m_160;
    CHBString m_software;
    CHBString m_hardware;
    CHBString m_stack;
    short m_170;
    int m_174;
    int m_178;
    CHBString m_client;
    int m_180;
    int m_184;
    CHBMutexPair m_mutex;
    CtemicbluetoothserviceProxy *m_service;
};

#endif
