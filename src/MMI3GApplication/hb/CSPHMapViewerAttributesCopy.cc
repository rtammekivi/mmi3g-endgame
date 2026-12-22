/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN23CSPHMapViewerAttributesC1ERKS_=0x09067c20 _ZN11Attribute16C1Ev=0x08085636 _ZN11Attribute32C1Ev=0x0855e094 _ZN11Attribute60C1Ev=0x0810f770 _ZN11Attribute96C1Ev=0x081231d0 _ZN12Attribute120C1Ev=0x08560280 _ZN12Attribute132C1Ev=0x0856025c _ZN12Attribute144C1Ev=0x08560c58 _ZN12Attribute204C1Ev=0x09061b78 _ZN12Attribute216C1Ev=0x0855e2a0 _ZN12Attribute356C1Ev=0x0855e124 _ZN12Attribute392C1Ev=0x09061bd4 _ZN12Attribute416C1Ev=0x08073e7c _ZN12Attribute436C1Ev=0x08562b14 */

struct Attribute16 {
    Attribute16();
    Attribute16 &operator=(const Attribute16 &other) __asm__("FUN_08086194");

    int m_0[4];
};

struct Attribute32 {
    Attribute32();
    Attribute32 &operator=(const Attribute32 &other) __asm__("FUN_09062fd8");

    int m_0[7];
};

struct Attribute60 {
    Attribute60();
    Attribute60 &operator=(const Attribute60 &other) __asm__("FUN_081153c4");

    int m_0[4];
};

struct Attribute96 {
    Attribute96();
    Attribute96 &operator=(const Attribute96 &other) __asm__("FUN_081152c8");

    int m_0[4];
};

struct Attribute120 {
    Attribute120();
    Attribute120 &operator=(const Attribute120 &other) __asm__("FUN_09061834");

    int m_0[2];
};

struct Attribute132 {
    Attribute132();
    Attribute132 &operator=(const Attribute132 &other) __asm__("FUN_090617c8");

    int m_0[2];
};

struct Attribute144 {
    Attribute144();
    Attribute144 &operator=(const Attribute144 &other) __asm__("FUN_090583bc");

    int m_0[5];
};

struct Attribute204 {
    Attribute204();
    Attribute204 &operator=(const Attribute204 &other) __asm__("FUN_09061b94");

    int m_0[2];
};

struct Attribute216 {
    Attribute216();
    Attribute216 &operator=(const Attribute216 &other) __asm__("FUN_09061ae4");

    int m_0[34];
};

struct Attribute356 {
    Attribute356();
    Attribute356 &operator=(const Attribute356 &other) __asm__("FUN_09063490");

    int m_0[9];
};

struct Attribute392 {
    Attribute392();
    Attribute392 &operator=(const Attribute392 &other) __asm__("FUN_09061c0c");

    int m_0[4];
};

struct Attribute416 {
    Attribute416();
    Attribute416 &operator=(const Attribute416 &other) __asm__("FUN_080d6bd4");

    int m_0[4];
};

struct Attribute436 {
    Attribute436();
    Attribute436 &operator=(const Attribute436 &other) __asm__("FUN_09063320");

    int m_0[3];
};

struct CSPHMapViewerAttributes {
    CSPHMapViewerAttributes(const CSPHMapViewerAttributes &other);

    int m_0;
    char m_4;
    int m_8;
    int m_12;
    Attribute16 m_16;
    Attribute32 m_32;
    Attribute60 m_60;
    Attribute60 m_76;
    float m_92;
    Attribute96 m_96;
    int m_112;
    short m_116;
    Attribute120 m_120;
    int m_128;
    Attribute132 m_132;
    int m_140;
    Attribute144 m_144;
    int m_164;
    int m_168;
    int m_172;
    float m_176;
    Attribute16 m_180;
    int m_196;
    int m_200;
    Attribute204 m_204;
    int m_212;
    Attribute216 m_216;
    int m_352;
    Attribute356 m_356;
    Attribute392 m_392;
    int m_408;
    int m_412;
    Attribute416 m_416;
    float m_432;
    Attribute436 m_436;
};

CSPHMapViewerAttributes::CSPHMapViewerAttributes(const CSPHMapViewerAttributes &other)
{
    *this = other;
}
