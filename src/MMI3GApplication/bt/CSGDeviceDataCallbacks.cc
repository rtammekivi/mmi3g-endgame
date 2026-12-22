/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN22DDNotificationConsumerC1Ev=0x084c4470 _ZN11StorageListC1Ev=0x084be93c _ZN11StorageListD1Ev=0x084bea9c */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo deviceDataTrace __asm__("d_09cde970");
extern const char msgNoProxy[] __asm__("s_0953b6a8");
extern const char msgUnknownLocation[] __asm__("s_0953b6e4");
extern const char msgUnknownObjectType[] __asm__("s_0953b6fc");
extern const char msgEmptyRole[] __asm__("s_0953b664");
extern const char msgCreateFailed[] __asm__("s_0953b688");

extern const char initProxyParams[] __asm__("d_09cde954");
extern const char roleKey[] __asm__("d_09cde944");
extern const char deleteEntryParams[] __asm__("d_09cde8b0");
extern const char entryKey[] __asm__("d_09cde8a0");
extern const char entryLocationKey[] __asm__("d_09cde890");
extern const char entryTypeKey[] __asm__("d_09cde880");
extern const char deleteAllParams[] __asm__("d_09cde864");
extern const char storageKey[] __asm__("d_09cde854");
extern const char locationKey[] __asm__("d_09cde844");
extern const char switchParams[] __asm__("d_09cde8dc");
extern const char switchStorageKey[] __asm__("d_09cde8cc");
extern const char downloadParams[] __asm__("d_09cde928");
extern const char firstStorageKey[] __asm__("d_09cde918");
extern const char secondStorageKey[] __asm__("d_09cde908");
extern const char thirdStorageKey[] __asm__("d_09cde8f8");

void getParam(const void *table, const void *key, int *value) __asm__("FUN_0807c07c");
void getStringParam(const void *table, const void *key, CHBString *value) __asm__("FUN_0807c09c");

enum DeleteLocation { DELETE_LOCATION_ALL, DELETE_LOCATION_PHONE, DELETE_LOCATION_SIM };
enum ObjectType { OBJECT_TYPE_CONTACT, OBJECT_TYPE_CALL, OBJECT_TYPE_MESSAGE };
enum Storage { STORAGE_PHONEBOOK, STORAGE_SIM, STORAGE_DIALLED, STORAGE_RECEIVED, STORAGE_MISSED };

class StorageList {
public:
    StorageList();
    ~StorageList();
    void append(const Storage &storage) __asm__("FUN_084bf96c");

private:
    int m_0[4];
};

class DDNotificationConsumer {
public:
    DDNotificationConsumer();

private:
    int m_0[4];
};

class CSGDeviceDataProxy {
public:
    void attach(unsigned id, DDNotificationConsumer *consumer) __asm__("FUN_084ceb80");
    int requestDeleteEntry(DDNotificationConsumer *consumer, int entry, const DeleteLocation &location, const ObjectType &type) __asm__("FUN_084ceca0");
    int requestDeleteAll(DDNotificationConsumer *consumer, const Storage &storage, const DeleteLocation &location) __asm__("FUN_084ced08");
    int requestDownload(DDNotificationConsumer *consumer, const StorageList &storages) __asm__("FUN_084cf198");
    int requestSwitch(DDNotificationConsumer *consumer, const StorageList &storages) __asm__("FUN_084cf1fc");
};

CSGDeviceDataProxy *createDeviceDataProxy(const char *role) __asm__("FUN_084ceadc");

extern CSGDeviceDataProxy *deviceDataProxy __asm__("d_09a3794c");
extern DDNotificationConsumer *deviceDataConsumer __asm__("d_09a37948");

int initDeviceDataProxyCallback() __asm__("FUN_084c44e0");

int initDeviceDataProxyCallback()
{
    CHBTrace trace(&deviceDataTrace);
    CHBString role;
    getStringParam(initProxyParams, roleKey, &role);
    if (role.isEmpty()) {
        trace.info(msgEmptyRole);
        return 0;
    }
    deviceDataProxy = createDeviceDataProxy(role.c_str());
    if (deviceDataProxy) {
        deviceDataConsumer = new DDNotificationConsumer;
        deviceDataProxy->attach(0x80000006, deviceDataConsumer);
        deviceDataProxy->attach(0xc0000001, deviceDataConsumer);
        deviceDataProxy->attach(0xc0000000, deviceDataConsumer);
        deviceDataProxy->attach(0xc0000002, deviceDataConsumer);
        deviceDataProxy->attach(0x80000007, deviceDataConsumer);
        deviceDataProxy->attach(0x8000000c, deviceDataConsumer);
    } else {
        trace.info(msgCreateFailed);
    }
    return 0;
}

int deleteEntryCallback() __asm__("FUN_084c460c");

