/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/bt -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CBTDeviceAddressC1Ev=0x08f6e750 _ZN16CBTDeviceAddressC1ERK12CMostPayload=0x08f6eb00 _ZN16CBTDeviceAddressD1Ev=0x08f6e730 _ZN12CBTProfileIdC1Ev=0x08f6d364 _ZN12CBTProfileIdD1Ev=0x08f6d3a6 _ZN15CBTServiceClassC1Ev=0x08f6d184 _ZN15CBTServiceClassD1Ev=0x08f6d1a0 _ZN15CBTDeviceRecordC1Ev=0x08f6d6d8 _ZN15CBTDeviceRecordD1Ev=0x08f6d68c _ZN13CBTDeviceListC1Ev=0x08f6d7c0 _ZN13CBTDeviceListC1ERKS_=0x08f6e500 _ZN13CBTDeviceListD1Ev=0x08f6d7a8 _ZN11CBTFlagListC1Ei=0x0815b684 _ZN11CBTFlagListD1Ev=0x08111b6c */
#include "CHBTrace.h"
#include "CBTDeviceAddress.h"

enum ListChange {
    DeviceAdded,
    DeviceChanged,
    DeviceRemoved,
};

enum ServiceId {
    ServiceUnknown = 43,
    ServiceDialUp,
    ServiceFax,
    ServiceLan,
    ServiceSerial,
    ServicePhone = 80,
    ServicePhoneBook,
    ServiceAudio = 197,
    ServiceMessages = 199,
    ServiceObjectPush = 244,
};

enum ServiceStatus {
    ServiceDisconnected,
    ServiceConnecting,
    ServiceConnected,
    ServiceDisconnecting,
};

struct CBTServiceClass {
    CBTServiceClass();
    ~CBTServiceClass();
    int status;
    int id;
    unsigned char instance;
};

struct CBTProfileId {
    CBTProfileId();
    ~CBTProfileId();
    void read(const CMostPayload &payload) __asm__("FUN_08f6d3e0");
    unsigned short uuid;
    unsigned char major;
    unsigned char minor;
};

class CBTServiceClassList {
public:
    CBTServiceClassList &operator=(const CBTServiceClassList &other) __asm__("FUN_08f6e17c");
    int operator==(const CBTServiceClassList &other) const __asm__("FUN_08f6dfa8");
    void append(const CBTServiceClass &service) __asm__("FUN_08f81bd0");
    void clear() __asm__("FUN_08f6dc10");
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    CBTServiceClass *m_data;
    int m_default[3];
};

class CBTProfileIdList {
public:
    CBTProfileIdList &operator=(const CBTProfileIdList &other) __asm__("FUN_0848977c");
    void append(const CBTProfileId &profile) __asm__("FUN_0848083c");
    void clear() __asm__("FUN_08f6dd30");

private:
    int m_0[4];
};

class CBTClassOfDevice {
public:
    CBTClassOfDevice &operator=(const CMostPayload &payload) __asm__("FUN_08f6ee02");

private:
    unsigned m_value;
};

int operator==(const CBTDeviceAddress &a, const CBTDeviceAddress &b) __asm__("FUN_08f6e6b0");

struct CBTDeviceRecord {
    CBTDeviceRecord();
    ~CBTDeviceRecord();
    int operator!=(const CBTDeviceRecord &other) const __asm__("FUN_08f6e10c");
    CHBString name;
    CBTDeviceAddress address;
    CBTClassOfDevice classOfDevice;
    int security;
    int connection;
    CBTServiceClassList services;
    int profilesKnown;
    CBTProfileIdList profiles;
};

class CBTDeviceList {
public:
    CBTDeviceList();
    CBTDeviceList(const CBTDeviceList &other);
    ~CBTDeviceList();
    CBTDeviceList &operator=(const CBTDeviceList &other) __asm__("FUN_08f6e4dc");
    CBTDeviceRecord &operator[](int i) __asm__("FUN_08f6de84");
    int count() const __asm__("FUN_08f6d540");
    void append(const CBTDeviceRecord &record) __asm__("FUN_08f6e69c");

private:
    int m_0[23];
};

class CBTFlagList {
public:
    CBTFlagList(int capacity);
    ~CBTFlagList();
    int &operator[](int i) __asm__("FUN_08113974");
    void append(const int &value) __asm__("FUN_08116270");

private:
    int m_0[4];
};

class CMostPayloadValue {
public:
    const CMostPayload &get() const __asm__("FUN_0809baa4");

private:
    int m_0[4];
};

