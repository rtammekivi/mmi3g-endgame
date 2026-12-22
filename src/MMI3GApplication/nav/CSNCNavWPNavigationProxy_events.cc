/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 __movstrSI12_i4=0x0804d180 */
#include "CHBProxy.h"

struct CProxyHandle {
    int m_0[3];
};

class CNavValue81de532 {
public:
    CNavValue81de532 &operator=(const CNavValue81de532 &other) __asm__("FUN_081de532");

private:
    int m_0[3];
};

class CNavValue81de58a {
public:
    CNavValue81de58a &operator=(const CNavValue81de58a &other) __asm__("FUN_081de58a");

private:
    int m_0[2];
};

class CNavValue81de5e4 {
public:
    CNavValue81de5e4 &operator=(const CNavValue81de5e4 &other) __asm__("FUN_081de5e4");

private:
    int m_0[4];
};

class CNavValue81de642 {
public:
    CNavValue81de642 &operator=(const CNavValue81de642 &other) __asm__("FUN_081de642");

private:
    int m_0[4];
};

class CNavValue81de6a2 {
public:
    CNavValue81de6a2 &operator=(const CNavValue81de6a2 &other) __asm__("FUN_081de6a2");

private:
    int m_0[3];
};

class CNavValue81de704 {
public:
    CNavValue81de704 &operator=(const CNavValue81de704 &other) __asm__("FUN_081de704");

private:
    int m_0;
};

class CNavValue81de790 {
public:
    CNavValue81de790 &operator=(const CNavValue81de790 &other) __asm__("FUN_081de790");

private:
    int m_0[9];
};

class CNavValue81de844 {
public:
    CNavValue81de844 &operator=(const CNavValue81de844 &other) __asm__("FUN_081de844");

private:
    char m_0[10];
};

class CNavValue81df8bc {
public:
    CNavValue81df8bc &operator=(const CNavValue81df8bc &other) __asm__("FUN_081df8bc");

private:
    char m_0[999];
};

class CNavValue8e3abb0 {
public:
    CNavValue8e3abb0 &operator=(const CNavValue8e3abb0 &other) __asm__("FUN_08e3abb0");

private:
    int m_0[14];
};

class CNavWaypointState {
public:
    virtual void read();

private:
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    unsigned short m_24;
    int m_28;
};

struct CSNCNavWPNavigationValues {
    const int &value1408() const { return m_1408; }
    const int &value1412() const { return m_1412; }
    const int &value1416() const { return m_1416; }
    const int &value1420() const { return m_1420; }
    const int &value1432() const { return m_1432; }
    const int &value2600() const { return m_2600; }
    const int &value2604() const { return m_2604; }
    const int &value2608() const { return m_2608; }

    CNavValue81de532 m_0;
    CNavValue81de58a m_12;
    CNavValue8e3abb0 m_20;
    CNavValue81de5e4 m_76;
    CNavValue81de642 m_92;
    CNavValue81de6a2 m_108;
    CNavValue81de6a2 m_120;
    CNavValue81de704 m_132;
    CNavValue81de790 m_136;
    CNavValue81de790 m_172;
    CNavValue81de844 m_208;
    CNavValue81de844 m_218;
    CProxyHandle m_228;
    unsigned char m_240;
    char m_pad241[3];
    CNavValue81df8bc m_244;
    char m_pad1243[109];
    CNavValue8e3abb0 m_1352;
    int m_1408;
    int m_1412;
    int m_1416;
    int m_1420;
    unsigned char m_1424;
    char m_pad1425[1];
    unsigned short m_1426;
    unsigned short m_1428;
    unsigned short m_1430;
    int m_1432;
    CNavValue81df8bc m_1436;
    char m_pad2435[109];
    unsigned short m_2544;
    char m_pad2546[2];
    CNavWaypointState m_2548;
    CNavValue81de844 m_2580;
    unsigned short m_2590;
    unsigned short m_2592;
    unsigned short m_2594;
    unsigned short m_2596;
    unsigned short m_2598;
    int m_2600;
    int m_2604;
    int m_2608;
};

class CSNCNavWPNavigationEvent : public CHBProxyMessage {
public:
    const CSNCNavWPNavigationValues &values() const { return m_values; }

private:
    CSNCNavWPNavigationValues m_values;
};

