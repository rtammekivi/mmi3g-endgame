/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN22CSPHDABTunerAttributesC1ERKS_=0x0916c2c8 _ZN10Attribute0C1Ev=0x0907605c _ZN11Attribute16C1Ev=0x09076a28 _ZN11Attribute52C1Ev=0x09076118 _ZN11Attribute80C1Ev=0x090766f4 _ZN11Attribute88C1Ev=0x09168164 _ZN12Attribute116C1Ev=0x091683e8 _ZN12Attribute164C1Ev=0x09168184 _ZN12Attribute204C1Ev=0x09168770 _ZN12Attribute264C1Ev=0x091681a4 _ZN12Attribute284C1Ev=0x090765d0 _ZN12Attribute336C1Ev=0x090767d8 */
#include "CHBString.h"

struct Attribute0 {
    Attribute0();
    Attribute0 &operator=(const Attribute0 &other) __asm__("FUN_09076084");

    int m_0[4];
};

struct Attribute16 {
    Attribute16();
    Attribute16 &operator=(const Attribute16 &other) __asm__("FUN_09076ca8");

    int m_0[9];
};

struct Attribute52 {
    Attribute52();
    Attribute52 &operator=(const Attribute52 &other) __asm__("FUN_09076178");

    int m_0[7];
};

struct Attribute80 {
    Attribute80();
    Attribute80 &operator=(const Attribute80 &other) __asm__("FUN_09076748");

    int m_0[2];
};

struct Attribute88 {
    Attribute88();
    Attribute88 &operator=(const Attribute88 &other) __asm__("FUN_09168a30");

    int m_0[7];
};

struct Attribute116 {
    Attribute116();
    Attribute116 &operator=(const Attribute116 &other) __asm__("FUN_09168b04");

    int m_0[12];
};

struct Attribute164 {
    Attribute164();
    Attribute164 &operator=(const Attribute164 &other) __asm__("FUN_09168bd8");

    int m_0[10];
};

struct Attribute204 {
    Attribute204();
    Attribute204 &operator=(const Attribute204 &other) __asm__("FUN_09168fe0");

    int m_0[15];
};

struct Attribute264 {
    Attribute264();
    Attribute264 &operator=(const Attribute264 &other) __asm__("FUN_09168cac");

    int m_0[5];
};

struct Attribute284 {
    Attribute284();
    Attribute284 &operator=(const Attribute284 &other) __asm__("FUN_090765f8");

    int m_0[4];
};

struct Attribute336 {
    Attribute336();
    Attribute336 &operator=(const Attribute336 &other) __asm__("FUN_09076800");

    int m_0[10];
};

struct CSPHDABTunerAttributes {
    CSPHDABTunerAttributes(const CSPHDABTunerAttributes &other);

    Attribute0 m_0;
    Attribute16 m_16;
    Attribute52 m_52;
    Attribute80 m_80;
    Attribute88 m_88;
    Attribute116 m_116;
    Attribute164 m_164;
    Attribute204 m_204;
    Attribute264 m_264;
    Attribute284 m_284;
    int m_300;
    char m_304;
    int m_308;
    int m_312;
    int m_316;
    short m_320;
    int m_324;
    int m_328;
    short m_332;
    Attribute336 m_336;
    int m_376;
    CHBString m_380;
    int m_384;
    int m_388;
    int m_392;
    int m_396;
};

CSPHDABTunerAttributes::CSPHDABTunerAttributes(const CSPHDABTunerAttributes &other)
{
    *this = other;
}
