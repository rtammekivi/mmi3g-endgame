/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN24CSPHCarClimateAttributesC1ERKS_=0x09149d34 _ZN10Attribute0C1Ev=0x091443b8 _ZN11Attribute12C1Ev=0x0914421c _ZN12Attribute132C1Ev=0x0914442c _ZN12Attribute164C1Ev=0x091444fc _ZN12Attribute236C1Ev=0x0914477c _ZN12Attribute252C1Ev=0x09144570 _ZN12Attribute308C1Ev=0x091446e2 _ZN12Attribute356C1Ev=0x0914463a _ZN12Attribute416C1Ev=0x09144802 */

struct Attribute0 {
    Attribute0();
    Attribute0 &operator=(const Attribute0 &other) __asm__("FUN_091443ce");

    int m_0[3];
};

struct Attribute12 {
    Attribute12();
    Attribute12 &operator=(const Attribute12 &other) __asm__("FUN_09144260");

    int m_0[26];
};

struct Attribute132 {
    Attribute132();
    Attribute132 &operator=(const Attribute132 &other) __asm__("FUN_09144454");

    int m_0[4];
};

struct Attribute164 {
    Attribute164();
    Attribute164 &operator=(const Attribute164 &other) __asm__("FUN_09144512");

    int m_0[3];
};

struct Attribute236 {
    Attribute236();
    Attribute236 &operator=(const Attribute236 &other) __asm__("FUN_09144796");

    int m_0[4];
};

struct Attribute252 {
    Attribute252();
    Attribute252 &operator=(const Attribute252 &other) __asm__("FUN_0914458e");

    int m_0[7];
};

struct Attribute308 {
    Attribute308();
    Attribute308 &operator=(const Attribute308 &other) __asm__("FUN_091446fa");

    int m_0[4];
};

struct Attribute356 {
    Attribute356();
    Attribute356 &operator=(const Attribute356 &other) __asm__("FUN_09144654");

    int m_0[5];
};

struct Attribute416 {
    Attribute416();
    Attribute416 &operator=(const Attribute416 &other) __asm__("FUN_0914481a");

    int m_0[4];
};

struct CSPHCarClimateAttributes {
    CSPHCarClimateAttributes(const CSPHCarClimateAttributes &other);

    Attribute0 m_0;
    Attribute12 m_12;
    int m_116;
    int m_120;
    int m_124;
    int m_128;
    Attribute132 m_132;
    int m_148;
    int m_152;
    int m_156;
    int m_160;
    Attribute164 m_164;
    Attribute164 m_176;
    Attribute164 m_188;
    Attribute164 m_200;
    int m_212;
    int m_216;
    int m_220;
    int m_224;
    int m_228;
    int m_232;
    Attribute236 m_236;
    Attribute252 m_252;
    int m_280;
    int m_284;
    int m_288;
    int m_292;
    int m_296;
    int m_300;
    int m_304;
    Attribute308 m_308;
    int m_324;
    int m_328;
    int m_332;
    int m_336;
    int m_340;
    int m_344;
    int m_348;
    int m_352;
    Attribute356 m_356;
    Attribute356 m_376;
    Attribute356 m_396;
    Attribute416 m_416;
    int m_432;
    Attribute132 m_436;
    int m_452;
    Attribute356 m_456;
    int m_476;
    int m_480;
    int m_484;
    int m_488;
};

CSPHCarClimateAttributes::CSPHCarClimateAttributes(const CSPHCarClimateAttributes &other)
{
    *this = other;
}
