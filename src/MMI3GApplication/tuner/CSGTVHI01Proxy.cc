/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "CHBProxy.h"

struct CTVHI01Attribute5 {
    CTVHI01Attribute5 &operator=(const CTVHI01Attribute5 &v) __asm__("FUN_08474bb8");
    char m_0[76];
};

struct CTVHI01Attribute4 {
    CTVHI01Attribute4 &operator=(const CTVHI01Attribute4 &v) __asm__("FUN_084765ec");
    char m_0[28];
};

struct CTVHI01Attribute13 {
    CTVHI01Attribute13 &operator=(const CTVHI01Attribute13 &v) __asm__("FUN_0807d6b4");
    char m_0[24];
};

struct CTVHI01Attribute17 {
    CTVHI01Attribute17 &operator=(const CTVHI01Attribute17 &v) __asm__("FUN_084767d4");
    char m_0[48];
};

struct CTVHI01Attribute18 {
    CTVHI01Attribute18 &operator=(const CTVHI01Attribute18 &v) __asm__("FUN_08474cdc");
    char m_0[72];
};

struct CTVHI01Attribute19 {
    int m_0[3];
};

struct CTVHI01Attribute21 {
    char m_0[6];
};

struct CTVHI01Attribute22 {
    CTVHI01Attribute22 &operator=(const CTVHI01Attribute22 &v) __asm__("FUN_08474d1c");
    char m_0[16];
};

struct CTVHI01Attribute23 {
    CTVHI01Attribute23 &operator=(const CTVHI01Attribute23 &v) __asm__("FUN_08476968");
    char m_0[44];
};

class CSGTVHI01Payload {
public:
    const CTVHI01Attribute5 &attribute5() const { return m_attribute5; }
    const int &attribute0() const { return m_attribute0; }
    const int &attribute1() const { return m_attribute1; }
    const int &attribute2() const { return m_attribute2; }
    const int &attribute3() const { return m_attribute3; }
    const CTVHI01Attribute4 &attribute4() const { return m_attribute4; }
    const unsigned char &attribute6() const { return m_attribute6; }
    const CTVHI01Attribute13 &attribute13() const { return m_attribute13; }
    const unsigned char &attribute7() const { return m_attribute7; }
    const CTVHI01Attribute13 &attribute8() const { return m_attribute8; }
    const unsigned char &attribute9() const { return m_attribute9; }
    const int &attribute10() const { return m_attribute10; }
    const long long &attribute11() const { return m_attribute11; }
    const int &attribute12() const { return m_attribute12; }
    const int &attribute14() const { return m_attribute14; }
    const int &attribute15() const { return m_attribute15; }
    const unsigned char &attribute16() const { return m_attribute16; }
    const CTVHI01Attribute17 &attribute17() const { return m_attribute17; }
    const CTVHI01Attribute18 &attribute18() const { return m_attribute18; }
    const CTVHI01Attribute19 &attribute19() const { return m_attribute19; }
    const int &attribute20() const { return m_attribute20; }
    const CTVHI01Attribute21 &attribute21() const { return m_attribute21; }
    const CTVHI01Attribute22 &attribute22() const { return m_attribute22; }
    const CTVHI01Attribute23 &attribute23() const { return m_attribute23; }
    const int &response0() const { return m_response0; }

private:
    CTVHI01Attribute5 m_attribute5;
    int m_attribute0;
    int m_attribute1;
    int m_attribute2;
    int m_attribute3;
    CTVHI01Attribute4 m_attribute4;
    unsigned char m_attribute6;
    char m_pad121[3];
    CTVHI01Attribute13 m_attribute13;
    unsigned char m_attribute7;
    char m_pad149[3];
    CTVHI01Attribute13 m_attribute8;
    unsigned char m_attribute9;
    char m_pad177[3];
    int m_attribute10;
    long long m_attribute11;
    int m_attribute12;
    int m_attribute14;
    int m_attribute15;
    unsigned char m_attribute16;
    char m_pad205[3];
    CTVHI01Attribute17 m_attribute17;
    CTVHI01Attribute18 m_attribute18;
    CTVHI01Attribute19 m_attribute19;
    int m_attribute20;
    CTVHI01Attribute21 m_attribute21;
    char m_pad350[2];
    CTVHI01Attribute22 m_attribute22;
    CTVHI01Attribute23 m_attribute23;
    int m_response0;
};

class CSGTVHI01ProxyMessage : public CHBProxyMessage {
public:
    const CSGTVHI01Payload &payload() const { return m_payload; }

private:
    CSGTVHI01Payload m_payload;
};

