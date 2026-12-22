/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CSPHMediaAttributesC1ERKS_=0x09187b1c _ZN11Attribute16C1Ev=0x091825b2 _ZN11Attribute28C1Ev=0x08774414 _ZN12Attribute108C1Ev=0x0879d8ac _ZN12Attribute152C1Ev=0x0879d568 _ZN12Attribute260C1Ev=0x09182524 _ZN12Attribute272C1Ev=0x08774138 _ZN12Attribute316C1Ev=0x09182714 _ZN12Attribute352C1Ev=0x08073e7c _ZN12Attribute456C1Ev=0x09186e6c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "CHBString.h"

struct Attribute16 {
    Attribute16();
    Attribute16 &operator=(const Attribute16 &other) __asm__("FUN_091825cc");

    int m_0[3];
};

struct Attribute28 {
    Attribute28();
    Attribute28 &operator=(const Attribute28 &other) __asm__("FUN_08780c34");

    int m_0[10];
};

struct Attribute108 {
    Attribute108();
    Attribute108 &operator=(const Attribute108 &other) __asm__("FUN_08928458");

    int m_0[11];
};

struct Attribute152 {
    Attribute152();
    Attribute152 &operator=(const Attribute152 &other) __asm__("FUN_08928358");

    int m_0[9];
};

struct Attribute188 {

    int m_0[18];
};

struct Attribute260 {
    Attribute260();
    Attribute260 &operator=(const Attribute260 &other) __asm__("FUN_0918253e");

    int m_0[3];
};

struct Attribute272 {
    Attribute272();
    Attribute272 &operator=(const Attribute272 &other) __asm__("FUN_087acd44");

    int m_0[7];
};

struct Attribute316 {
    Attribute316();
    Attribute316 &operator=(const Attribute316 &other) __asm__("FUN_09182fd8");

    int m_0[8];
};

struct Attribute352 {
    Attribute352();
    Attribute352 &operator=(const Attribute352 &other) __asm__("FUN_080d6bd4");

    int m_0[4];
};

struct Attribute456 {
    Attribute456();
    Attribute456 &operator=(const Attribute456 &other) __asm__("FUN_09186db4");

    int m_0[23];
};

struct CSPHMediaAttributes {
    CSPHMediaAttributes(const CSPHMediaAttributes &other);

    int m_0;
    int m_4;
    int m_8;
    int m_12;
    Attribute16 m_16;
    Attribute28 m_28;
    Attribute28 m_68;
    Attribute108 m_108;
    Attribute152 m_152;
    Attribute188 m_188;
    Attribute260 m_260;
    Attribute272 m_272;
    int m_300;
    int m_304;
    int m_308;
    int m_312;
    Attribute316 m_316;
    int m_348;
    Attribute352 m_352;
    int m_368;
    CHBString m_372;
    int m_376;
    int m_380;
    int m_384;
    int m_388;
    int m_392;
    Attribute28 m_396;
    int m_436;
    int m_440;
    long long m_444;
    int m_452;
    Attribute456 m_456;
    CHBString m_548;
    int m_552;
    int m_556;
    int m_560;
    int m_564;
};

CSPHMediaAttributes::CSPHMediaAttributes(const CSPHMediaAttributes &other)
{
    *this = other;
}
