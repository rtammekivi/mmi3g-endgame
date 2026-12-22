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

class CNavValue81cfbb4 {
public:
    CNavValue81cfbb4 &operator=(const CNavValue81cfbb4 &other) __asm__("FUN_081cfbb4");

private:
    int m_0[3];
};

class CNavValue81cfc14 {
public:
    CNavValue81cfc14 &operator=(const CNavValue81cfc14 &other) __asm__("FUN_081cfc14");

private:
    int m_0;
};

class CNavValue81cfc76 {
public:
    CNavValue81cfc76 &operator=(const CNavValue81cfc76 &other) __asm__("FUN_081cfc76");

private:
    char m_0[8];
};

class CNavValue81cfd0e {
public:
    CNavValue81cfd0e &operator=(const CNavValue81cfd0e &other) __asm__("FUN_081cfd0e");

private:
    int m_0;
};

class CNavValue81cfd64 {
public:
    CNavValue81cfd64 &operator=(const CNavValue81cfd64 &other) __asm__("FUN_081cfd64");

private:
    char m_0[6];
};

class CNavValue81cfdd0 {
public:
    CNavValue81cfdd0 &operator=(const CNavValue81cfdd0 &other) __asm__("FUN_081cfdd0");

private:
    int m_0[3];
};

class CNavValue81cfe5c {
public:
    CNavValue81cfe5c &operator=(const CNavValue81cfe5c &other) __asm__("FUN_081cfe5c");

private:
    int m_0[7];
};

class CNavValue81cfed4 {
public:
    CNavValue81cfed4 &operator=(const CNavValue81cfed4 &other) __asm__("FUN_081cfed4");

private:
    int m_0[7];
};

class CNavValue81cff30 {
public:
    CNavValue81cff30 &operator=(const CNavValue81cff30 &other) __asm__("FUN_081cff30");

private:
    int m_0[4];
};

class CNavValue81d0774 {
public:
    CNavValue81d0774 &operator=(const CNavValue81d0774 &other) __asm__("FUN_081d0774");

private:
    int m_0[13];
};

class CNavValue81d115c {
public:
    CNavValue81d115c &operator=(const CNavValue81d115c &other) __asm__("FUN_081d115c");

private:
    int m_0[22];
};

struct CSNCNavRouteGuidanceValues {
    const int &value372() const { return m_372; }
    const int &value376() const { return m_376; }
    const int &value380() const { return m_380; }

    CNavValue81cfbb4 m_0;
    CHBString m_12;
    CHBString m_16;
    CHBString m_20;
    CHBString m_24;
    CHBByteBuffer m_28;
    CHBByteBuffer m_52;
    CNavValue81cfed4 m_76;
    CNavValue81cfc14 m_104;
    CNavValue81d115c m_108;
    CNavValue81d0774 m_196;
    unsigned short m_248;
    unsigned char m_250;
    char m_pad251[1];
    int m_252;
    unsigned char m_256;
    char m_pad257[1];
    CNavValue81cfd64 m_258;
    CNavValue81cfdd0 m_264;
    CNavValue81cfe5c m_276;
    CHBString m_304;
    CNavValue81cff30 m_308;
    CHBByteBuffer m_324;
    CProxyHandle m_348;
    unsigned short m_360;
    CNavValue81cfc76 m_362;
    unsigned char m_370;
    char m_pad371[1];
    int m_372;
    int m_376;
    int m_380;
    CNavValue81cfd0e m_384;
};

class CSNCNavRouteGuidanceEvent : public CHBProxyMessage {
public:
    const CSNCNavRouteGuidanceValues &values() const { return m_values; }

private:
    CSNCNavRouteGuidanceValues m_values;
};

class CSNCNavRouteGuidanceProxy : public CHBProxy {
public:
    void onMessage(const CSNCNavRouteGuidanceEvent &message) __asm__("FUN_081d1194");

private:
    CNavValue81cfbb4 m_100;
    CHBString m_112;
    CHBString m_116;
    CHBString m_120;
    CHBString m_124;
    CHBByteBuffer m_128;
    CHBByteBuffer m_152;
    CNavValue81cfed4 m_176;
    CNavValue81cfc14 m_204;
    CNavValue81d115c m_208;
    CNavValue81d0774 m_296;
    unsigned short m_348;
    unsigned char m_350;
    char m_pad351[1];
    int m_352;
    unsigned char m_356;
    char m_pad357[1];
    CNavValue81cfd64 m_358;
    CNavValue81cfdd0 m_364;
    CNavValue81cfe5c m_376;
    CHBString m_404;
    CNavValue81cff30 m_408;
    CHBByteBuffer m_424;
    char m_pad448[116];
    CProxyHandle m_564;
    unsigned short m_576;
    CNavValue81cfc76 m_578;
    unsigned char m_586;
    char m_pad587[1];
    int m_588;
    int m_592;
    int m_596;
    CNavValue81cfd0e m_600;
};

void CSNCNavRouteGuidanceProxy::onMessage(const CSNCNavRouteGuidanceEvent &message)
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
                m_116 = message.values().m_16;
                break;
            case 0xc0000003:
                m_120 = message.values().m_20;
                break;
            case 0xc0000004:
                m_124 = message.values().m_24;
                break;
            case 0xc0000005:
                m_128 = message.values().m_28;
                break;
            case 0xc0000006:
                m_152 = message.values().m_52;
                break;
            case 0xc0000012:
                m_176 = message.values().m_76;
                break;
            case 0xc0000007:
                m_204 = message.values().m_104;
                break;
            case 0xc0000008:
                m_208 = message.values().m_108;
                break;
            case 0xc0000009:
                m_296 = message.values().m_196;
                break;
            case 0xc000000a:
                m_348 = message.values().m_248;
                break;
            case 0xc000000b:
                m_350 = message.values().m_250;
                break;
            case 0xc000000c:
                m_352 = message.values().m_252;
                break;
            case 0xc000000d:
                m_356 = message.values().m_256;
                break;
            case 0xc000000e:
                m_358 = message.values().m_258;
                break;
            case 0xc000000f:
                m_364 = message.values().m_264;
                break;
            case 0xc0000010:
                m_376 = message.values().m_276;
                break;
            case 0xc0000011:
                m_404 = message.values().m_304;
                break;
            case 0xc0000013:
                m_408 = message.values().m_308;
                break;
            case 0xc0000014:
                m_424 = message.values().m_324;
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
                m_564 = message.values().m_348;
                m_576 = message.values().m_360;
                m_578 = message.values().m_362;
                break;
            case 0x80000001:
                m_564 = message.values().m_348;
                m_576 = message.values().m_360;
                m_578 = message.values().m_362;
                break;
            case 0x80000002:
                m_564 = message.values().m_348;
                m_576 = message.values().m_360;
                m_586 = message.values().m_370;
                m_578 = message.values().m_362;
                break;
            case 0x80000003:
                m_564 = message.values().m_348;
                m_588 = message.values().value372();
                m_592 = message.values().value376();
                m_596 = message.values().value380();
                break;
            case 0x80000004:
                m_564 = message.values().m_348;
                m_576 = message.values().m_360;
                m_600 = message.values().m_384;
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, message.m_sequence);
}