class CSGTVHI01Proxy : public CHBProxy {
public:
    void handleMessage(const CSGTVHI01ProxyMessage &msg) __asm__("FUN_084787e4");

private:
    CTVHI01Attribute5 m_attribute5;
    int m_attribute0;
    int m_attribute1;
    int m_attribute2;
    int m_attribute3;
    CTVHI01Attribute4 m_attribute4;
    unsigned char m_attribute6;
    char m_pad221[3];
    CTVHI01Attribute13 m_attribute13;
    unsigned char m_attribute7;
    char m_pad249[3];
    CTVHI01Attribute13 m_attribute8;
    unsigned char m_attribute9;
    char m_pad277[3];
    int m_attribute10;
    long long m_attribute11;
    int m_attribute12;
    int m_attribute14;
    int m_attribute15;
    unsigned char m_attribute16;
    char m_pad305[3];
    CTVHI01Attribute17 m_attribute17;
    CTVHI01Attribute18 m_attribute18;
    CTVHI01Attribute19 m_attribute19;
    int m_attribute20;
    CTVHI01Attribute21 m_attribute21;
    char m_pad450[2];
    CTVHI01Attribute22 m_attribute22;
    CTVHI01Attribute23 m_attribute23;
    char m_pad512[100];
    int m_response0;
};

void CSGTVHI01Proxy::handleMessage(const CSGTVHI01ProxyMessage &msg)
{
    unsigned type = msg.m_type;
    unsigned id = msg.m_id;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Attribute:
        valid = 1;
    case CHBProxyMessage::AttributeError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = msg.interfaceVersion();
                break;
            case 0xc0000005:
                m_attribute5 = msg.payload().attribute5();
                break;
            case 0xc0000000:
                m_attribute0 = msg.payload().attribute0();
                break;
            case 0xc0000001:
                m_attribute1 = msg.payload().attribute1();
                break;
            case 0xc0000002:
                m_attribute2 = msg.payload().attribute2();
                break;
            case 0xc0000003:
                m_attribute3 = msg.payload().attribute3();
                break;
            case 0xc0000004:
                m_attribute4 = msg.payload().attribute4();
                break;
            case 0xc0000006:
                m_attribute6 = msg.payload().attribute6();
                break;
            case 0xc000000d:
                m_attribute13 = msg.payload().attribute13();
                break;
            case 0xc0000007:
                m_attribute7 = msg.payload().attribute7();
                break;
            case 0xc0000008:
                m_attribute8 = msg.payload().attribute8();
                break;
            case 0xc0000009:
                m_attribute9 = msg.payload().attribute9();
                break;
            case 0xc000000a:
                m_attribute10 = msg.payload().attribute10();
                break;
            case 0xc000000b:
                m_attribute11 = msg.payload().attribute11();
                break;
            case 0xc000000c:
                m_attribute12 = msg.payload().attribute12();
                break;
            case 0xc000000e:
                m_attribute14 = msg.payload().attribute14();
                break;
            case 0xc000000f:
                m_attribute15 = msg.payload().attribute15();
                break;
            case 0xc0000010:
                m_attribute16 = msg.payload().attribute16();
                break;
            case 0xc0000011:
                m_attribute17 = msg.payload().attribute17();
                break;
            case 0xc0000012:
                m_attribute18 = msg.payload().attribute18();
                break;
            case 0xc0000013:
                m_attribute19 = msg.payload().attribute19();
                break;
            case 0xc0000014:
                m_attribute20 = msg.payload().attribute20();
                break;
            case 0xc0000015:
                m_attribute21 = msg.payload().attribute21();
                break;
            case 0xc0000016:
                m_attribute22 = msg.payload().attribute22();
                break;
            case 0xc0000017:
                m_attribute23 = msg.payload().attribute23();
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
                m_response0 = msg.payload().response0();
                break;
            case 0x80000001:
                m_response0 = msg.payload().response0();
                break;
            case 0x8000000e:
                m_response0 = msg.payload().response0();
                break;
            case 0x80000002:
                m_response0 = msg.payload().response0();
                break;
            case 0x80000003:
                m_response0 = msg.payload().response0();
                break;
            case 0x80000011:
                m_response0 = msg.payload().response0();
                break;
            case 0x80000004:
                m_response0 = msg.payload().response0();
                break;
            case 0x8000000d:
                m_response0 = msg.payload().response0();
                break;
            case 0x80000005:
                m_response0 = msg.payload().response0();
                break;
            case 0x80000006:
                m_response0 = msg.payload().response0();
                break;
            case 0x80000007:
                m_response0 = msg.payload().response0();
                break;
            case 0x8000000c:
                m_response0 = msg.payload().response0();
                break;
            case 0x80000008:
                m_response0 = msg.payload().response0();
                break;
            case 0x80000009:
                m_response0 = msg.payload().response0();
                break;
            case 0x8000000a:
                m_response0 = msg.payload().response0();
                break;
            case 0x8000000b:
                m_response0 = msg.payload().response0();
                break;
            case 0x8000000f:
                m_response0 = msg.payload().response0();
                break;
            case 0x80000010:
                m_response0 = msg.payload().response0();
                break;
            case 0x80000012:
                m_response0 = msg.payload().response0();
                break;
            case 0x80000013:
                m_response0 = msg.payload().response0();
                break;
            case 0x80000014:
                m_response0 = msg.payload().response0();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, msg.m_sequence);
}
