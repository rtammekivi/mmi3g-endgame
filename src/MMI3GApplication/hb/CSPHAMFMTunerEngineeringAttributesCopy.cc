/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN34CSPHAMFMTunerEngineeringAttributesC1ERKS_=0x09130640 _ZN10Attribute4C1Ev=0x09074078 _ZN11Attribute16C1Ev=0x09074184 _ZN11Attribute60C1Ev=0x09074384 _ZN11Attribute72C1Ev=0x090744b4 _ZN12Attribute100C1Ev=0x09074668 _ZN12Attribute140C1Ev=0x090748a4 _ZN12Attribute160C1Ev=0x09074b68 _ZN12Attribute200C1Ev=0x0907505e _ZN12Attribute220C1Ev=0x09074cae _ZN12Attribute252C1Ev=0x09074ed8 _ZN12Attribute292C1Ev=0x09074d8c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "CHBString.h"

struct Attribute4 {
    Attribute4();

    int m_0[3];
};

struct Attribute16 {
    Attribute16();

    int m_0[11];
};

struct Attribute60 {
    Attribute60();

    char m_0[11];
};

struct Attribute72 {
    Attribute72();

    int m_0[7];
};

struct Attribute100 {
    Attribute100();

    int m_0[10];
};

struct Attribute140 {
    Attribute140();
    Attribute140 &operator=(const Attribute140 &other) __asm__("FUN_09074994");

    int m_0[4];
};

struct Attribute160 {
    Attribute160();
    Attribute160 &operator=(const Attribute160 &other) __asm__("FUN_09074b7c");

    int m_0[4];
};

struct Attribute200 {
    Attribute200();
    Attribute200 &operator=(const Attribute200 &other) __asm__("FUN_09075076");

    int m_0[4];
};

struct Attribute220 {
    Attribute220();
    Attribute220 &operator=(const Attribute220 &other) __asm__("FUN_09074cdc");

    int m_0[7];
};

struct Attribute252 {
    Attribute252();
    Attribute252 &operator=(const Attribute252 &other) __asm__("FUN_09074f9e");

    int m_0[10];
};

struct Attribute292 {
    Attribute292();
    Attribute292 &operator=(const Attribute292 &other) __asm__("FUN_09074db0");

    int m_0[3];
};

struct CSPHAMFMTunerEngineeringAttributes {
    CSPHAMFMTunerEngineeringAttributes(const CSPHAMFMTunerEngineeringAttributes &other);

    int m_0;
    Attribute4 m_4;
    Attribute16 m_16;
    Attribute60 m_60;
    Attribute72 m_72;
    Attribute100 m_100;
    Attribute140 m_140;
    int m_156;
    Attribute160 m_160;
    int m_176;
    int m_180;
    CHBString m_184;
    char m_188;
    int m_192;
    int m_196;
    Attribute200 m_200;
    char m_216;
    Attribute220 m_220;
    CHBString m_248;
    Attribute252 m_252;
    Attribute292 m_292;
    int m_304;
    int m_308;
};

CSPHAMFMTunerEngineeringAttributes::CSPHAMFMTunerEngineeringAttributes(const CSPHAMFMTunerEngineeringAttributes &other)
{
    *this = other;
}