class CMostColumn {
    int m_0[4];
};

class CMostArrayFunction {
public:
    unsigned char count() const { return m_count; }

protected:
    const CHBString &text(const CMostColumn &column, int row) __asm__("FUN_08c62308");
    const CMostPayload &payload(const CMostColumn &column, int row) __asm__("FUN_08c6222c");
    int number(const CMostColumn &column, int row) __asm__("FUN_08c625b0");

    char m_0[434];
    unsigned char m_count;
};

class CPairedDevicesFunction : public CMostArrayFunction {
public:
    const CHBString &name(int row) { return text(m_name, row); }
    const CMostPayload &address(int row) { return payload(m_address, row); }
    const CMostPayload &classOfDevice(int row) { return payload(m_classOfDevice, row); }
    int security(int row) { return number(m_security, row); }
    int connection(int row) { return number(m_connection, row); }

private:
    int m_436;
    CMostColumn m_name;
    CMostColumn m_address;
    CMostColumn m_classOfDevice;
    CMostColumn m_security;
    CMostColumn m_connection;
};

class CDeviceServicesFunction : public CMostArrayFunction {
public:
    int status(int row) { return number(m_status, row); }
    const CMostPayload &address(int row) { return payload(m_address, row); }
    int instance(int row) { return number(m_instance, row); }
    int service(int row) { return number(m_service, row); }

private:
    int m_436;
    CMostColumn m_status;
    int m_456[8];
    CMostColumn m_address;
    CMostColumn m_instance;
    CMostColumn m_service;
};

class CDeviceProfilesFunction {
public:
    const CMostPayload &address() const { return m_address.get(); }
    const CMostPayload &profiles() const { return m_profiles.get(); }

private:
    char m_0[424];
    CMostPayloadValue m_address;
    int m_440[25];
    CMostPayloadValue m_profiles;
};

class CHBLogDevBluetooth {
public:
    CPairedDevicesFunction *pairedDevices() __asm__("FUN_08ff92b2");
    CDeviceServicesFunction *deviceServices() __asm__("FUN_08ff937a");
    CDeviceProfilesFunction *deviceProfiles() __asm__("FUN_08ff94ce");
};

class CGBTDeviceListListener {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void onDevice(const CBTDeviceRecord &record, ListChange change);
    virtual void onListComplete();
};

class CGBTDeviceListHandler {
public:
    void updateProfiles() __asm__("FUN_08f81888");
    void updateDevices() __asm__("FUN_08f81bec");
    void updateServices() __asm__("FUN_08f821b0");

private:
    int m_0;
    CGBTDeviceListListener *m_listener;
    CBTDeviceList m_devices;
    CHBLogDevBluetooth *m_device;
};

extern const CHBTraceInfo traceDeviceList __asm__("d_09d76b60");
extern const char deviceListSource[] __asm__("s_09936f44");
extern const char noAddress[] __asm__("s_09937048");
extern const char deviceNotFound[] __asm__("s_0993705c");
extern const char invalidSecurity[] __asm__("s_09937084");
extern const char invalidConnection[] __asm__("s_099370b4");
extern const char invalidConnectionEntry[] __asm__("s_099370e8");
extern const char unhandledStatus[] __asm__("s_09937118");
extern const char unknownService[] __asm__("s_09937140");

void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

void CGBTDeviceListHandler::updateProfiles()
{
    CHBTrace trace(&traceDeviceList);
    CDeviceProfilesFunction *function = m_device->deviceProfiles();
    CBTDeviceAddress address(function->address());
    CMostPayload profiles(function->profiles());

    if ((address.toString() == noAddress) == false) {
        bool found = false;
        for (int i = 0; i < m_devices.count(); i++) {
            if (address == m_devices[i].address) {
                m_devices[i].profilesKnown = 1;
                m_devices[i].profiles.clear();
                CBTProfileId profile;
                unsigned count = profiles.size() / 4;
                for (unsigned j = 0; j < count; j++) {
                    profile.read(profiles);
                    if (profile.uuid != 0xffff)
                        m_devices[i].profiles.append(profile);
                }
                m_listener->onDevice(m_devices[i], DeviceChanged);
                found = true;
                break;
            }
        }
        if (!found)
            trace.error(deviceNotFound, address.toString().c_str());
    }
}

