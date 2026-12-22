/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN33CSPHDABTunerEngineeringAttributesC1ERKS_=0x0917069c _ZN10Attribute4C1Ev=0x09076d58 _ZN11Attribute36C1Ev=0x09076e44 _ZN11Attribute48C1Ev=0x09076e84 _ZN11Attribute56C1Ev=0x0916cdb4 _ZN12Attribute100C1Ev=0x09077208 _ZN12Attribute112C1Ev=0x0916d024 _ZN12Attribute132C1Ev=0x0916d044 _ZN12Attribute156C1Ev=0x0916d064 _ZN12Attribute236C1Ev=0x0806244c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */

struct Attribute4 {
    Attribute4();

    int m_0[2];
    short m_8;
};

struct Attribute36 {
    Attribute36();

    short m_0[6];
};

struct Attribute48 {
    Attribute48();

    int m_0[1];
    short m_4;
    char m_6;
};

struct Attribute56 {
    Attribute56();
    Attribute56 &operator=(const Attribute56 &other) __asm__("FUN_0916d548");

    int m_0[6];
};

struct Attribute100 {
    Attribute100();

    int m_0[2];
};

struct Attribute112 {
    Attribute112();
    Attribute112 &operator=(const Attribute112 &other) __asm__("FUN_0916d2d8");

    int m_0[5];
};

struct Attribute132 {
    Attribute132();
    Attribute132 &operator=(const Attribute132 &other) __asm__("FUN_0916d3a4");

    int m_0[6];
};

struct Attribute156 {
    Attribute156();
    Attribute156 &operator=(const Attribute156 &other) __asm__("FUN_0916d474");

    int m_0[15];
};

struct Attribute236 {
    Attribute236();
    Attribute236 &operator=(const Attribute236 &other) __asm__("FUN_0808ab5c");

    int m_0[2440];
    short m_9760;
    char m_9762;
};

struct CSPHDABTunerEngineeringAttributes {
    CSPHDABTunerEngineeringAttributes(const CSPHDABTunerEngineeringAttributes &other);

    int m_0;
    Attribute4 m_4;
    Attribute4 m_16;
    char m_28;
    char m_29;
    int m_32;
    Attribute36 m_36;
    Attribute48 m_48;
    Attribute56 m_56;
    int m_80;
    int m_84;
    int m_88;
    int m_92;
    int m_96;
    Attribute100 m_100;
    int m_108;
    Attribute112 m_112;
    Attribute132 m_132;
    Attribute156 m_156;
    char m_216;
    short m_218;
    int m_220;
    short m_224;
    int m_228;
    short m_232;
    Attribute236 m_236;
};

CSPHDABTunerEngineeringAttributes::CSPHDABTunerEngineeringAttributes(const CSPHDABTunerEngineeringAttributes &other)
{
    *this = other;
}
