/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 memcpy=0x08049910 */
#include "CHBProxy.h"

extern CHBProxyRequestMap requestMap __asm__("d_09cdc7f4");

struct CTelephonyAttribute19 {
    CTelephonyAttribute19 &operator=(const CTelephonyAttribute19 &v) __asm__("FUN_08086194");
    char m_0[16];
};

struct CHBString {
    CHBString &operator=(const CHBString &v) __asm__("FUN_080641d0");
    char m_0[4];
};

struct CTelephonyAttribute10 {
    CTelephonyAttribute10 &operator=(const CTelephonyAttribute10 &v) __asm__("FUN_08f7e658");
    char m_0[44];
};

struct CTelephonyAttribute15 {
    CTelephonyAttribute15 &operator=(const CTelephonyAttribute15 &v) __asm__("FUN_080d6bd4");
    char m_0[16];
};

struct CTelephonyAttribute20 {
    CTelephonyAttribute20 &operator=(const CTelephonyAttribute20 &v) __asm__("FUN_0846b940");
    char m_0[8];
};

struct CTelephonyAttribute21 {
    CTelephonyAttribute21 &operator=(const CTelephonyAttribute21 &v) __asm__("FUN_0846d860");
    char m_0[16];
};

struct CTelephonyAttribute23 {
    CTelephonyAttribute23 &operator=(const CTelephonyAttribute23 &v) __asm__("FUN_0846b9d6");
    char m_0[12];
};

struct CTelephonyAttribute27 {
    CTelephonyAttribute27 &operator=(const CTelephonyAttribute27 &v) __asm__("FUN_0846bb0c");
    char m_0[24];
};

struct CTelephonyAttribute28 {
    char m_0[16];
};

class CSGTelephonyPayload {
public:
    const CTelephonyAttribute19 &attribute19() const { return m_attribute19; }
    const unsigned char &attribute17() const { return m_attribute17; }
    const int &attribute0() const { return m_attribute0; }
    const int &attribute18() const { return m_attribute18; }
    const int &attribute1() const { return m_attribute1; }
    const int &attribute2() const { return m_attribute2; }
    const int &attribute3() const { return m_attribute3; }
    const int &attribute5() const { return m_attribute5; }
    const unsigned short &attribute6() const { return m_attribute6; }
    const CHBString &attribute7() const { return m_attribute7; }
    const int &attribute8() const { return m_attribute8; }
    const int &attribute9() const { return m_attribute9; }
    const int &attribute4() const { return m_attribute4; }
    const CTelephonyAttribute10 &attribute10() const { return m_attribute10; }
    const CTelephonyAttribute10 &attribute22() const { return m_attribute22; }
    const CTelephonyAttribute10 &attribute11() const { return m_attribute11; }
    const CTelephonyAttribute10 &attribute12() const { return m_attribute12; }
    const CTelephonyAttribute10 &attribute13() const { return m_attribute13; }
    const CTelephonyAttribute10 &attribute14() const { return m_attribute14; }
    const CTelephonyAttribute15 &attribute15() const { return m_attribute15; }
    const CTelephonyAttribute15 &attribute16() const { return m_attribute16; }
    const CTelephonyAttribute20 &attribute20() const { return m_attribute20; }
    const CTelephonyAttribute21 &attribute21() const { return m_attribute21; }
    const CTelephonyAttribute23 &attribute23() const { return m_attribute23; }
    const int &attribute29() const { return m_attribute29; }
    const long long &attribute24() const { return m_attribute24; }
    const int &attribute25() const { return m_attribute25; }
    const CHBString &attribute26() const { return m_attribute26; }
    const CTelephonyAttribute27 &attribute27() const { return m_attribute27; }
    const CTelephonyAttribute28 &attribute28() const { return m_attribute28; }
    const unsigned char &attribute30() const { return m_attribute30; }
    const CHBString &attribute31() const { return m_attribute31; }
    const CHBString &attribute32() const { return m_attribute32; }
    const CHBString &attribute33() const { return m_attribute33; }
    const int &response0() const { return m_response0; }
    const int &response1() const { return m_response1; }
    const int &response13() const { return m_response13; }
    const int &response2_0() const { return m_response2_0; }
    const unsigned char &response2_1() const { return m_response2_1; }
    const int &response8() const { return m_response8; }
    const int &response15() const { return m_response15; }
    const int &response7() const { return m_response7; }
    const int &response9() const { return m_response9; }
    const int &response10() const { return m_response10; }
    const int &response6() const { return m_response6; }
    const int &response5() const { return m_response5; }
    const int &response4() const { return m_response4; }
    const int &response3() const { return m_response3; }
    const int &response11() const { return m_response11; }
    const int &response12() const { return m_response12; }
    const int &response14() const { return m_response14; }
    const int &response16() const { return m_response16; }
    const int &response17() const { return m_response17; }

private:
    CTelephonyAttribute19 m_attribute19;
    unsigned char m_attribute17;
    char m_pad17[3];
    int m_attribute0;
    int m_attribute18;
    int m_attribute1;
    int m_attribute2;
    int m_attribute3;
    int m_attribute5;
    unsigned short m_attribute6;
    char m_pad46[2];
    CHBString m_attribute7;
    int m_attribute8;
    int m_attribute9;
    int m_attribute4;
    CTelephonyAttribute10 m_attribute10;
    CTelephonyAttribute10 m_attribute22;
    CTelephonyAttribute10 m_attribute11;
    CTelephonyAttribute10 m_attribute12;
    CTelephonyAttribute10 m_attribute13;
    CTelephonyAttribute10 m_attribute14;
    CTelephonyAttribute15 m_attribute15;
    CTelephonyAttribute15 m_attribute16;
    CTelephonyAttribute20 m_attribute20;
    CTelephonyAttribute21 m_attribute21;
    CTelephonyAttribute23 m_attribute23;
    int m_attribute29;
    long long m_attribute24;
    int m_attribute25;
    CHBString m_attribute26;
    CTelephonyAttribute27 m_attribute27;
    CTelephonyAttribute28 m_attribute28;
    unsigned char m_attribute30;
    char m_pad457[3];
    CHBString m_attribute31;
    CHBString m_attribute32;
    CHBString m_attribute33;
    int m_response0;
    int m_response1;
    int m_response13;
    int m_response2_0;
    unsigned char m_response2_1;
    char m_pad489[3];
    int m_response8;
    int m_response15;
    int m_response7;
    int m_response9;
    int m_response10;
    int m_response6;
    int m_response5;
    int m_response4;
    int m_response3;
    int m_response11;
    int m_response12;
    int m_response14;
    int m_response16;
    int m_response17;
};

