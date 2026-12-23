#ifndef CPHONEBOOKDOWNLOADCTRL_H
#define CPHONEBOOKDOWNLOADCTRL_H

#include "CTelephonyPhone.h"

enum TelPhonebookResult {
    PBRES_OK = 0,
    PBRES_TIMEOUT = 1,
    PBRES_NOT_SUPPORTED = 2,
    PBRES_NOT_ALLOWED = 3,
    PBRES_PARAMETER_ERROR = 4,
    PBRES_SYSTEM_ERROR = 5,
    PBRES_ABORTED = 6,
    PBRES_AUTH_FAILED = 7
};

enum TelPhonebookStorageResult {
    PBSTORAGE_OK = 0,
    PBSTORAGE_AUTH_FAILED = 4
};

enum TelPhonebookProtocol {
    PBPROTOCOL_UNKNOWN = 0,
    PBPROTOCOL_1 = 1,
    PBPROTOCOL_2 = 2,
    PBPROTOCOL_3 = 3,
    PBPROTOCOL_4 = 4,
    PBPROTOCOL_5 = 5,
    PBPROTOCOL_6 = 6,
    PBPROTOCOL_7 = 7
};

void reportPhonebookDownload(int kind, const char *text, int arg1, int arg2) __asm__("FUN_090281c8");

enum TelPhonebookResponse {
    PBRESPONSE_OK = 0,
    PBRESPONSE_ERROR = 3,
    PBRESPONSE_AUTH_FAILED = 4
};

enum TelPhonebookAvailability {
    PHONEBOOK_NOT_AVAILABLE = 0,
    PHONEBOOK_CACHE_AVAILABLE = 1,
    PHONEBOOK_AVAILABLE = 2
};

enum {
    PHONEBOOK_DATA_VALID = 2
};

enum PhonebookDownloadEvent {
    PBEVENT_CONNECTION_INFO = 1,
    PBEVENT_NOT_CONNECTED = 2,
    PBEVENT_LOCK_REQUIRED = 3,
    PBEVENT_DEVICE_AVAILABLE = 5,
    PBEVENT_CACHE_AVAILABLE = 7,
    PBEVENT_CONNECT = 8,
    PBEVENT_LAST_DIALED_NEEDED = 10,
    PBEVENT_LAST_DIALED_NOT_NEEDED = 11,
    PBEVENT_IDENTITY_AVAILABLE = 12
};

struct CPhonebookConnectionInfo {
    CPhonebookConnectionInfo();
    ~CPhonebookConnectionInfo();

    CHBString m_bdAddr;
    CHBString m_simId;
    CHBString m_name;
};

struct CPhonebookDeleteRequest {
    CPhonebookDeleteRequest();
    CPhonebookDeleteRequest &operator=(const CPhonebookDeleteRequest &other) __asm__("FUN_0922192c");
    void reset()
    {
        m_type = 0;
        m_storage = STORAGE_NONE;
        m_deviceId = 0;
        m_pending = 0;
    }

    TelPhonebookStorage m_storage;
    int m_deviceId;
    int m_type;
    int m_pending;
};

class CPhonebookDownloadCtrlActionHandler;

struct CPhonebookDownloadStatus {
    int m_0[2];
    int m_disconnecting;
    int m_c;
    int m_downloadState;
};

class CPhonebookDownloadCtrlFSM {
public:
    CPhonebookDownloadCtrlFSM(CPhonebookDownloadCtrlActionHandler *actionHandler);
    void start() __asm__("FUN_092211ac");
    void processEvent(int event) __asm__("FUN_0921e364");
    const char *getStateName() __asm__("FUN_0921d59c");
    void connect() __asm__("FUN_0921f6b4");
    void fullConnect() __asm__("FUN_09221004");
    void disconnect() __asm__("FUN_09220d84");
    void lockTablesFinished() __asm__("FUN_0921f58c");
    void responseConnected() __asm__("FUN_092203cc");
    void responseSupportedStorages() __asm__("FUN_0921e1cc");
    void responseAvailableStorages() __asm__("FUN_0921f464");
    void switchTablesFinished() __asm__("FUN_092214dc");
    void triggerAutoStorageUpdate(const CPhonebookStorageList &storages) __asm__("FUN_0921ddfc");
    void authFailed() __asm__("FUN_09221234");
    void downloadFinished() __asm__("FUN_09220a38");
    void reportDownloadAborted() __asm__("FUN_09220bf0");

