/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CHBProxy.h"

class CSDTPServiceMapping {
public:
    CSDTPServiceMapping &operator=(const CSDTPServiceMapping &other) __asm__("FUN_08e4af84");

private:
    int m_0[2];
};

class CSDTPDataPacket {
public:
    CSDTPDataPacket &operator=(const CSDTPDataPacket &other) __asm__("FUN_08e4afe8");

private:
    int m_0[7];
};

class CHBByteList {
public:
    CHBByteList &operator=(const CHBByteList &other) __asm__("FUN_08086194");

private:
    int m_0[4];
};

struct CSNCSDTPValues {
    const unsigned short &value40() const { return m_40; }
    const unsigned short &value42() const { return m_42; }
    const int &value60() const { return m_60; }

    int m_0;
    CSDTPServiceMapping m_4;
    CSDTPDataPacket m_12;
    unsigned short m_40;
    unsigned short m_42;
    CHBByteList m_44;
    int m_60;
};

class CSNCSDTPEvent : public CHBProxyMessage {
public:
    const CSNCSDTPValues &values() const { return m_values; }

private:
    CSNCSDTPValues m_values;
};

class CSNCSDTPProxy : public CHBProxy {
public:
    void onMessage(const CSNCSDTPEvent &message) __asm__("FUN_08e4bf30");

private:
    int m_100;
    CSDTPServiceMapping m_104;
    CSDTPDataPacket m_112;
    char m_pad140[28];
    unsigned short m_168;
    unsigned short m_170;
    CHBByteList m_172;
    int m_188;
};

void CSNCSDTPProxy::onMessage(const CSNCSDTPEvent &message)
{
    unsigned id = message.m_id;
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
                m_100 = message.values().m_0;
                break;
            case 0xc0000001:
                m_104 = message.values().m_4;
                break;
            case 0xc0000002:
                m_112 = message.values().m_12;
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
            case 0x80000004:
                m_168 = message.values().value40();
                break;
            case 0x80000000:
                m_170 = message.values().value42();
                m_172 = message.values().m_44;
                break;
            case 0x80000001:
                m_188 = message.values().value60();
                break;
            case 0x80000002:
                m_188 = message.values().value60();
                break;
            case 0x80000003:
                m_188 = message.values().value60();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_sequence);
}