class CSGTelephonyProxyMessage : public CHBProxyMessage {
public:
    const CSGTelephonyPayload &payload() const { return m_payload; }

private:
    CSGTelephonyPayload m_payload;
};

class CSGTelephonyProxy : public CHBProxy {
public:
    void handleMessage(const CSGTelephonyProxyMessage &msg) __asm__("FUN_08470170");

private:
    CTelephonyAttribute19 m_attribute19;
    unsigned char m_attribute17;
    char m_pad117[3];
    int m_attribute0;
    int m_attribute18;
    int m_attribute1;
    int m_attribute2;
    int m_attribute3;
    int m_attribute5;
    unsigned short m_attribute6;
    char m_pad146[2];
    CHBString m_attribute7;
    int m_attribute8;
    int m_attribute9;
    int m_attribute4;
    CTelephonyAttribute10 m_attribute10;
    CTelephonyAttribute10 m_attribute22;
    CTelephonyAttribute10 m_attribute11;
    CTelephonyAttribute10 m_attribute12;
    CTelephonyAttribute10 m_attribute13;
    CTelephonyAttribute10 m_attribute14;
    CTelephonyAttribute15 m_attribute15;
    CTelephonyAttribute15 m_attribute16;
    CTelephonyAttribute20 m_attribute20;
    CTelephonyAttribute21 m_attribute21;
    CTelephonyAttribute23 m_attribute23;
    int m_attribute29;
    long long m_attribute24;
    int m_attribute25;
    CHBString m_attribute26;
    CTelephonyAttribute27 m_attribute27;
    CTelephonyAttribute28 m_attribute28;
    unsigned char m_attribute30;
    char m_pad557[3];
    CHBString m_attribute31;
    CHBString m_attribute32;
    CHBString m_attribute33;
    char m_pad572[212];
    int m_response0;
    int m_response1;
    int m_response13;
    int m_response2_0;
    unsigned char m_response2_1;
    char m_pad801[3];
    int m_response8;
    int m_response15;
    int m_response7;
    int m_response9;
    int m_response10;
    int m_response6;
    int m_response5;
    int m_response4;
    int m_response3;
    int m_response11;
    int m_response12;
    int m_response14;
    int m_response16;
    int m_response17;
};