void CGBTDeviceListHandler::updateDevices()
{
    CHBTrace trace(&traceDeviceList);
    unsigned char i = 0;
    int j;
    CBTDeviceRecord record;
    CBTDeviceList devices;
    unsigned count = m_device->pairedDevices()->count();
    int knownCount = m_devices.count();
    CBTServiceClass service;

    if (count != 0) {
        do {
            record.name = m_device->pairedDevices()->name(i);
            record.address = m_device->pairedDevices()->address(i);
            record.services.clear();
            record.profiles.clear();
            record.profilesKnown = 0;
            for (j = 0; j < knownCount; j++) {
                if (m_devices[j].address == record.address) {
                    record.services = m_devices[j].services;
                    record.profiles = m_devices[j].profiles;
                    record.profilesKnown = m_devices[j].profilesKnown;
                    break;
                }
            }
            record.classOfDevice = m_device->pairedDevices()->classOfDevice(i);
            switch (m_device->pairedDevices()->security(i)) {
            case 0:
                record.security = 0;
                break;
            case 1:
                record.security = 1;
                break;
            case 2:
                record.security = 2;
                break;
            default:
                trace.error(invalidSecurity, i);
                break;
            }
            switch (m_device->pairedDevices()->connection(i)) {
            case 0:
                record.connection = 0;
                break;
            case 1:
                record.connection = 1;
                break;
            case 2:
                record.connection = 2;
                break;
            case 3:
                record.connection = 3;
                break;
            default:
                trace.error(invalidConnection, i);
                hbFatal(163, deviceListSource, invalidConnectionEntry);
                break;
            }
            for (int k = 0; k < record.services.count(); k++)
                ;
            devices.append(record);
            i++;
        } while (i < count);
    }

    CBTFlagList removed(knownCount);
    for (j = 0; j < knownCount; j++)
        removed.append(1);
    for (i = 0; i < count; i++) {
        bool found = false;
        for (j = 0; j < knownCount; j++) {
            if (m_devices[j].address == devices[i].address) {
                removed[j] = 0;
                if (m_devices[j] != devices[i])
                    m_listener->onDevice(devices[i], DeviceChanged);
                found = true;
                break;
            }
        }
        if (!found)
            m_listener->onDevice(devices[i], DeviceAdded);
    }
    for (j = 0; j < knownCount; j++) {
        if (removed[j])
            m_listener->onDevice(m_devices[j], DeviceRemoved);
    }
    m_devices = devices;
    m_listener->onListComplete();
}

void CGBTDeviceListHandler::updateServices()
{
    CHBTrace trace(&traceDeviceList);
    unsigned count = m_device->deviceServices()->count();
    if (count != 0) {
        CBTDeviceList devices(m_devices);
        int j;
        CBTServiceClass service;
        CBTDeviceAddress address;

        for (j = 0; j < devices.count(); j++)
            devices[j].services.clear();
        for (unsigned char i = 0; i < count; i++) {
            address = m_device->deviceServices()->address(i);
            switch (m_device->deviceServices()->status(i)) {
            case 0:
                service.status = ServiceDisconnected;
                break;
            case 1:
                service.status = ServiceConnecting;
                break;
            case 2:
                service.status = ServiceConnected;
                break;
            case 3:
                service.status = ServiceDisconnecting;
                break;
            default:
                hbFatal(286, deviceListSource, unhandledStatus);
                break;
            }
            switch ((unsigned char)m_device->deviceServices()->service(i)) {
            case ServicePhone:
                service.id = ServicePhone;
                break;
            case ServicePhoneBook:
                service.id = ServicePhoneBook;
                break;
            case ServiceAudio:
                service.id = ServiceAudio;
                break;
            case ServiceObjectPush:
                service.id = ServiceObjectPush;
                break;
            case ServiceMessages:
                service.id = ServiceMessages;
                break;
            case ServiceLan:
                service.id = ServiceLan;
                break;
            case ServiceFax:
                service.id = ServiceFax;
                break;
            case ServiceSerial:
                service.id = ServiceSerial;
                break;
            case ServiceDialUp:
                service.id = ServiceDialUp;
                break;
            default:
                trace.error(unknownService, (unsigned char)m_device->deviceServices()->service(i));
                service.id = ServiceUnknown;
                break;
            }
            service.instance = m_device->deviceServices()->instance(i);
            for (j = 0; j < devices.count(); j++) {
                if (address == devices[j].address) {
                    devices[j].services.append(service);
                    break;
                }
            }
        }
        for (j = 0; j < m_devices.count(); j++) {
            if ((devices[j].services == m_devices[j].services) != true)
                m_listener->onDevice(devices[j], DeviceChanged);
            m_devices[j].services = devices[j].services;
        }
        m_devices = devices;
        m_listener->onListComplete();
    }
}
