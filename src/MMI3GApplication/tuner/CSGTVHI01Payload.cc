/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CTVHI01Attribute5C1Ev=0x08474750 _ZN17CTVHI01Attribute4C1Ev=0x08475090 _ZN18CTVHI01Attribute13C1Ev=0x0807dd08 _ZN18CTVHI01Attribute17C1Ev=0x0847516c _ZN18CTVHI01Attribute18C1Ev=0x084749ec _ZN18CTVHI01Attribute19C1Ev=0x08474888 _ZN18CTVHI01Attribute21C1Ev=0x084748a6 _ZN18CTVHI01Attribute22C1Ev=0x08474aec _ZN18CTVHI01Attribute23C1Ev=0x084754dc _ZN18CTVHI01Attribute11C1Ev=0x08424b64 _ZN16CSGTVHI01PayloadC1ERKS_=0x08479e98 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
struct CTVHI01Attribute5 {
    CTVHI01Attribute5();
    CTVHI01Attribute5 &operator=(const CTVHI01Attribute5 &v) __asm__("FUN_08474bb8");
    char m_0[76];
};

struct CTVHI01Attribute4 {
    CTVHI01Attribute4();
    CTVHI01Attribute4 &operator=(const CTVHI01Attribute4 &v) __asm__("FUN_084765ec");
    char m_0[28];
};

struct CTVHI01Attribute13 {
    CTVHI01Attribute13();
    CTVHI01Attribute13 &operator=(const CTVHI01Attribute13 &v) __asm__("FUN_0807d6b4");
    char m_0[24];
};

struct CTVHI01Attribute17 {
    CTVHI01Attribute17();
    CTVHI01Attribute17 &operator=(const CTVHI01Attribute17 &v) __asm__("FUN_084767d4");
    char m_0[48];
};

struct CTVHI01Attribute18 {
    CTVHI01Attribute18();
    CTVHI01Attribute18 &operator=(const CTVHI01Attribute18 &v) __asm__("FUN_08474cdc");
    char m_0[72];
};

struct CTVHI01Attribute19 {
    CTVHI01Attribute19();
    int m_0[3];
};

struct CTVHI01Attribute21 {
    CTVHI01Attribute21();
    int m_0;
    char m_4;
    char m_5;
};

struct CTVHI01Attribute22 {
    CTVHI01Attribute22();
    CTVHI01Attribute22 &operator=(const CTVHI01Attribute22 &v) __asm__("FUN_08474d1c");
    char m_0[16];
};

struct CTVHI01Attribute23 {
    CTVHI01Attribute23();
    CTVHI01Attribute23 &operator=(const CTVHI01Attribute23 &v) __asm__("FUN_08476968");
    char m_0[44];
};

struct CTVHI01Attribute11 {
    CTVHI01Attribute11();
    int m_0;
    int m_4;
};

class CSGTVHI01Payload {
public:
    CSGTVHI01Payload(const CSGTVHI01Payload &payload);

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
    CTVHI01Attribute11 m_attribute11;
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
    CTVHI01Attribute22 m_attribute22;
    CTVHI01Attribute23 m_attribute23;
    int m_response0;
};

CSGTVHI01Payload::CSGTVHI01Payload(const CSGTVHI01Payload &payload)
{
    m_attribute5 = payload.m_attribute5;
    m_attribute0 = payload.m_attribute0;
    m_attribute1 = payload.m_attribute1;
    m_attribute2 = payload.m_attribute2;
    m_attribute3 = payload.m_attribute3;
    m_attribute4 = payload.m_attribute4;
    m_attribute6 = payload.m_attribute6;
    m_attribute13 = payload.m_attribute13;
    m_attribute7 = payload.m_attribute7;
    m_attribute8 = payload.m_attribute8;
    m_attribute9 = payload.m_attribute9;
    m_attribute10 = payload.m_attribute10;
    m_attribute11 = payload.m_attribute11;
    m_attribute12 = payload.m_attribute12;
    m_attribute14 = payload.m_attribute14;
    m_attribute15 = payload.m_attribute15;
    m_attribute16 = payload.m_attribute16;
    m_attribute17 = payload.m_attribute17;
    m_attribute18 = payload.m_attribute18;
    m_attribute19 = payload.m_attribute19;
    m_attribute20 = payload.m_attribute20;
    m_attribute21 = payload.m_attribute21;
    m_attribute22 = payload.m_attribute22;
    m_attribute23 = payload.m_attribute23;
    m_response0 = payload.m_response0;
}
