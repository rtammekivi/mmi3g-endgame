/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 __movstrSI12_i4=0x0804d180 */
#include "CHBProxy.h"

struct CProxyHandle {
    int m_0[3];
};

class CHBByteBuffer {
public:
    CHBByteBuffer &operator=(const CHBByteBuffer &other) __asm__("FUN_0807d6b4");

private:
    int m_0;
};

class CNavValue81db978 {
public:
    CNavValue81db978 &operator=(const CNavValue81db978 &other) __asm__("FUN_081db978");

private:
    int m_0[5];
};

struct CSNCNavIntersectionZoomValues {
    const int &value60() const { return m_60; }
    const int &value64() const { return m_64; }
    const int &value68() const { return m_68; }

    CHBByteBuffer m_0;
    char m_pad4[20];
    CNavValue81db978 m_24;
    CProxyHandle m_44;
    unsigned short m_56;
    char m_pad58[2];
    int m_60;
    int m_64;
    int m_68;
    CHBByteBuffer m_72;
};

class CSNCNavIntersectionZoomEvent : public CHBProxyMessage {
public:
    const CSNCNavIntersectionZoomValues &values() const { return m_values; }

private:
    CSNCNavIntersectionZoomValues m_values;
};

class CSNCNavIntersectionZoomProxy : public CHBProxy {
public:
    void onMessage(const CSNCNavIntersectionZoomEvent &message) __asm__("FUN_081dc058");

private:
    CHBByteBuffer m_100;
    char m_pad104[20];
    CNavValue81db978 m_124;
    char m_pad144[32];
    CProxyHandle m_176;
    unsigned short m_188;
    char m_pad190[2];
    int m_192;
    int m_196;
    int m_200;
    CHBByteBuffer m_204;
};

void CSNCNavIntersectionZoomProxy::onMessage(const CSNCNavIntersectionZoomEvent &message)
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
                m_124 = message.values().m_24;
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
                m_176 = message.values().m_44;
                m_188 = message.values().m_56;
                m_192 = message.values().value60();
                m_196 = message.values().value64();
                m_200 = message.values().value68();
                break;
            case 0x80000001:
                m_176 = message.values().m_44;
                m_188 = message.values().m_56;
                m_204 = message.values().m_72;
                break;
            case 0x80000002:
                m_176 = message.values().m_44;
                m_188 = message.values().m_56;
                m_204 = message.values().m_72;
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_sequence);
}
