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

class CHBByteBuffer {
public:
    CHBByteBuffer &operator=(const CHBByteBuffer &other) __asm__("FUN_0807d6b4");

private:
    int m_0[6];
};

class CNavLocation {
public:
    CNavLocation &operator=(const CNavLocation &other) __asm__("FUN_081b03bc");

private:
    int m_0;
};

class CNavValue81d2a8a {
public:
    CNavValue81d2a8a &operator=(const CNavValue81d2a8a &other) __asm__("FUN_081d2a8a");

private:
    int m_0[4];
};

class CNavValue81d2b58 {
public:
    CNavValue81d2b58 &operator=(const CNavValue81d2b58 &other) __asm__("FUN_081d2b58");

private:
    int m_0[6];
};

class CNavValue81d2c00 {
public:
    CNavValue81d2c00 &operator=(const CNavValue81d2c00 &other) __asm__("FUN_081d2c00");

private:
    int m_0[8];
};

class CNavValue81d3a68 {
public:
    CNavValue81d3a68 &operator=(const CNavValue81d3a68 &other) __asm__("FUN_081d3a68");

private:
    char m_0[999];
};

class CNavValue81d3b20 {
public:
    CNavValue81d3b20 &operator=(const CNavValue81d3b20 &other) __asm__("FUN_081d3b20");

private:
    int m_0[5];
};

class CNavValue8e3abb0 {
public:
    CNavValue8e3abb0 &operator=(const CNavValue8e3abb0 &other) __asm__("FUN_08e3abb0");

private:
    int m_0[14];
};

struct CSNCNavRouteValues {
    const int &value2268() const { return m_2268; }
    const int &value2380() const { return m_2380; }
    const int &value2384() const { return m_2384; }
    const int &value2388() const { return m_2388; }
    const int &value2412() const { return m_2412; }
    const int &value2416() const { return m_2416; }
    const int &value2420() const { return m_2420; }
    const int &value2428() const { return m_2428; }
    const int &value2464() const { return m_2464; }

    CNavValue81d2a8a m_0;
    unsigned char m_16;
    char m_pad17[3];
    CNavValue81d2c00 m_20;
    CProxyHandle m_52;
    unsigned short m_64;
    char m_pad66[2];
    CNavValue81d3a68 m_68;
    char m_pad1067[1201];
    int m_2268;
    CNavValue8e3abb0 m_2272;
    unsigned char m_2328;
    char m_pad2329[3];
    CHBByteBuffer m_2332;
    CNavValue81d2b58 m_2356;
    int m_2380;
    int m_2384;
    int m_2388;
    CNavValue81d3b20 m_2392;
    int m_2412;
    int m_2416;
    int m_2420;
    unsigned char m_2424;
    unsigned char m_2425;
    char m_pad2426[2];
    int m_2428;
    unsigned char m_2432;
    char m_pad2433[3];
    CHBByteBuffer m_2436;
    unsigned short m_2460;
    char m_pad2462[2];
    int m_2464;
    CHBString m_2468;
    CHBByteBuffer m_2472;
    CNavLocation m_2496;
};

class CSNCNavRouteEvent : public CHBProxyMessage {
public:
    const CSNCNavRouteValues &values() const { return m_values; }

private:
    CSNCNavRouteValues m_values;
};

