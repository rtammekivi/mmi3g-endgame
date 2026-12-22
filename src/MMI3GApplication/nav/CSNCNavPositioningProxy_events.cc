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

class CNavValue81d59f6 {
public:
    CNavValue81d59f6 &operator=(const CNavValue81d59f6 &other) __asm__("FUN_081d59f6");

private:
    char m_0[6];
};

class CNavValue81d5acc {
public:
    CNavValue81d5acc &operator=(const CNavValue81d5acc &other) __asm__("FUN_081d5acc");

private:
    int m_0[10];
};

class CNavValue81d5bee {
public:
    CNavValue81d5bee &operator=(const CNavValue81d5bee &other) __asm__("FUN_081d5bee");

private:
    int m_0[4];
};

class CNavValue81d5c80 {
public:
    CNavValue81d5c80 &operator=(const CNavValue81d5c80 &other) __asm__("FUN_081d5c80");

private:
    int m_0[11];
};

class CNavValue81d5d24 {
public:
    CNavValue81d5d24 &operator=(const CNavValue81d5d24 &other) __asm__("FUN_081d5d24");

private:
    int m_0[14];
};

class CNavValue81d6264 {
public:
    CNavValue81d6264 &operator=(const CNavValue81d6264 &other) __asm__("FUN_081d6264");

private:
    int m_0[12];
};

class CNavValue8df096c {
public:
    CNavValue8df096c &operator=(const CNavValue8df096c &other) __asm__("FUN_08df096c");

private:
    int m_0[9];
};

class CNavValue8e3abb0 {
public:
    CNavValue8e3abb0 &operator=(const CNavValue8e3abb0 &other) __asm__("FUN_08e3abb0");

private:
    int m_0[14];
};

struct CSNCNavPositioningValues {
    const int &value324() const { return m_324; }
    const int &value328() const { return m_328; }
    const int &value332() const { return m_332; }

    CNavValue81d6264 m_0;
    CNavValue8df096c m_48;
    CNavValue81d59f6 m_84;
    unsigned char m_90;
    char m_pad91[1];
    CNavValue81d5acc m_92;
    int m_132;
    CNavValue81d5c80 m_136;
    int m_180;
    CNavValue81d5d24 m_184;
    CNavValue81d5bee m_240;
    CProxyHandle m_256;
    CNavValue8e3abb0 m_268;
    int m_324;
    int m_328;
    int m_332;
    CHBByteBuffer m_336;
};

class CSNCNavPositioningEvent : public CHBProxyMessage {
public:
    const CSNCNavPositioningValues &values() const { return m_values; }

private:
    CSNCNavPositioningValues m_values;
};

class CSNCNavPositioningProxy : public CHBProxy {
public:
    void onMessage(const CSNCNavPositioningEvent &message) __asm__("FUN_081d6890");

private:
    CNavValue81d6264 m_100;
    CNavValue8df096c m_148;
    CNavValue81d59f6 m_184;
    unsigned char m_190;
    char m_pad191[1];
    CNavValue81d5acc m_192;
    int m_232;
    CNavValue81d5c80 m_236;
    int m_280;
    CNavValue81d5d24 m_284;
    char m_pad340[64];
    CNavValue81d5bee m_404;
    CProxyHandle m_420;
    CNavValue8e3abb0 m_432;
    int m_488;
    int m_492;
    int m_496;
    CHBByteBuffer m_500;
};

void CSNCNavPositioningProxy::onMessage(const CSNCNavPositioningEvent &message)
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
                m_148 = message.values().m_48;
                break;
            case 0xc0000002:
                m_184 = message.values().m_84;
                break;
            case 0xc0000003:
                m_190 = message.values().m_90;
                break;
            case 0xc0000004:
                m_192 = message.values().m_92;
                break;
            case 0xc0000005:
                m_232 = message.values().m_132;
                break;
            case 0xc0000006:
                m_236 = message.values().m_136;
                break;
            case 0xc0000007:
                m_280 = message.values().m_180;
                break;
            case 0xc0000008:
                m_284 = message.values().m_184;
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
                m_404 = message.values().m_240;
                break;
            case 0x80000001:
                m_420 = message.values().m_256;
                m_432 = message.values().m_268;
                break;
            case 0x80000002:
                m_420 = message.values().m_256;
                m_488 = message.values().value324();
                m_492 = message.values().value328();
                m_496 = message.values().value332();
                break;
            case 0x80000003:
                m_420 = message.values().m_256;
                m_500 = message.values().m_336;
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_sequence);
}