    void setDownloadState(int state) { m_status.m_downloadState = state; }
    CPhonebookDownloadStatus &getStatus() { return m_status; }
    CPhonebookDeleteRequest &getDeleteRequest() { return m_deleteRequest; }

    char m_0[0xbc];
    CPhonebookDownloadStatus m_status;
    int m_reload;
    CPhonebookStorageList m_reloadStorages;
    int m_storagesRequested;
    CPhonebookDeleteRequest m_deleteRequest;
};

class CPhonebookDownloadCtrl;

struct CPhonebookDeviceData {
    const int &getAvailability() const { return m_availability; }

    char m_0[104];
    int m_availability;
    int m_6c[3];
    int m_availabilityValidity;
};

class CPhonebookDeviceClient {
public:
    CPhonebookDeviceClient(CPhonebookDownloadCtrl *ctrl, CHBString name);
    virtual ~CPhonebookDeviceClient();
    virtual void onAvailabilityUpdate(const int &availability, const int &validity) __asm__("FUN_089a0cf0");
    virtual void responseAuthenticate(const TelPhonebookStorage &storage, const int &result) __asm__("FUN_089a0eb0");
    virtual void responseGetSupportedStorages(const int &result, const CPhonebookStorageList &storages) __asm__("FUN_089a1344");
    virtual void responseGetAvailableStorages(const int &result, const CPhonebookStorageList &storages, const THBVector<int> &deviceIds)
        __asm__("FUN_089a1598");
    virtual void responseSwitch(const int &result, const THBVector<int> &deviceIds) __asm__("FUN_089a1680");
    virtual void responseStorageUpdate(const TelPhonebookStorage &storage, int deviceId) __asm__("FUN_089a18d8");
    virtual void responseDownload(const int &result, const THBVector<TelPhonebookStorageResult> &results,
        const THBVector<TelPhonebookProtocol> &protocols)
        __asm__("FUN_089a1bf8");
    int requestAvailableStorages() __asm__("FUN_0899e160");
    int requestSupportedStorages() __asm__("FUN_0899e19c");
    int requestDownload(const CPhonebookStorageList &storages) __asm__("FUN_0899e1d8");
    int requestSwitch(const CPhonebookStorageList &storages) __asm__("FUN_0899e218");
    int requestDelete(int type, const int &deviceId, const int &mode) __asm__("FUN_0899e258");
    int requestDeleteStorage(const TelPhonebookStorage &storage, const int &deviceId) __asm__("FUN_0899e2a0");
    CHBString getName() __asm__("FUN_089a0c90");
    CPhonebookStorageList &getStorages() __asm__("FUN_089a0f84");
    void setDownloadAll(int all) __asm__("FUN_089a1068");
    void setStorages(const CPhonebookStorageList &storages) __asm__("FUN_089a110c");
    void resetSupportedStorages() __asm__("FUN_089a1260");
    CPhonebookDeviceData *getData() const { return m_data; }
    int getAvailability() const
    {
        int validity = m_data->m_availabilityValidity;
        int availability = m_data->getAvailability();
        if (validity != PHONEBOOK_DATA_VALID)
            availability = PHONEBOOK_NOT_AVAILABLE;
        return availability;
    }

    int m_4[4];
    CPhonebookDeviceData *m_data;
    int m_24;
    CPhonebookDownloadCtrl *m_ctrl;
    CPhonebookStorageList m_storages;
    CHBString m_name;
    int m_downloadAll;
};

class CPhonebookDownloadCtrlActionHandler {
public:
    CPhonebookDownloadCtrlActionHandler();
    virtual ~CPhonebookDownloadCtrlActionHandler();

private:
    int m_4;
};

