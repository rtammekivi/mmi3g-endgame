/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN21CSPHTVTunerAttributesC1ERKS_=0x091c2e34 _ZN10Attribute4C1Ev=0x089af1fc _ZN11Attribute32C1Ev=0x0907caf0 _ZN12Attribute148C1Ev=0x08099b5c _ZN12Attribute192C1Ev=0x089b3e0c _ZN12Attribute232C1Ev=0x0907d398 _ZN12Attribute328C1Ev=0x089b42f0 */
#include "CHBString.h"

struct Attribute4 {
    Attribute4();
    Attribute4 &operator=(const Attribute4 &other) __asm__("FUN_089b4644");

    int m_0[7];
};

struct Attribute32 {
    Attribute32();
    Attribute32 &operator=(const Attribute32 &other) __asm__("FUN_0907cba8");

    int m_0[20];
};

struct Attribute148 {
    Attribute148();
    Attribute148 &operator=(const Attribute148 &other) __asm__("FUN_0832d5f8");

    int m_0[4];
};

struct Attribute192 {
    Attribute192();
    Attribute192 &operator=(const Attribute192 &other) __asm__("FUN_091bf6c0");

    int m_0[10];
};

struct Attribute232 {
    Attribute232();
    Attribute232 &operator=(const Attribute232 &other) __asm__("FUN_0907d3f4");

    int m_0[20];
};

struct Attribute328 {
    Attribute328();
    Attribute328 &operator=(const Attribute328 &other) __asm__("FUN_091bf794");

    int m_0[11];
};

struct CSPHTVTunerAttributes {
    CSPHTVTunerAttributes(const CSPHTVTunerAttributes &other);

    int m_0;
    Attribute4 m_4;
    Attribute32 m_32;
    int m_112;
    int m_116;
    int m_120;
    int m_124;
    int m_128;
    int m_132;
    int m_136;
    int m_140;
    int m_144;
    Attribute148 m_148;
    Attribute148 m_164;
    int m_180;
    int m_184;
    int m_188;
    Attribute192 m_192;
    Attribute232 m_232;
    char m_312;
    int m_316;
    CHBString m_320;
    short m_324;
    Attribute328 m_328;
    int m_372;
    char m_376;
    int m_380;
};

CSPHTVTunerAttributes::CSPHTVTunerAttributes(const CSPHTVTunerAttributes &other)
{
    *this = other;
}