int deleteEntryCallback()
{
    CHBTrace trace(&deviceDataTrace);
    if (!deviceDataProxy || !deviceDataConsumer) {
        trace.info(msgNoProxy);
    } else {
        int entry = -1;
        int locationParam = -1;
        int typeParam = -1;
        getParam(deleteEntryParams, entryKey, &entry);
        getParam(deleteEntryParams, entryLocationKey, &locationParam);
        getParam(deleteEntryParams, entryTypeKey, &typeParam);
        DeleteLocation location;
        ObjectType type;
        switch (locationParam) {
        case 0:
            location = DELETE_LOCATION_ALL;
            break;
        case 1:
            location = DELETE_LOCATION_SIM;
            break;
        case 2:
            location = DELETE_LOCATION_PHONE;
            break;
        default:
            trace.info(msgUnknownLocation);
        }
        switch (typeParam) {
        case 0:
            type = OBJECT_TYPE_CONTACT;
            break;
        case 1:
            type = OBJECT_TYPE_CALL;
            break;
        case 2:
            type = OBJECT_TYPE_MESSAGE;
            break;
        default:
            trace.info(msgUnknownObjectType);
        }
        deviceDataProxy->requestDeleteEntry(deviceDataConsumer, entry, location, type);
    }
    return 0;
}

int deleteAllCallback() __asm__("FUN_084c4734");

int deleteAllCallback()
{
    CHBTrace trace(&deviceDataTrace);
    if (!deviceDataProxy || !deviceDataConsumer) {
        trace.info(msgNoProxy);
    } else {
        int storageParam = -1;
        int locationParam = -1;
        getParam(deleteAllParams, storageKey, &storageParam);
        getParam(deleteAllParams, locationKey, &locationParam);
        Storage storage;
        DeleteLocation location;
        switch (storageParam) {
        case 0:
            storage = STORAGE_PHONEBOOK;
            break;
        case 1:
            storage = STORAGE_DIALLED;
            break;
        case 2:
            storage = STORAGE_RECEIVED;
            break;
        case 3:
            storage = STORAGE_MISSED;
            break;
        default:
            trace.info(msgUnknownLocation);
        }
        switch (locationParam) {
        case 0:
            location = DELETE_LOCATION_ALL;
            break;
        case 1:
            location = DELETE_LOCATION_SIM;
            break;
        case 2:
            location = DELETE_LOCATION_PHONE;
            break;
        default:
            trace.info(msgUnknownLocation);
        }
        deviceDataProxy->requestDeleteAll(deviceDataConsumer, storage, location);
    }
    return 0;
}

int downloadCallback() __asm__("FUN_084c4ce8");

int downloadCallback()
{
    CHBTrace trace(&deviceDataTrace);
    if (!deviceDataProxy || !deviceDataConsumer) {
        trace.info(msgNoProxy);
    } else {
        int storageParam = -1;
        getParam(switchParams, switchStorageKey, &storageParam);
        Storage storage;
        switch (storageParam) {
        case 0:
            storage = STORAGE_PHONEBOOK;
            break;
        case 1:
            storage = STORAGE_DIALLED;
            break;
        case 2:
            storage = STORAGE_RECEIVED;
            break;
        case 3:
            storage = STORAGE_MISSED;
            break;
        default:
            trace.info(msgUnknownLocation);
        }
        StorageList storages;
        storages.append(storage);
        deviceDataProxy->requestDownload(deviceDataConsumer, storages);
    }
    return 0;
}

int switchCallback() __asm__("FUN_084c4ddc");

int switchCallback()
{
    CHBTrace trace(&deviceDataTrace);
    StorageList storages;
    if (!deviceDataProxy || !deviceDataConsumer) {
        trace.info(msgNoProxy);
    } else {
        int first = -1;
        int second = -1;
        int third = -1;
        getParam(downloadParams, firstStorageKey, &first);
        getParam(downloadParams, secondStorageKey, &second);
        getParam(downloadParams, thirdStorageKey, &third);
        switch (first) {
        case 0:
            break;
        case 1:
            storages.append(STORAGE_PHONEBOOK);
            break;
        case 2:
            storages.append(STORAGE_SIM);
            break;
        case 3:
            storages.append(STORAGE_DIALLED);
            break;
        case 4:
            storages.append(STORAGE_RECEIVED);
            break;
        case 5:
            storages.append(STORAGE_MISSED);
            break;
        default:
            trace.info(msgUnknownLocation);
        }
        switch (second) {
        case 0:
            break;
        case 1:
            storages.append(STORAGE_PHONEBOOK);
            break;
        case 2:
            storages.append(STORAGE_SIM);
            break;
        case 3:
            storages.append(STORAGE_DIALLED);
            break;
        case 4:
            storages.append(STORAGE_RECEIVED);
            break;
        case 5:
            storages.append(STORAGE_MISSED);
            break;
        default:
            trace.info(msgUnknownLocation);
        }
        switch (third) {
        case 0:
            break;
        case 1:
            storages.append(STORAGE_PHONEBOOK);
            break;
        case 2:
            storages.append(STORAGE_SIM);
            break;
        case 3:
            storages.append(STORAGE_DIALLED);
            break;
        case 4:
            storages.append(STORAGE_RECEIVED);
            break;
        case 5:
            storages.append(STORAGE_MISSED);
            break;
        default:
            trace.info(msgUnknownLocation);
        }
        deviceDataProxy->requestSwitch(deviceDataConsumer, storages);
    }
    return 0;
}
