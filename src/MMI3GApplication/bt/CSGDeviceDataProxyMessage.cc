/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */

#include "CHBProxy.h"

class CStringList {
public:
    CStringList &operator=(const CStringList &other) __asm__("FUN_0832d5f8");

private:
    int m_0[4];
};

class CStorageIds {
public:
    CStorageIds &operator=(const CStorageIds &other) __asm__("FUN_084cd800");

private:
    int m_0[4];
};

class CPhonebookEntries {
public:
    CPhonebookEntries &operator=(const CPhonebookEntries &other) __asm__("FUN_084cd840");

private:
    int m_0[4];
};

class CCallstackEntries {
public:
    CCallstackEntries &operator=(const CCallstackEntries &other) __asm__("FUN_084cd880");

private:
    int m_0[4];
};

class CStorageProperties {
public:
    CStorageProperties &operator=(const CStorageProperties &other) __asm__("FUN_084cd95c");

private:
    int m_0[4];
};

class CStorageCounts {
public:
    CStorageCounts &operator=(const CStorageCounts &other) __asm__("FUN_084cda38");

private:
    int m_0[4];
};

class CSGDeviceDataProxyData {
public:
    const int &value100() const { return m_value100; }
    const int &value104() const { return m_value104; }
    const int &value108() const { return m_value108; }
    const int &result() const { return m_result; }
    const CStorageIds &storages184() const { return m_storages184; }
    const CStringList &texts200() const { return m_texts200; }
    const CPhonebookEntries &entries216() const { return m_entries216; }
    const CCallstackEntries &calls232() const { return m_calls232; }
    const CStorageProperties &properties248() const { return m_properties248; }
    const CStorageCounts &counts264() const { return m_counts264; }
    const CStringList &texts280() const { return m_texts280; }
    const CStringList &texts296() const { return m_texts296; }
    const int &value312() const { return m_value312; }
    const int &value316() const { return m_value316; }
    const int &value320() const { return m_value320; }
    const int &value324() const { return m_value324; }
    const int &value328() const { return m_value328; }

private:
    int m_value100;
    int m_value104;
    int m_value108;
    int m_result;
    CStorageIds m_storages184;
    CStringList m_texts200;
    CPhonebookEntries m_entries216;
    CCallstackEntries m_calls232;
    CStorageProperties m_properties248;
    CStorageCounts m_counts264;
    CStringList m_texts280;
    CStringList m_texts296;
    int m_value312;
    int m_value316;
    int m_value320;
    int m_value324;
    int m_value328;
};

class CSGDeviceDataProxyMessage : public CHBProxyMessage {
public:
    const CSGDeviceDataProxyData &data() const { return m_data; }

private:
    CSGDeviceDataProxyData m_data;
};

class CSGDeviceDataProxy : public CHBProxy {
public:
    void handleMessage(const CSGDeviceDataProxyMessage &message) __asm__("FUN_084cf260");

private:
    int m_value100;
    int m_value104;
    int m_value108;
    char m_pad112[68];
    int m_result;
    CStorageIds m_storages184;
    CStringList m_texts200;
    CPhonebookEntries m_entries216;
    CCallstackEntries m_calls232;
    CStorageProperties m_properties248;
    CStorageCounts m_counts264;
    CStringList m_texts280;
    CStringList m_texts296;
    int m_value312;
    int m_value316;
    int m_value320;
    int m_value324;
    int m_value328;
};

extern const CHBProxyRequestMap requestMap __asm__("d_09cdea28");

void CSGDeviceDataProxy::handleMessage(const CSGDeviceDataProxyMessage &message)
{
    unsigned id = message.m_id;
    unsigned response = id;
    unsigned type = message.m_type;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Attribute:
        valid = 1;
    case CHBProxyMessage::AttributeError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_value100 = message.data().value100();
                break;
            case 0xc0000002:
                m_value104 = message.data().value104();
                break;
            case 0xc0000001:
                m_value108 = message.data().value108();
                break;
            }
        }
        break;
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_result = message.data().result();
                break;
            case 0x80000001:
                m_result = message.data().result();
                m_storages184 = message.data().storages184();
                m_texts200 = message.data().texts200();
                break;
            case 0x80000002:
                m_result = message.data().result();
                m_storages184 = message.data().storages184();
                break;
            case 0x80000003:
                m_result = message.data().result();
                m_entries216 = message.data().entries216();
                m_calls232 = message.data().calls232();
                break;
            case 0x80000004:
                m_result = message.data().result();
                m_texts200 = message.data().texts200();
                break;
            case 0x80000005:
                m_result = message.data().result();
                m_properties248 = message.data().properties248();
                m_counts264 = message.data().counts264();
                m_texts280 = message.data().texts280();
                m_texts296 = message.data().texts296();
                break;
            case 0x80000006:
                m_value312 = message.data().value312();
                break;
            case 0x80000007:
                m_value316 = message.data().value316();
                m_value320 = message.data().value320();
                break;
            case 0x80000008:
                m_result = message.data().result();
                break;
            case 0x80000009:
                m_result = message.data().result();
                break;
            case 0x8000000a:
                m_result = message.data().result();
                break;
            case 0x8000000b:
                m_value324 = message.data().value324();
                m_result = message.data().result();
                break;
            case 0x8000000c:
                m_value324 = message.data().value324();
                m_value328 = message.data().value328();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned mapped = requestMap.m_responseIds[id];
        if (mapped < 0xc0000000) {
            setAttributeState(mapped, 1);
            response = mapped;
        }
        break;
    }
    }
    dispatch(response, id, type, message.m_sequence);
}
