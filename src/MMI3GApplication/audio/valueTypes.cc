/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9S09074078C1Ev=0x09074078 _ZN9S09074184C1Ev=0x09074184 _ZN9S09074384C1Ev=0x09074384 _ZN9S09074caeC1Ev=0x09074cae _ZN9S09074d8cC1Ev=0x09074d8c _ZN9S09074ed8C1Ev=0x09074ed8 _ZN9S090744b4C1Ev=0x090744b4 _ZN9S090748a4C1Ev=0x090748a4 _ZTV9S090748a4=0x09a31388 _ZN9S09076f18C1Ev=0x09076f18 _ZN9C080787e0C1Ei=0x080787e0 */

struct S09074078 {
    S09074078();
    int m_0;
    int m_4;
    unsigned char m_8;
    unsigned char m_9;
    unsigned char m_10;
    unsigned char m_11;
};

S09074078::S09074078() : m_0(0), m_4(0), m_8(0), m_9(0), m_10(0), m_11(0)
{
}

struct S09074184 {
    S09074184();
    int m_0;
    unsigned short m_4;
    unsigned char m_6;
    unsigned char m_7;
    unsigned char m_8;
    unsigned char m_9;
    unsigned char m_10;
    unsigned char m_11;
    unsigned char m_12;
    char m_pad13[3];
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
};

S09074184::S09074184() : m_0(0), m_4(0), m_6(0), m_7(0), m_8(0), m_9(0), m_10(0), m_11(0), m_12(0), m_16(0), m_20(0), m_24(0), m_28(0), m_32(0), m_36(0), m_40(0)
{
}

struct S09074384 {
    S09074384();
    int m_0;
    unsigned char m_4;
    unsigned char m_5;
    unsigned char m_6;
    unsigned char m_7;
    unsigned char m_8;
    unsigned char m_9;
    unsigned char m_10;
};

S09074384::S09074384() : m_0(0), m_4(0), m_5(0), m_6(0), m_7(0), m_8(0), m_9(0), m_10(0)
{
}

struct S09074cae {
    S09074cae();
    unsigned char m_0;
    char m_pad1[3];
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    unsigned char m_20;
    unsigned char m_21;
    unsigned char m_22;
    char m_pad23[1];
    unsigned short m_24;
};

S09074cae::S09074cae() : m_0(0), m_4(0), m_8(0), m_12(0), m_16(0), m_20(0), m_21(0), m_22(0), m_24(0)
{
}

struct S09074d8c {
    S09074d8c();
    unsigned short m_0;
    unsigned short m_2;
    unsigned char m_4;
    char m_pad5[1];
    unsigned short m_6;
    unsigned char m_8;
};

S09074d8c::S09074d8c() : m_0(0), m_2(0), m_4(0), m_6(0), m_8(0)
{
}

struct S09074ed8 {
    S09074ed8();
    unsigned char m_0;
    unsigned char m_1;
    char m_pad2[2];
    int m_4;
    unsigned char m_8;
    unsigned char m_9;
    char m_pad10[2];
    int m_12;
    unsigned char m_16;
    unsigned char m_17;
    char m_pad18[2];
    int m_20;
    unsigned char m_24;
    unsigned char m_25;
    char m_pad26[2];
    int m_28;
    unsigned char m_32;
    unsigned char m_33;
    char m_pad34[2];
    int m_36;
};

S09074ed8::S09074ed8() : m_0(0), m_1(0), m_4(0), m_8(0), m_9(0), m_12(0), m_16(0), m_17(0), m_20(0), m_24(0), m_25(0), m_28(0), m_32(0), m_33(0), m_36(0)
{
}

struct S090744b4 {
    S090744b4();
    unsigned short m_0;
    unsigned short m_2;
    int m_4;
    unsigned short m_8;
    unsigned short m_10;
    int m_12;
    unsigned short m_16;
    unsigned short m_18;
    unsigned short m_20;
    unsigned short m_22;
    int m_24;
};

S090744b4::S090744b4() : m_0(0), m_2(0), m_4(0), m_8(0), m_10(0), m_12(0), m_16(0), m_18(0), m_20(0), m_22(0), m_24(0)
{
}

struct S090748a4 {
    S090748a4();
    virtual ~S090748a4();
    unsigned short m_4;
    unsigned short m_6;
    unsigned short m_8;
    unsigned short m_10;
    unsigned char m_12;
};

S090748a4::S090748a4() : m_4(0), m_6(0), m_8(0), m_10(0), m_12(0)
{
}

struct S0907bc44 {
    unsigned char m_0;
    int m_4;
    bool operator==(const S0907bc44 &o) const __asm__("FUN_0907bc44");
};

bool S0907bc44::operator==(const S0907bc44 &o) const
{
    bool result = false;
    if (this == &o)
        result = true;
    else if (m_0 == o.m_0 && m_4 == o.m_4)
        result = true;
    return result;
}

struct S0907c398 {
    int m_0;
    unsigned char m_4;
    int compare(const S0907c398 &o) const __asm__("FUN_0907c398");
};

int S0907c398::compare(const S0907c398 &o) const
{
    if (m_4 > o.m_4)
        return 1;
    if (m_4 < o.m_4)
        return -1;
    return 0;
}

struct C080787e0 {
    C080787e0(int value);
    int m_0;
};

struct S09076f18 {
    S09076f18();
    int m_0;
    C080787e0 m_4;
    unsigned short m_8;
    unsigned char m_10;
};

S09076f18::S09076f18() : m_0(0), m_4(0), m_8(0), m_10(0)
{
}
