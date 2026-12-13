/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZTV10CValueBase=0x09a31388 _ZN9S090731b8C1Ev=0x090731b8 _ZN9S0907b086C1Ev=0x0907b086 _ZN9S09075d08C1Ev=0x09075d08 _ZN9S090770f4C1Ev=0x090770f4 _ZN9S090765d0C1Ev=0x090765d0 _ZN9S090771e4C1Ev=0x090771e4 _ZN9S09077a40C1Ev=0x09077a40 _ZN9S09072fbcC1Ev=0x09072fbc _ZN9S09074078C1Ev=0x09074078 _ZN9S0907bd8cC1Ev=0x0907bd8c _ZN9S0907bef4C1Ev=0x0907bef4 _ZN9S0907344cC1Ev=0x0907344c _ZN9S0907b8c4C1Ev=0x0907b8c4 _ZN9S09073ab0C1Ev=0x09073ab0 _ZN9S09076d2cC1Ev=0x09076d2c _ZN9S09076e58C1Ev=0x09076e58 _ZN9S0907b00cC1Ev=0x0907b00c _ZN9S09076e10C1Ev=0x09076e10 _ZN9S090758f8C1Ev=0x090758f8 _ZN9S090744b4C1Ev=0x090744b4 _ZN9S0907c250C1Ev=0x0907c250 */

struct CValueBase {
    CValueBase() {}
    virtual ~CValueBase();
};

struct S090731b8 {
    S090731b8();
    long long m_0;
    char m_8[8];
    CValueBase m_16;
};

S090731b8::S090731b8() : m_0(0)
{
}

struct S0907b086 {
    S0907b086();
    int m_0;
    short m_4;
    short m_6;
};

S0907b086::S0907b086() : m_0(4), m_4(0), m_6(500)
{
}

struct S09075d08 {
    S09075d08();
    short m_0;
    char m_2;
    short m_4;
    CValueBase m_8;
    CValueBase m_12;
};

S09075d08::S09075d08() : m_0(0), m_2(0), m_4(0)
{
}

struct S090770f4 {
    S090770f4();
    short m_0;
    char m_2;
    char m_3;
    int m_4;
    int m_8;
};

S090770f4::S090770f4() : m_0(0), m_2(0), m_3(0), m_4(0), m_8(0)
{
}

struct S090765d0 {
    S090765d0();
    short m_0;
    char m_2;
    int m_4;
    short m_8;
    CValueBase m_12;
};

S090765d0::S090765d0() : m_0(0), m_2(0), m_4(0), m_8(0)
{
}

struct S090771e4 {
    S090771e4();
    int m_0;
    char m_4;
    char m_5;
    char m_6;
    char m_7;
};

S090771e4::S090771e4() : m_0(0), m_4(0), m_5(0), m_6(0), m_7(0)
{
}

struct S09077a40 {
    S09077a40();
    long long m_0;
    CValueBase m_8;
    CValueBase m_12;
    int m_16;
    int m_20;
    int m_24;
};

S09077a40::S09077a40() : m_0(0), m_16(0), m_20(0), m_24(0)
{
}

struct S09072fbc {
    S09072fbc();
    long long m_0;
    int m_8;
    CValueBase m_12;
    int m_16;
    CValueBase m_20;
    int m_24;
};

S09072fbc::S09072fbc() : m_0(0), m_8(0), m_16(-1), m_24(0)
{
}

struct S09074078 {
    S09074078();
    int m_0;
    int m_4;
    char m_8;
    char m_9;
    char m_10;
    char m_11;
};

S09074078::S09074078() : m_0(0), m_4(0), m_8(0), m_9(0), m_10(0), m_11(0)
{
}

struct S0907bd8c {
    S0907bd8c();
    int m_0;
    int m_4;
    CValueBase m_8;
    char m_12;
    char m_13;
    char m_14;
};

S0907bd8c::S0907bd8c() : m_0(0), m_4(0), m_12(0), m_13(0), m_14(0)
{
}