class CPhonebookDownloadCtrlActionHandlerImpl : public CPhonebookDownloadCtrlActionHandler {
public:
    CPhonebookDownloadCtrlActionHandlerImpl(CPhonebookDownloadCtrl *ctrl);
    virtual ~CPhonebookDownloadCtrlActionHandlerImpl();
    virtual void v2();
    virtual void download(const CPhonebookStorageList &storages) __asm__("FUN_0899e484");
    virtual void downloadAll() __asm__("FUN_0899fbe4");
    virtual void switchTables() __asm__("FUN_0899f41c");
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void getConnectionInfo() __asm__("FUN_0899e6cc");
    virtual void notifyConnected() __asm__("FUN_0899ea10");
    virtual void notifyDisconnected() __asm__("FUN_089a03b0");
    virtual void notifyDownloadFinished() __asm__("FUN_0899f5ac");
    virtual void v14();
    virtual void requestAvailableStorages() __asm__("FUN_0899ec80");
    virtual void requestSupportedStorages() __asm__("FUN_0899ed08");
    virtual void v17();
    virtual void downloadCallstack(const CPhonebookStorageList &storages) __asm__("FUN_0899f4ec");
    virtual void notifyCallstackDLFinished() __asm__("FUN_0899ff64");
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void deleteStorage(const TelPhonebookStorage &storage, const int &deviceId, const int &type) __asm__("FUN_0899ee04");
    virtual void v24();
    virtual void autoStorageUpdate(const CPhonebookStorageList &storages) __asm__("FUN_0899f8e8");
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void checkAvailability() __asm__("FUN_0899ea70");
    virtual void setReloadCS(const int &reload) __asm__("FUN_0899f398");
    virtual void addReloadStorages(const CPhonebookStorageList &storages) __asm__("FUN_0899f7dc");
    virtual void postponeDelete(const TelPhonebookStorage &storage, const int &deviceId, const int &type) __asm__("FUN_0899ef64");
    virtual void v33();
    virtual void checkDelete() __asm__("FUN_0899f038");
    virtual void updateSimu() __asm__("FUN_0899fa24");
    virtual void retestConnectionState() __asm__("FUN_0899f148");
    virtual void errorStateTimedOut() __asm__("FUN_0899f268");
    virtual void testLDAvailable() __asm__("FUN_0899fd44");
    virtual void v39();
    virtual void setDownloadedStorages() __asm__("FUN_0899f680");
    virtual void checkConnectionInfo() __asm__("FUN_0899e628");

private:
    CPhonebookDownloadCtrl *m_ctrl;
    CHBString m_12;
};

enum ProfileStorageKind {
    PROFILE_SIM_OLD = 0,
    PROFILE_SIM_NEW = 1,
    PROFILE_ME_OLD = 2,
    PROFILE_ME_NEW = 3
};

class CProfileManagerClient {
public:
    CProfileManagerClient(CPhonebookDownloadCtrl *ctrl);
    virtual ~CProfileManagerClient();
    virtual void responseLockDatabaseResult(const int &result) __asm__("FUN_0899de80");
    virtual void responseDeviceConnectedResult(const int &result, int simNew, int meNew, int simOld, int meOld) __asm__("FUN_0899df2c");
    int requestDeviceConnected(const CHBString &bdAddr, const CHBString &simId, const CHBString &name) __asm__("FUN_0899e2e4");
    int requestDownloadFinished(int me, int sim) __asm__("FUN_0899e368");
    int requestDeviceDisconnected() __asm__("FUN_0899e3ac");
    unsigned getStorageId(ProfileStorageKind kind) __asm__("FUN_0899e004");

private:
    int m_4[6];
    CPhonebookDownloadCtrl *m_ctrl;
    int m_simOld;
    int m_simNew;
    int m_meOld;
    int m_meNew;
};

struct CPhonebookBluetoothDevice {
    char m_0[0xe8];
    CHBString m_friendlyName;
    char m_ec[0x118 - 0xec];
    int m_friendlyNameValidity;
};

struct CPhonebookBluetoothEntry {
    CHBString m_name;
    CHBString m_address;
    int m_8[4];
};