class CSNCNavRouteProxy : public CHBProxy {
public:
    void onMessage(const CSNCNavRouteEvent &message) __asm__("FUN_081d3b44");

private:
    CNavValue81d2a8a m_100;
    unsigned char m_116;
    char m_pad117[3];
    CNavValue81d2c00 m_120;
    char m_pad152[112];
    CProxyHandle m_264;
    unsigned short m_276;
    char m_pad278[2];
    CNavValue81d3a68 m_280;
    char m_pad1279[1201];
    int m_2480;
    CNavValue8e3abb0 m_2484;
    unsigned char m_2540;
    char m_pad2541[3];
    CHBByteBuffer m_2544;
    CNavValue81d2b58 m_2568;
    int m_2592;
    int m_2596;
    int m_2600;
    CNavValue81d3b20 m_2604;
    int m_2624;
    int m_2628;
    int m_2632;
    unsigned char m_2636;
    unsigned char m_2637;
    char m_pad2638[2];
    int m_2640;
    unsigned char m_2644;
    char m_pad2645[3];
    CHBByteBuffer m_2648;
    unsigned short m_2672;
    char m_pad2674[2];
    int m_2676;
    CHBString m_2680;
    CHBByteBuffer m_2684;
    CNavLocation m_2708;
};

extern const CHBProxyRequestMap responseMap __asm__("d_09a7619c");

void CSNCNavRouteProxy::onMessage(const CSNCNavRouteEvent &message)
{
    unsigned id = message.m_id;
    unsigned attribute = id;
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
                m_116 = message.values().m_16;
                break;
            case 0xc0000002:
                m_120 = message.values().m_20;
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
                m_264 = message.values().m_52;
                m_276 = message.values().m_64;
                break;
            case 0x80000001:
                m_264 = message.values().m_52;
                m_276 = message.values().m_64;
                break;
            case 0x80000002:
                m_264 = message.values().m_52;
                m_276 = message.values().m_64;
                break;
            case 0x80000003:
                m_264 = message.values().m_52;
                break;
            case 0x80000004:
                m_264 = message.values().m_52;
                m_276 = message.values().m_64;
                m_280 = message.values().m_68;
                m_2480 = message.values().value2268();
                m_2484 = message.values().m_2272;
                break;
            case 0x80000005:
                m_264 = message.values().m_52;
                m_276 = message.values().m_64;
                break;
            case 0x80000006:
                m_264 = message.values().m_52;
                m_276 = message.values().m_64;
                m_2540 = message.values().m_2328;
                m_2544 = message.values().m_2332;
                break;
            case 0x80000007:
                m_264 = message.values().m_52;
                m_276 = message.values().m_64;
                m_2568 = message.values().m_2356;
                break;
            case 0x80000008:
                m_264 = message.values().m_52;
                m_276 = message.values().m_64;
                m_2592 = message.values().value2380();
                m_2596 = message.values().value2384();
                break;
            case 0x80000009:
                m_264 = message.values().m_52;
                m_2600 = message.values().value2388();
                m_2604 = message.values().m_2392;
                break;
            case 0x8000000a:
                m_264 = message.values().m_52;
                m_2624 = message.values().value2412();
                m_2628 = message.values().value2416();
                m_2632 = message.values().value2420();
                break;
            case 0x8000000b:
                m_264 = message.values().m_52;
                m_276 = message.values().m_64;
                break;
            case 0x8000000c:
                m_2636 = message.values().m_2424;
                m_2637 = message.values().m_2425;
                m_2640 = message.values().value2428();
                m_276 = message.values().m_64;
                m_2644 = message.values().m_2432;
                break;
            case 0x8000000d:
                m_264 = message.values().m_52;
                m_276 = message.values().m_64;
                m_2648 = message.values().m_2436;
                break;
            case 0x8000000e:
                m_264 = message.values().m_52;
                m_2672 = message.values().m_2460;
                break;
            case 0x8000000f:
                m_264 = message.values().m_52;
                m_2676 = message.values().value2464();
                m_2680 = message.values().m_2468;
                break;
            case 0x80000010:
                m_264 = message.values().m_52;
                m_2684 = message.values().m_2472;
                break;
            case 0x80000011:
                m_264 = message.values().m_52;
                m_2708 = message.values().m_2496;
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned mapped = responseMap.m_responseIds[id];
        if (mapped < 0xc0000000) {
            setAttributeState(mapped, 1);
            attribute = mapped;
        }
        break;
    }
    }
    dispatch(attribute, id, type, message.m_sequence);
}
