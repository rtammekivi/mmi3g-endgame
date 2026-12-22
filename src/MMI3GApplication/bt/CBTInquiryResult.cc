/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN16CBTDeviceAddressC1Ev=0x08f6e750 _ZN16CBTRemoteServiceC1ERKS_=0x08f6ebd8 */
#include "CBTDeviceAddress.h"

class CValueStream;

struct CBTServiceClass {
    int status;
    int id;
    bool available;
};

class CBTServiceClassList {
public:
    int count() const { return m_count; }
    const CBTServiceClass &operator[](int i) const __asm__("FUN_08f6de98");
    void clear() __asm__("FUN_08f6dc10");

private:
    int m_count;
    int m_capacity;
    CBTServiceClass *m_data;
    CBTServiceClass m_default;
};

struct CBTProfileId {
    unsigned short uuid;
    unsigned char version[2];
};

class CBTProfileList {
public:
    void clear() __asm__("FUN_08f6dd30");

private:
    int m_count;
    int m_capacity;
    CBTProfileId *m_data;
    CBTProfileId m_default;
};

enum CBTDeviceStatus {
    DS_Unknown,
};

enum CBTDeviceConnection {
    DC_NotInRange,
};

struct CBTInquiryResult {
    int serviceStatus(int id) const __asm__("FUN_08f6ded0");
    CHBString name;
    CBTDeviceAddress address;
    CBTDeviceClass deviceClass;
    CBTDeviceStatus deviceStatus;
    CBTDeviceConnection connection;
    CBTServiceClassList services;
    unsigned rssi;
    CBTProfileList profiles;
};

CValueStream &operator>>(CValueStream &s, CHBString &v) __asm__("FUN_0807809c");
CValueStream &operator>>(CValueStream &s, CBTDeviceAddress &v) __asm__("FUN_08f6e770");
CValueStream &operator>>(CValueStream &s, CBTDeviceClass &v) __asm__("FUN_08f6ed4c");
CValueStream &operator>>(CValueStream &s, CBTDeviceStatus &v) __asm__("FUN_08f6d10c");
CValueStream &operator>>(CValueStream &s, CBTDeviceConnection &v) __asm__("FUN_08f6d148");
CValueStream &readServiceClasses(CBTServiceClassList &list, CValueStream &s) __asm__("FUN_08f6dc40");
CValueStream &operator>>(CValueStream &s, unsigned &v) __asm__("FUN_0805ed94");
CValueStream &readProfiles(CBTProfileList &list, CValueStream &s) __asm__("FUN_0848b690");
CValueStream &operator>>(CValueStream &s, CBTInquiryResult &v) __asm__("FUN_08f6dd60");

int CBTInquiryResult::serviceStatus(int id) const
{
    int status = 0;
    for (int i = 0; i < services.count(); i++) {
        if (id == services[i].id) {
            status = services[i].status;
            break;
        }
    }
    return status;
}

CValueStream &operator>>(CValueStream &s, CBTInquiryResult &v)
{
    s >> v.name;
    s >> v.address;
    s >> v.deviceClass;
    s >> v.deviceStatus;
    s >> v.connection;
    v.services.clear();
    readServiceClasses(v.services, s);
    s >> v.rssi;
    v.profiles.clear();
    readProfiles(v.profiles, s);
    return s;
}

struct CBTRemoteService {
    CBTRemoteService(const CBTRemoteService &other);
    CBTRemoteService &operator=(const CBTRemoteService &other) __asm__("FUN_08f6ec2c");
    int m_id;
    unsigned short m_profile;
    unsigned short m_version;
    CBTDeviceAddress m_address;
};

CBTRemoteService::CBTRemoteService(const CBTRemoteService &other)
{
    m_id = other.m_id;
    m_profile = other.m_profile;
    m_version = other.m_version;
    m_address = other.m_address;
}

CBTRemoteService &CBTRemoteService::operator=(const CBTRemoteService &other)
{
    if (this != &other) {
        m_id = other.m_id;
        m_profile = other.m_profile;
        m_version = other.m_version;
        m_address = other.m_address;
    }
    return *this;
}