class CSNCNavWPNavigationProxy : public CHBProxy {
public:
    void onMessage(const CSNCNavWPNavigationEvent &message) __asm__("FUN_081df94c");

private:
    CNavValue81de532 m_100;
    CNavValue81de58a m_112;
    CNavValue8e3abb0 m_120;
    CNavValue81de5e4 m_176;
    CNavValue81de642 m_192;
    CNavValue81de6a2 m_208;
    CNavValue81de6a2 m_220;
    CNavValue81de704 m_232;
    CNavValue81de790 m_236;
    CNavValue81de790 m_272;
    CNavValue81de844 m_308;
    CNavValue81de844 m_318;
    char m_pad328[148];
    CProxyHandle m_476;
    unsigned char m_488;
    char m_pad489[3];
    CNavValue81df8bc m_492;
    char m_pad1491[109];
    CNavValue8e3abb0 m_1600;
    int m_1656;
    int m_1660;
    int m_1664;
    int m_1668;
    unsigned char m_1672;
    char m_pad1673[1];
    unsigned short m_1674;
    unsigned short m_1676;
    unsigned short m_1678;
    int m_1680;
    CNavValue81df8bc m_1684;
    char m_pad2683[109];
    unsigned short m_2792;
    char m_pad2794[2];
    CNavWaypointState m_2796;
    CNavValue81de844 m_2828;
    unsigned short m_2838;
    unsigned short m_2840;
    unsigned short m_2842;
    unsigned short m_2844;
    unsigned short m_2846;
    int m_2848;
    int m_2852;
    int m_2856;
};

void CSNCNavWPNavigationProxy::onMessage(const CSNCNavWPNavigationEvent &message)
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
                m_112 = message.values().m_12;
                break;
            case 0xc0000002:
                m_120 = message.values().m_20;
                break;
            case 0xc0000003:
                m_176 = message.values().m_76;
                break;
            case 0xc0000004:
                m_192 = message.values().m_92;
                break;
            case 0xc0000005:
                m_208 = message.values().m_108;
                break;
            case 0xc0000006:
                m_220 = message.values().m_120;
                break;
            case 0xc0000007:
                m_232 = message.values().m_132;
                break;
            case 0xc0000008:
                m_236 = message.values().m_136;
                break;
            case 0xc0000009:
                m_272 = message.values().m_172;
                break;
            case 0xc000000a:
                m_308 = message.values().m_208;
                break;
            case 0xc000000b:
                m_318 = message.values().m_218;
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
                m_476 = message.values().m_228;
                m_488 = message.values().m_240;
                m_492 = message.values().m_244;
                break;
            case 0x80000001:
                m_476 = message.values().m_228;
                m_1600 = message.values().m_1352;
                break;
            case 0x80000002:
                m_476 = message.values().m_228;
                m_1656 = message.values().value1408();
                break;
            case 0x80000003:
                m_476 = message.values().m_228;
                m_1660 = message.values().value1412();
                break;
            case 0x80000004:
                m_476 = message.values().m_228;
                m_1664 = message.values().value1416();
                m_1668 = message.values().value1420();
                m_1672 = message.values().m_1424;
                m_1674 = message.values().m_1426;
                m_1676 = message.values().m_1428;
                m_1678 = message.values().m_1430;
                break;
            case 0x80000005:
                m_476 = message.values().m_228;
                break;
            case 0x80000006:
                m_476 = message.values().m_228;
                m_1680 = message.values().value1432();
                m_1684 = message.values().m_1436;
                break;
            case 0x80000007:
                m_476 = message.values().m_228;
                m_2792 = message.values().m_2544;
                m_2796 = message.values().m_2548;
                m_2828 = message.values().m_2580;
                break;
            case 0x80000008:
                m_476 = message.values().m_228;
                m_2838 = message.values().m_2590;
                m_2840 = message.values().m_2592;
                m_2842 = message.values().m_2594;
                m_2844 = message.values().m_2596;
                break;
            case 0x80000009:
                m_476 = message.values().m_228;
                m_2846 = message.values().m_2598;
                break;
            case 0x8000000a:
                m_476 = message.values().m_228;
                break;
            case 0x8000000b:
                m_476 = message.values().m_228;
                m_2848 = message.values().value2600();
                m_2852 = message.values().value2604();
                m_2856 = message.values().value2608();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_sequence);
}
