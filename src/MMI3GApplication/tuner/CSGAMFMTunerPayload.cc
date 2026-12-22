/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20CAMFMTunerAttribute0C1Ev=0x08445f14 _ZN20CAMFMTunerAttribute3C1Ev=0x08446330 _ZN21CAMFMTunerAttribute19C1Ev=0x08446828 _ZN20CAMFMTunerAttribute8C1Ev=0x08446000 _ZN21CAMFMTunerAttribute10C1Ev=0x08445d98 _ZN21CAMFMTunerAttribute13C1Ev=0x08f6cbb0 _ZN21CAMFMTunerAttribute15C1Ev=0x08f6ca14 _ZN21CAMFMTunerAttribute11C1Ev=0x08f6ca2c _ZN19CSGAMFMTunerPayloadC1ERKS_=0x08448410 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "CHBString.h"

struct CAMFMTunerAttribute0 {
    CAMFMTunerAttribute0();
    CAMFMTunerAttribute0 &operator=(const CAMFMTunerAttribute0 &v) __asm__("FUN_08445f48");
    char m_0[52];
};

struct CAMFMTunerAttribute3 {
    CAMFMTunerAttribute3();
    CAMFMTunerAttribute3 &operator=(const CAMFMTunerAttribute3 &v) __asm__("FUN_08446a04");
    char m_0[60];
};

struct CAMFMTunerAttribute19 {
    CAMFMTunerAttribute19();
    CAMFMTunerAttribute19 &operator=(const CAMFMTunerAttribute19 &v) __asm__("FUN_08446a44");
    char m_0[64];
};

struct CAMFMTunerAttribute8 {
    CAMFMTunerAttribute8();
    CAMFMTunerAttribute8 &operator=(const CAMFMTunerAttribute8 &v) __asm__("FUN_08446024");
    char m_0[20];
};

struct CAMFMTunerAttribute10 {
    CAMFMTunerAttribute10();
    CAMFMTunerAttribute10 &operator=(const CAMFMTunerAttribute10 &v) __asm__("FUN_08445dd0");
    char m_0[80];
};

struct CAMFMTunerAttribute13 {
    CAMFMTunerAttribute13();
    CAMFMTunerAttribute13 &operator=(const CAMFMTunerAttribute13 &v) __asm__("FUN_08f6cbc8");
    char m_0[8];
};

struct CAMFMTunerAttribute15 {
    CAMFMTunerAttribute15();
    char m_0[5];
};

struct CAMFMTunerAttribute11 {
    CAMFMTunerAttribute11();
    CAMFMTunerAttribute11 &operator=(const CAMFMTunerAttribute11 &v) __asm__("FUN_08f6cf30");
    char m_0[48];
};

class CSGAMFMTunerPayload {
public:
    CSGAMFMTunerPayload(const CSGAMFMTunerPayload &payload);

private:
    CAMFMTunerAttribute0 m_attribute0;
    int m_attribute1;
    int m_attribute2;
    CAMFMTunerAttribute3 m_attribute3;
    int m_attribute4;
    unsigned char m_attribute14;
    unsigned char m_attribute5;
    char m_pad126[2];
    CHBString m_attribute6;
    CAMFMTunerAttribute3 m_attribute7;
    CAMFMTunerAttribute19 m_attribute19;
    CAMFMTunerAttribute8 m_attribute8;
    int m_attribute9;
    unsigned short m_attribute20;
    char m_pad282[2];
    CAMFMTunerAttribute10 m_attribute10;
    int m_attribute12;
    CAMFMTunerAttribute13 m_attribute13;
    CAMFMTunerAttribute15 m_attribute15;
    char m_pad381[3];
    unsigned short m_attribute16;
    char m_pad386[2];
    int m_attribute17;
    CAMFMTunerAttribute11 m_attribute11;
    int m_attribute18;
};

CSGAMFMTunerPayload::CSGAMFMTunerPayload(const CSGAMFMTunerPayload &payload)
{
    m_attribute0 = payload.m_attribute0;
    m_attribute1 = payload.m_attribute1;
    m_attribute2 = payload.m_attribute2;
    m_attribute3 = payload.m_attribute3;
    m_attribute4 = payload.m_attribute4;
    m_attribute14 = payload.m_attribute14;
    m_attribute5 = payload.m_attribute5;
    m_attribute6 = payload.m_attribute6;
    m_attribute7 = payload.m_attribute7;
    m_attribute19 = payload.m_attribute19;
    m_attribute8 = payload.m_attribute8;
    m_attribute9 = payload.m_attribute9;
    m_attribute20 = payload.m_attribute20;
    m_attribute10 = payload.m_attribute10;
    m_attribute12 = payload.m_attribute12;
    m_attribute13 = payload.m_attribute13;
    m_attribute15 = payload.m_attribute15;
    m_attribute16 = payload.m_attribute16;
    m_attribute17 = payload.m_attribute17;
    m_attribute11 = payload.m_attribute11;
    m_attribute18 = payload.m_attribute18;
}
