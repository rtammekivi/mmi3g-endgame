/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 __movstrSI12_i4=0x0804d180 */
#include "CHBProxy.h"

struct CProxyHandle {
    int m_0[3];
};

class CHBString {
public:
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");

private:
    int m_0;
};

class CNavValue8086194 {
public:
    CNavValue8086194 &operator=(const CNavValue8086194 &other) __asm__("FUN_08086194");

private:
    int m_0[4];
};

class CNavValue80b1208 {
public:
    CNavValue80b1208 &operator=(const CNavValue80b1208 &other) __asm__("FUN_080b1208");

private:
    int m_0;
};

class CNavValue81d7d30 {
public:
    CNavValue81d7d30 &operator=(const CNavValue81d7d30 &other) __asm__("FUN_081d7d30");

private:
    int m_0[8];
};

class CNavValue81d8a98 {
public:
    CNavValue81d8a98 &operator=(const CNavValue81d8a98 &other) __asm__("FUN_081d8a98");

private:
    int m_0[8];
};

class CNavValue8e3a2b0 {
public:
    CNavValue8e3a2b0 &operator=(const CNavValue8e3a2b0 &other) __asm__("FUN_08e3a2b0");

private:
    int m_0[26];
};

class CNavValue8e3abb0 {
public:
    CNavValue8e3abb0 &operator=(const CNavValue8e3abb0 &other) __asm__("FUN_08e3abb0");

private:
    int m_0[14];
};

struct CSNCNavLocationInputValues {
    const int &value140() const { return m_140; }
    const int &value144() const { return m_144; }
    const int &value192() const { return m_192; }
    const int &value328() const { return m_328; }
    const int &value332() const { return m_332; }
    const int &value336() const { return m_336; }
    const int &value340() const { return m_340; }
    const int &value452() const { return m_452; }
    const int &value456() const { return m_456; }
    const int &value460() const { return m_460; }

    int m_0;
    CNavValue81d7d30 m_4;
    CProxyHandle m_36;
    CHBString m_48;
    CNavValue81d8a98 m_52;
    CNavValue8e3abb0 m_84;
    int m_140;
    int m_144;
    unsigned char m_148;
    unsigned char m_149;
    char m_pad150[2];
    CNavValue80b1208 m_152;
    char m_pad156[12];
    CNavValue8086194 m_168;
    CHBString m_184;
    CHBString m_188;
    int m_192;
    CNavValue8e3abb0 m_196;
    unsigned char m_252;
    char m_pad253[3];
    CNavValue8e3abb0 m_256;
    CNavValue8086194 m_312;
    int m_328;
    int m_332;
    int m_336;
    int m_340;
    unsigned char m_344;
    char m_pad345[3];
    CNavValue8e3a2b0 m_348;
    int m_452;
    int m_456;
    int m_460;
    CHBString m_464;
    CNavValue80b1208 m_468;
    char m_pad472[12];
    CNavValue80b1208 m_484;
};

class CSNCNavLocationInputEvent : public CHBProxyMessage {
public:
    const CSNCNavLocationInputValues &values() const { return m_values; }

private:
    CSNCNavLocationInputValues m_values;
};

class CSNCNavLocationInputProxy : public CHBProxy {
public:
    void onMessage(const CSNCNavLocationInputEvent &message) __asm__("FUN_081d8abc");

private:
    int m_100;
    CNavValue81d7d30 m_104;
    char m_pad136[124];
    CProxyHandle m_260;
    CHBString m_272;
    CNavValue81d8a98 m_276;
    CNavValue8e3abb0 m_308;
    int m_364;
    int m_368;
    unsigned char m_372;
    unsigned char m_373;
    char m_pad374[2];
    CNavValue80b1208 m_376;
    char m_pad380[12];
    CNavValue8086194 m_392;
    CHBString m_408;
    CHBString m_412;
    int m_416;
    CNavValue8e3abb0 m_420;
    unsigned char m_476;
    char m_pad477[3];
    CNavValue8e3abb0 m_480;
    CNavValue8086194 m_536;
    int m_552;
    int m_556;
    int m_560;
    int m_564;
    unsigned char m_568;
    char m_pad569[3];
    CNavValue8e3a2b0 m_572;
    int m_676;
    int m_680;
    int m_684;
    CHBString m_688;
    CNavValue80b1208 m_692;
    char m_pad696[12];
    CNavValue80b1208 m_708;
};

void CSNCNavLocationInputProxy::onMessage(const CSNCNavLocationInputEvent &message)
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
                m_260 = message.values().m_36;
                m_272 = message.values().m_48;
                break;
            case 0x80000001:
                m_260 = message.values().m_36;
                m_276 = message.values().m_52;
                break;
            case 0x80000002:
                m_260 = message.values().m_36;
                m_308 = message.values().m_84;
                break;
            case 0x80000003:
                m_260 = message.values().m_36;
                m_364 = message.values().value140();
                m_368 = message.values().value144();
                break;
            case 0x80000004:
                m_260 = message.values().m_36;
                m_372 = message.values().m_148;
                m_373 = message.values().m_149;
                m_376 = message.values().m_152;
                m_392 = message.values().m_168;
                break;
            case 0x80000005:
                m_260 = message.values().m_36;
                m_408 = message.values().m_184;
                m_412 = message.values().m_188;
                m_416 = message.values().value192();
                break;
            case 0x80000006:
                m_260 = message.values().m_36;
                m_420 = message.values().m_196;
                break;
            case 0x80000007:
                m_260 = message.values().m_36;
                m_476 = message.values().m_252;
                m_480 = message.values().m_256;
                m_536 = message.values().m_312;
                break;
            case 0x8000000d:
                m_260 = message.values().m_36;
                m_552 = message.values().value328();
                m_556 = message.values().value332();
                m_560 = message.values().value336();
                m_564 = message.values().value340();
                m_568 = message.values().m_344;
                m_572 = message.values().m_348;
                break;
            case 0x80000008:
                m_260 = message.values().m_36;
                m_676 = message.values().value452();
                m_680 = message.values().value456();
                m_684 = message.values().value460();
                break;
            case 0x80000009:
                m_260 = message.values().m_36;
                m_688 = message.values().m_464;
                break;
            case 0x8000000a:
                m_260 = message.values().m_36;
                break;
            case 0x8000000b:
                m_260 = message.values().m_36;
                m_692 = message.values().m_468;
                break;
            case 0x8000000c:
                m_260 = message.values().m_36;
                m_708 = message.values().m_484;
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_sequence);
}
