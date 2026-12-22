/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */

#include "CHBProxy.h"

class CHBString {
public:
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");

private:
    int m_0;
};

class CBTDeviceInfoList {
public:
    CBTDeviceInfoList &operator=(const CBTDeviceInfoList &other) __asm__("FUN_0848a168");

private:
    int m_0[9];
};

class CBTProfileIdList {
public:
    CBTProfileIdList &operator=(const CBTProfileIdList &other) __asm__("FUN_0848977c");

private:
    int m_0[4];
};

class CBTNameList {
public:
    CBTNameList &operator=(const CBTNameList &other) __asm__("FUN_0808ab5c");

private:
    int m_0[4];
};

class CBTDevice {
public:
    CBTDevice &operator=(const CBTDevice &other) __asm__("FUN_08f6e78c");

private:
    int m_0[5];
};

class CBTPasskey {
public:
    CBTPasskey &operator=(const CBTPasskey &other) __asm__("FUN_08489fe8");

private:
    int m_0[5];
};

class CSGBluetoothDeviceProxyData {
public:
    const int &value140() const { return m_value140; }
    const int &result() const { return m_result; }
    const CBTDeviceInfoList &info148() const { return m_info148; }
    const CBTProfileIdList &profileIds184() const { return m_profileIds184; }
    const CBTNameList &names200() const { return m_names200; }
    const CBTDevice &device216() const { return m_device216; }
    const int &value236() const { return m_value236; }
    const CBTPasskey &passkey240() const { return m_passkey240; }
    const CHBString &text260() const { return m_text260; }
    const int &value264() const { return m_value264; }

private:
    int m_value140;
    int m_result;
    CBTDeviceInfoList m_info148;
    CBTProfileIdList m_profileIds184;
    CBTNameList m_names200;
    CBTDevice m_device216;
    int m_value236;
    CBTPasskey m_passkey240;
    CHBString m_text260;
    int m_value264;
};

class CSGBluetoothDeviceProxyMessage : public CHBProxyMessage {
public:
    const CSGBluetoothDeviceProxyData &data() const { return m_data; }

private:
    CSGBluetoothDeviceProxyData m_data;
};

class CSGBluetoothDeviceProxy : public CHBProxy {
public:
    void handleMessage(const CSGBluetoothDeviceProxyMessage &message) __asm__("FUN_0848acec");

private:
    char m_pad100[40];
    int m_value140;
    int m_result;
    CBTDeviceInfoList m_info148;
    CBTProfileIdList m_profileIds184;
    CBTNameList m_names200;
    CBTDevice m_device216;
    int m_value236;
    CBTPasskey m_passkey240;
    CHBString m_text260;
    int m_value264;
};

extern const CHBProxyRequestMap requestMap __asm__("d_09cdcfb0");

void CSGBluetoothDeviceProxy::handleMessage(const CSGBluetoothDeviceProxyMessage &message)
{
    unsigned id = message.m_id;
    unsigned response = id;
    unsigned type = message.m_type;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000006:
                m_value140 = message.data().value140();
                break;
            case 0x80000007:
                m_value140 = message.data().value140();
                break;
            case 0x80000000:
                m_result = message.data().result();
                m_info148 = message.data().info148();
                break;
            case 0x80000003:
                m_result = message.data().result();
                m_profileIds184 = message.data().profileIds184();
                m_names200 = message.data().names200();
                break;
            case 0x80000001:
                m_result = message.data().result();
                break;
            case 0x80000002:
                m_result = message.data().result();
                break;
            case 0x80000005:
                m_device216 = message.data().device216();
                m_value236 = message.data().value236();
                break;
            case 0x80000008:
                m_value140 = message.data().value140();
                break;
            case 0x80000009:
                m_value140 = message.data().value140();
                break;
            case 0x8000000a:
                m_passkey240 = message.data().passkey240();
                m_value140 = message.data().value140();
                break;
            case 0x8000000b:
                m_text260 = message.data().text260();
                m_value140 = message.data().value140();
                break;
            case 0x8000000c:
                m_device216 = message.data().device216();
                m_value264 = message.data().value264();
                break;
            case 0x8000000d:
                m_device216 = message.data().device216();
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