struct S0907bef4 {
    S0907bef4();
    int m_0;
    int m_4;
    CValueBase m_8;
    char m_12;
    char m_13;
    char m_14;
};

S0907bef4::S0907bef4() : m_0(0), m_4(0), m_12(0), m_13(0), m_14(0)
{
}

struct S0907344c {
    S0907344c();
    CValueBase m_0;
    int m_4;
    short m_8;
    char m_10;
    char m_11;
    int m_12;
};

S0907344c::S0907344c() : m_4(0), m_8(0), m_10(0), m_11(0), m_12(0)
{
}

struct S0907b8c4 {
    S0907b8c4();
    char m_0;
    int m_4;
    int m_8;
    CValueBase m_12;
    CValueBase m_16;
    char m_20;
    int m_24;
    int m_28;
};

S0907b8c4::S0907b8c4() : m_0(0), m_4(0), m_8(0), m_20(0), m_24(0), m_28(1)
{
}

struct S09073ab0 {
    S09073ab0();
    int m_0;
    int m_4;
    char m_8;
    char m_9;
    char m_10;
    CValueBase m_12;
    CValueBase m_16;
    CValueBase m_20;
    CValueBase m_24;
};

S09073ab0::S09073ab0() : m_0(0), m_4(0), m_8(0), m_9(0), m_10(0)
{
}

struct S09076d2c {
    S09076d2c();
    int m_0;
    char m_4;
    char m_5;
    char m_6;
    char m_7;
    char m_8;
    char m_9;
};

S09076d2c::S09076d2c() : m_0(0), m_4(0), m_5(0), m_6(0), m_7(0), m_8(0), m_9(0)
{
}

struct S09076e58 {
    S09076e58();
    char m_0;
    char m_1;
    char m_2;
    char m_3;
    char m_4;
    char m_5;
    char m_6;
};

S09076e58::S09076e58() : m_0(0), m_1(0), m_2(0), m_3(0), m_4(0), m_5(0), m_6(0)
{
}

struct S0907b00c {
    S0907b00c();
    short m_0;
    char m_2;
    char m_3;
    char m_4;
    char m_5;
    char m_6;
};

S0907b00c::S0907b00c() : m_0(2000), m_2(1), m_3(1), m_4(0), m_5(0), m_6(0)
{
}

struct S09076e10 {
    S09076e10();
    char m_0;
    char m_1;
    char m_2;
    char m_3;
    char m_4;
    short m_6;
    short m_8;
    short m_10;
};

S09076e10::S09076e10() : m_0(0), m_1(0), m_2(0), m_3(0), m_4(0), m_6(0), m_8(0), m_10(0)
{
}

struct S090758f8 {
    S090758f8();
    int m_0;
    CValueBase m_4;
    CValueBase m_8;
    int m_12;
    short m_16;
    char m_18;
    char m_19;
    char m_20;
    char m_21;
    char m_22;
};

S090758f8::S090758f8() : m_0(0), m_12(0), m_16(0), m_18(0), m_19(0), m_20(0), m_21(0), m_22(0)
{
}

struct S090744b4 {
    S090744b4();
    short m_0;
    short m_2;
    int m_4;
    short m_8;
    short m_10;
    int m_12;
    short m_16;
    short m_18;
    short m_20;
    short m_22;
    int m_24;
};

S090744b4::S090744b4() : m_0(0), m_2(0), m_4(0), m_8(0), m_10(0), m_12(0), m_16(0), m_18(0), m_20(0), m_22(0), m_24(0)
{
}

struct S0907c250 {
    S0907c250();
    CValueBase m_0;
    char m_4;
    char m_5;
    char m_6;
    char m_7;
    char m_8;
    char m_9;
    char m_10;
    char m_11;
    short m_12;
};

S0907c250::S0907c250() : m_4(-1), m_5(0), m_6(0), m_7(0), m_8(0), m_9(0), m_10(0), m_11(0), m_12(0)
{
}
