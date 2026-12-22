/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN33CSPHTIMTunerEngineeringAttributesC1ERKS_=0x091b9e4c _ZN10Attribute0C1Ev=0x091b80e0 _ZN11Attribute28C1Ev=0x091b8248 _ZN11Attribute48C1Ev=0x0907c4da _ZN11Attribute56C1Ev=0x0907c4f2 _ZN11Attribute64C1Ev=0x0907c508 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */

struct Attribute0 {
    Attribute0();
    Attribute0 &operator=(const Attribute0 &other) __asm__("FUN_091b854c");

    int m_0[7];
};

struct Attribute28 {
    Attribute28();
    Attribute28 &operator=(const Attribute28 &other) __asm__("FUN_091b83e0");

    int m_0[5];
};

struct Attribute48 {
    Attribute48();

    int m_0[1];
    short m_4;
};

struct Attribute56 {
    Attribute56();

    char m_0[2];
};

struct Attribute64 {
    Attribute64();

    int m_0[2];
};

struct CSPHTIMTunerEngineeringAttributes {
    CSPHTIMTunerEngineeringAttributes(const CSPHTIMTunerEngineeringAttributes &other);

    Attribute0 m_0;
    Attribute28 m_28;
    Attribute48 m_48;
    Attribute56 m_56;
    int m_60;
    Attribute64 m_64;
    int m_72;
};

CSPHTIMTunerEngineeringAttributes::CSPHTIMTunerEngineeringAttributes(const CSPHTIMTunerEngineeringAttributes &other)
{
    *this = other;
}