void CSGTelephonyProxy::handleMessage(const CSGTelephonyProxyMessage &msg)
{
    unsigned type = msg.m_type;
    unsigned id = msg.m_id;
    unsigned responseId = id;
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
            case 0xc0000013:
                m_attribute19 = msg.payload().attribute19();
                break;
            case 0xc0000011:
                m_attribute17 = msg.payload().attribute17();
                break;
            case 0xc0000000:
                m_attribute0 = msg.payload().attribute0();
                break;
            case 0xc0000012:
                m_attribute18 = msg.payload().attribute18();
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
            case 0xc0000005:
                m_attribute5 = msg.payload().attribute5();
                break;
            case 0xc0000006:
                m_attribute6 = msg.payload().attribute6();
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
            case 0xc0000004:
                m_attribute4 = msg.payload().attribute4();
                break;
            case 0xc000000a:
                m_attribute10 = msg.payload().attribute10();
                break;
            case 0xc0000016:
                m_attribute22 = msg.payload().attribute22();
                break;
            case 0xc000000b:
                m_attribute11 = msg.payload().attribute11();
                break;
            case 0xc000000c:
                m_attribute12 = msg.payload().attribute12();
                break;
            case 0xc000000d:
                m_attribute13 = msg.payload().attribute13();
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
            case 0xc0000014:
                m_attribute20 = msg.payload().attribute20();
                break;
            case 0xc0000015:
                m_attribute21 = msg.payload().attribute21();
                break;
            case 0xc0000017:
                m_attribute23 = msg.payload().attribute23();
                break;
            case 0xc000001d:
                m_attribute29 = msg.payload().attribute29();
                break;
            case 0xc0000018:
                m_attribute24 = msg.payload().attribute24();
                break;
            case 0xc0000019:
                m_attribute25 = msg.payload().attribute25();
                break;
            case 0xc000001a:
                m_attribute26 = msg.payload().attribute26();
                break;
            case 0xc000001b:
                m_attribute27 = msg.payload().attribute27();
                break;
            case 0xc000001c:
                m_attribute28 = msg.payload().attribute28();
                break;
            case 0xc000001e:
                m_attribute30 = msg.payload().attribute30();
                break;
            case 0xc000001f:
                m_attribute31 = msg.payload().attribute31();
                break;
            case 0xc0000020:
                m_attribute32 = msg.payload().attribute32();
                break;
            case 0xc0000021:
                m_attribute33 = msg.payload().attribute33();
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
                m_response1 = msg.payload().response1();
                break;
            case 0x8000000d:
                m_response13 = msg.payload().response13();
                break;
            case 0x80000002:
                m_response2_0 = msg.payload().response2_0();
                m_response2_1 = msg.payload().response2_1();
                break;
            case 0x80000008:
                m_response8 = msg.payload().response8();
                break;
            case 0x8000000f:
                m_response15 = msg.payload().response15();
                break;
            case 0x80000007:
                m_response7 = msg.payload().response7();
                break;
            case 0x80000009:
                m_response9 = msg.payload().response9();
                break;
            case 0x8000000a:
                m_response10 = msg.payload().response10();
                break;
            case 0x80000006:
                m_response6 = msg.payload().response6();
                break;
            case 0x80000005:
                m_response5 = msg.payload().response5();
                break;
            case 0x80000004:
                m_response4 = msg.payload().response4();
                break;
            case 0x80000003:
                m_response3 = msg.payload().response3();
                break;
            case 0x8000000b:
                m_response11 = msg.payload().response11();
                break;
            case 0x8000000c:
                m_response12 = msg.payload().response12();
                break;
            case 0x8000000e:
                m_response14 = msg.payload().response14();
                break;
            case 0x80000010:
                m_response16 = msg.payload().response16();
                break;
            case 0x80000011:
                m_response17 = msg.payload().response17();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned request = requestMap.m_responseIds[id];
        if (request < 0xc0000000) {
            setAttributeState(request, 1);
            responseId = request;
        }
        break;
    }
    }
    dispatch(responseId, id, type, msg.m_sequence);
}
