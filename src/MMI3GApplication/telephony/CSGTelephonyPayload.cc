/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN21CTelephonyAttribute19C1Ev=0x08085636 _ZN21CTelephonyAttribute10C1Ev=0x08f7e2e8 _ZN21CTelephonyAttribute15C1Ev=0x08073e7c _ZN21CTelephonyAttribute20C1Ev=0x0846b924 _ZN21CTelephonyAttribute21C1Ev=0x08414084 _ZN21CTelephonyAttribute23C1Ev=0x0846b9c0 _ZN21CTelephonyAttribute27C1Ev=0x08414b24 _ZN19CSGTelephonyPayloadC1ERKS_=0x08471580 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "CHBString.h"

struct CTelephonyAttribute19 {
    CTelephonyAttribute19();
    CTelephonyAttribute19 &operator=(const CTelephonyAttribute19 &v) __asm__("FUN_08086194");
    char m_0[16];
};

struct CTelephonyAttribute10 {
    CTelephonyAttribute10();
    CTelephonyAttribute10 &operator=(const CTelephonyAttribute10 &v) __asm__("FUN_08f7e658");
    char m_0[44];
};

struct CTelephonyAttribute15 {
    CTelephonyAttribute15();
    CTelephonyAttribute15 &operator=(const CTelephonyAttribute15 &v) __asm__("FUN_080d6bd4");
    char m_0[16];
};

struct CTelephonyAttribute20 {
    CTelephonyAttribute20();
    CTelephonyAttribute20 &operator=(const CTelephonyAttribute20 &v) __asm__("FUN_0846b940");
    char m_0[8];
};

struct CTelephonyAttribute21 {
    CTelephonyAttribute21();
    CTelephonyAttribute21 &operator=(const CTelephonyAttribute21 &v) __asm__("FUN_0846d860");
    char m_0[16];
};

struct CTelephonyAttribute23 {
    CTelephonyAttribute23();
    CTelephonyAttribute23 &operator=(const CTelephonyAttribute23 &v) __asm__("FUN_0846b9d6");
    char m_0[12];
};

struct CTelephonyAttribute27 {
    CTelephonyAttribute27();
    CTelephonyAttribute27 &operator=(const CTelephonyAttribute27 &v) __asm__("FUN_0846bb0c");
    char m_0[24];
};

struct CTelephonyAttribute28 {
    char m_0[16];
};

struct CTelephonyDuration {
    int m_0;
    int m_4;
};

class CSGTelephonyPayload {
public:
    CSGTelephonyPayload(const CSGTelephonyPayload &payload);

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
    CTelephonyDuration m_attribute24;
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

CSGTelephonyPayload::CSGTelephonyPayload(const CSGTelephonyPayload &payload)
{
    m_attribute19 = payload.m_attribute19;
    m_attribute17 = payload.m_attribute17;
    m_attribute0 = payload.m_attribute0;
    m_attribute18 = payload.m_attribute18;
    m_attribute1 = payload.m_attribute1;
    m_attribute2 = payload.m_attribute2;
    m_attribute3 = payload.m_attribute3;
    m_attribute5 = payload.m_attribute5;
    m_attribute6 = payload.m_attribute6;
    m_attribute7 = payload.m_attribute7;
    m_attribute8 = payload.m_attribute8;
    m_attribute9 = payload.m_attribute9;
    m_attribute4 = payload.m_attribute4;
    m_attribute10 = payload.m_attribute10;
    m_attribute22 = payload.m_attribute22;
    m_attribute11 = payload.m_attribute11;
    m_attribute12 = payload.m_attribute12;
    m_attribute13 = payload.m_attribute13;
    m_attribute14 = payload.m_attribute14;
    m_attribute15 = payload.m_attribute15;
    m_attribute16 = payload.m_attribute16;
    m_attribute20 = payload.m_attribute20;
    m_attribute21 = payload.m_attribute21;
    m_attribute23 = payload.m_attribute23;
    m_attribute29 = payload.m_attribute29;
    m_attribute24 = payload.m_attribute24;
    m_attribute25 = payload.m_attribute25;
    m_attribute26 = payload.m_attribute26;
    m_attribute27 = payload.m_attribute27;
    m_attribute28 = payload.m_attribute28;
    m_attribute30 = payload.m_attribute30;
    m_attribute31 = payload.m_attribute31;
    m_attribute32 = payload.m_attribute32;
    m_attribute33 = payload.m_attribute33;
    m_response0 = payload.m_response0;
    m_response1 = payload.m_response1;
    m_response13 = payload.m_response13;
    m_response2_0 = payload.m_response2_0;
    m_response2_1 = payload.m_response2_1;
    m_response8 = payload.m_response8;
    m_response15 = payload.m_response15;
    m_response7 = payload.m_response7;
    m_response9 = payload.m_response9;
    m_response10 = payload.m_response10;
    m_response6 = payload.m_response6;
    m_response5 = payload.m_response5;
    m_response4 = payload.m_response4;
    m_response3 = payload.m_response3;
    m_response11 = payload.m_response11;
    m_response12 = payload.m_response12;
    m_response14 = payload.m_response14;
    m_response16 = payload.m_response16;
    m_response17 = payload.m_response17;
}
