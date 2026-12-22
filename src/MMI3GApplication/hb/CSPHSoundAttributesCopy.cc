/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CSPHSoundAttributesC1ERKS_=0x091ae958 _ZN10Attribute0C1Ev=0x091a9f28 _ZN11Attribute12C1Ev=0x091a9f76 _ZN11Attribute20C1Ev=0x091a9fce _ZN11Attribute28C1Ev=0x091aa012 _ZN11Attribute36C1Ev=0x091aa056 _ZN11Attribute44C1Ev=0x091aa09a _ZN11Attribute52C1Ev=0x091aa0de _ZN11Attribute60C1Ev=0x091aa122 _ZN11Attribute68C1Ev=0x091aa166 _ZN11Attribute76C1Ev=0x091aa1aa _ZN11Attribute84C1Ev=0x091aa1ee _ZN11Attribute92C1Ev=0x091aa22c _ZN12Attribute100C1Ev=0x091aa270 _ZN12Attribute136C1Ev=0x091aa2ca _ZN12Attribute184C1Ev=0x091aa344 */

struct Attribute0 {
    Attribute0();
    Attribute0 &operator=(const Attribute0 &other) __asm__("FUN_091a9f40");

    int m_0[3];
};

struct Attribute12 {
    Attribute12();
    Attribute12 &operator=(const Attribute12 &other) __asm__("FUN_091a9f8c");

    int m_0[2];
};

struct Attribute20 {
    Attribute20();
    Attribute20 &operator=(const Attribute20 &other) __asm__("FUN_091a9fe4");

    int m_0[2];
};

struct Attribute28 {
    Attribute28();
    Attribute28 &operator=(const Attribute28 &other) __asm__("FUN_091aa028");

    int m_0[2];
};

struct Attribute36 {
    Attribute36();
    Attribute36 &operator=(const Attribute36 &other) __asm__("FUN_091aa06c");

    int m_0[2];
};

struct Attribute44 {
    Attribute44();
    Attribute44 &operator=(const Attribute44 &other) __asm__("FUN_091aa0b0");

    int m_0[2];
};

struct Attribute52 {
    Attribute52();
    Attribute52 &operator=(const Attribute52 &other) __asm__("FUN_091aa0f4");

    int m_0[2];
};

struct Attribute60 {
    Attribute60();
    Attribute60 &operator=(const Attribute60 &other) __asm__("FUN_091aa138");

    int m_0[2];
};

struct Attribute68 {
    Attribute68();
    Attribute68 &operator=(const Attribute68 &other) __asm__("FUN_091aa17c");

    int m_0[2];
};

struct Attribute76 {
    Attribute76();
    Attribute76 &operator=(const Attribute76 &other) __asm__("FUN_091aa1c0");

    int m_0[2];
};

struct Attribute84 {
    Attribute84();
    Attribute84 &operator=(const Attribute84 &other) __asm__("FUN_091aa202");

    int m_0[2];
};

struct Attribute92 {
    Attribute92();
    Attribute92 &operator=(const Attribute92 &other) __asm__("FUN_091aa242");

    int m_0[2];
};

struct Attribute100 {
    Attribute100();
    Attribute100 &operator=(const Attribute100 &other) __asm__("FUN_091aa286");

    int m_0[1];
};

struct Attribute136 {
    Attribute136();
    Attribute136 &operator=(const Attribute136 &other) __asm__("FUN_091aa2f2");

    int m_0[12];
};

struct Attribute184 {
    Attribute184();
    Attribute184 &operator=(const Attribute184 &other) __asm__("FUN_091aa362");

    int m_0[7];
};

struct CSPHSoundAttributes {
    CSPHSoundAttributes(const CSPHSoundAttributes &other);

    Attribute0 m_0;
    Attribute12 m_12;
    Attribute20 m_20;
    Attribute28 m_28;
    Attribute36 m_36;
    Attribute44 m_44;
    Attribute52 m_52;
    Attribute60 m_60;
    Attribute68 m_68;
    Attribute76 m_76;
    Attribute84 m_84;
    Attribute92 m_92;
    Attribute100 m_100;
    Attribute100 m_104;
    Attribute100 m_108;
    Attribute100 m_112;
    Attribute100 m_116;
    Attribute100 m_120;
    Attribute100 m_124;
    Attribute100 m_128;
    int m_132;
    Attribute136 m_136;
    Attribute184 m_184;
    int m_212;
    int m_216;
    Attribute100 m_220;
    int m_224;
    int m_228;
    short m_232;
    int m_236;
};

CSPHSoundAttributes::CSPHSoundAttributes(const CSPHSoundAttributes &other)
{
    *this = other;
}
