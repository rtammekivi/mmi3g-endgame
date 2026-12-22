/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/bt -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */

#include "CHBProxy.h"

class CBTConnectionEntries {
public:
    CBTConnectionEntries &operator=(const CBTConnectionEntries &entries) __asm__("FUN_08f73c12");

private:
    int m_0[4];
};

struct CSGBluetoothDeviceAttributes {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    CBTConnectionEntries m_entries;
};

class CSGBluetoothDeviceProxyMessage : public CHBProxyMessage {
public:
    const int &value0() const { return m_attributes.m_0; }
    const int &value4() const { return m_attributes.m_4; }
    const int &value8() const { return m_attributes.m_8; }
    const int &value12() const { return m_attributes.m_12; }
    const CBTConnectionEntries &entries() const { return m_attributes.m_entries; }

private:
    CSGBluetoothDeviceAttributes m_attributes;
};

class CSGBluetoothDeviceProxy : public CHBProxy {
public:
    void handleMessage(const CSGBluetoothDeviceProxyMessage &message) __asm__("FUN_08fb61d4");

private:
    int m_100;
    int m_104;
    int m_108;
    int m_112;
    CBTConnectionEntries m_entries;
};

void CSGBluetoothDeviceProxy::handleMessage(const CSGBluetoothDeviceProxyMessage &message)
{
    unsigned id = message.m_id;
    unsigned type = message.m_type;
    unsigned response = id;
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
                m_100 = message.value0();
                break;
            case 0xc0000001:
                m_104 = message.value4();
                break;
            case 0xc0000003:
                m_108 = message.value8();
                break;
            case 0xc0000002:
                m_112 = message.value12();
                break;
            case 0xc0000004:
                m_entries = message.entries();
                break;
            }
        }
        break;
    }
    dispatch(response, id, type, message.m_sequence);
}