class CPhonebookBluetoothClient {
public:
    CPhonebookBluetoothClient(CPhonebookDownloadCtrl *ctrl);
    virtual ~CPhonebookBluetoothClient();
    CHBString getName(CHBString address) __asm__("FUN_0899d328");
    CHBString getAddress() __asm__("FUN_0899d1d0");

    int m_4[4];
    CPhonebookBluetoothDevice *m_device;
    int m_24[9];
    THBVector<CPhonebookBluetoothEntry> m_devices;
    CHBString m_address;
};

class CPdcDmsTransaction;
class CPdcDmsFacade;

class CPdcDmsClient {
public:
    CPdcDmsClient(CPhonebookDownloadCtrl *ctrl);
    virtual void v0();
    void updateDev2StorageID() __asm__("FUN_0899d83c");

private:
    CPhonebookDownloadCtrl *m_ctrl;
    CPdcDmsFacade *m_facade;
    CPdcDmsTransaction *m_transaction;
};

class CPhonebookStorageProtocols {
public:
    CPhonebookStorageProtocols();
    int &set(const TelPhonebookStorage &storage, const TelPhonebookProtocol &protocol) __asm__("FUN_089a1bbc");
    void clear() __asm__("FUN_089a0374");

private:
    int m_0[6];
};

class CPhonebookDownloadCtrlBase {
public:
    CPhonebookDownloadCtrlBase();
    virtual ~CPhonebookDownloadCtrlBase();
    virtual void v2();
    virtual void v3();
    virtual void setAvailable(int available) __asm__("FUN_091cb25c");
    virtual void setState(int state) __asm__("FUN_091cb23c");
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void requestStorageState(const int &state);
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void responseAuthenticate(const TelPhonebookStorage &storage, const int &result);

private:
    int m_4[30];
};

class CPhonebookDownloadCtrl : public CPhonebookDownloadCtrlBase {
public:
    CPhonebookDownloadCtrl(CTelephonyPhone *phone);
    virtual ~CPhonebookDownloadCtrl();
    virtual void requestStorageState(const int &state) __asm__("FUN_089a26ac");
    CPhonebookDeviceClient *getClient() __asm__("FUN_089a2636");
    CPhonebookDownloadCtrlFSM &getFSM() __asm__("FUN_089a26f0");
    CTelephonyPhone *getPhone() __asm__("FUN_089a279c");
    CProfileManagerClient &getProfileManager() __asm__("FUN_089a27ae");
    CPhonebookBluetoothClient &getBluetooth() __asm__("FUN_089a27c2");
    CPhonebookStorageList &getSupportedStorages() __asm__("FUN_089a27ea");
    CPhonebookStorageDeviceList &getAvailableStorages() __asm__("FUN_089a27fe");
    CPhonebookStorageProtocols &getProtocols() __asm__("FUN_089a2812");
    CPhonebookConnectionInfo &getConnectionInfo() __asm__("FUN_089a2826");
    void setClientBase(CPhonebookDeviceClient *client) __asm__("FUN_089a2704");
    void responseDownload(const int &result) __asm__("FUN_089a25bc");
    void responseAbort(const int &result) __asm__("FUN_089a260c");

    CPhonebookDeviceClient &getBluephone() { return m_bluephone; }
    CPhonebookDeviceClient &getNad() { return m_nad; }

    CTelephonyPhone *m_phone;
    CPhonebookDeviceClient m_bluephone;
    CPhonebookDeviceClient m_nad;
    CPhonebookDeviceClient *m_client;
    CPhonebookDownloadCtrlActionHandlerImpl m_actionHandler;
    CPhonebookDownloadCtrlFSM m_fsm;
    CProfileManagerClient m_profileManager;
    CPhonebookBluetoothClient m_bluetooth;
    CPhonebookStorageList m_supportedStorages;
    CPhonebookStorageDeviceList m_availableStorages;
    CPhonebookConnectionInfo m_connectionInfo;
    CPdcDmsClient m_database;
    int m_abortPending;
    int m_downloadPending;
    CPhonebookStorageProtocols m_protocols;
};

#endif
