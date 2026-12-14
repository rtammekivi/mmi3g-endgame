/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct S080edd58 {
    void set(char v) __asm__("FUN_080edd58");
    void notify(unsigned id) __asm__("FUN_080edacc");
    char m_0[152];
    char m_value;
    char m_153[31];
    int m_state;
};

void S080edd58::set(char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000007);
}

struct S080ede4c {
    void set(int v) __asm__("FUN_080ede4c");
    void notify(unsigned id) __asm__("FUN_080edacc");
    char m_0[120];
    int m_value;
    char m_124[44];
    int m_state;
};

void S080ede4c::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000003);
}

struct S080edee4 {
    void set(unsigned short v) __asm__("FUN_080edee4");
    void notify(unsigned id) __asm__("FUN_080edacc");
    char m_0[112];
    unsigned short m_value;
    char m_114[46];
    int m_state;
};

void S080edee4::set(unsigned short v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000001);
}

struct S080f2370 {
    void set(char v) __asm__("FUN_080f2370");
    void notify(unsigned id) __asm__("FUN_080f2070");
    char m_0[160];
    char m_value;
    char m_161[35];
    int m_state;
};

void S080f2370::set(char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000008);
}

struct S080f23ac {
    void set(int v) __asm__("FUN_080f23ac");
    void notify(unsigned id) __asm__("FUN_080f2070");
    char m_0[156];
    int m_value;
    char m_160[32];
    int m_state;
};

void S080f23ac::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000007);
}

struct S080f23e8 {
    void set(int v) __asm__("FUN_080f23e8");
    void notify(unsigned id) __asm__("FUN_080f2070");
    char m_0[152];
    int m_value;
    char m_156[32];
    int m_state;
};

void S080f23e8::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000006);
}

struct S080f24dc {
    void set(int v) __asm__("FUN_080f24dc");
    void notify(unsigned id) __asm__("FUN_080f2070");
    char m_0[120];
    int m_value;
    char m_124[48];
    int m_state;
};

void S080f24dc::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000002);
}

struct S080f2574 {
    void set(char v) __asm__("FUN_080f2574");
    void notify(unsigned id) __asm__("FUN_080f2070");
    char m_0[108];
    char m_value;
    char m_109[55];
    int m_state;
};

void S080f2574::set(char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S0810465c {
    void set(const int &v) __asm__("FUN_0810465c");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[4360];
    int m_value;
    char m_4364[712];
    int m_state;
};

void S0810465c::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000002f);
}

struct S08104c3c {
    void set(int v) __asm__("FUN_08104c3c");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[1200];
    int m_value;
    char m_1204[3808];
    int m_state;
};

void S08104c3c::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000001a);
}

struct S08104ca8 {
    void set(int v) __asm__("FUN_08104ca8");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[816];
    int m_value;
    char m_820[4184];
    int m_state;
};

void S08104ca8::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000019);
}

struct S08104ce4 {
    void set(int v) __asm__("FUN_08104ce4");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[812];
    int m_value;
    char m_816[4184];
    int m_state;
};

void S08104ce4::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000001c);
}

struct S08104d20 {
    void set(int v) __asm__("FUN_08104d20");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[808];
    int m_value;
    char m_812[4184];
    int m_state;
};

void S08104d20::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000001b);
}

struct S08104d5c {
    void set(int v) __asm__("FUN_08104d5c");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[804];
    int m_value;
    char m_808[4184];
    int m_state;
};

void S08104d5c::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000018);
}

struct S08104d98 {
    void set(int v) __asm__("FUN_08104d98");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[800];
    int m_value;
    char m_804[4184];
    int m_state;
};

void S08104d98::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000021);
}

struct S08104e34 {
    void set(int v) __asm__("FUN_08104e34");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[760];
    int m_value;
    char m_764[4216];
    int m_state;
};

void S08104e34::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000022);
}

struct S08104f00 {
    void set(int v) __asm__("FUN_08104f00");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[740];
    int m_value;
    char m_744[4224];
    int m_state;
};

void S08104f00::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000043);
}

struct S08104f3c {
    void set(int v) __asm__("FUN_08104f3c");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[736];
    int m_value;
    char m_740[4224];
    int m_state;
};

void S08104f3c::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000000c);
}

struct S08104fd8 {
    void set(int v) __asm__("FUN_08104fd8");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[708];
    int m_value;
    char m_712[4244];
    int m_state;
};

void S08104fd8::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000037);
}

struct S08105014 {
    void set(const int &v) __asm__("FUN_08105014");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[704];
    int m_value;
    char m_708[4244];
    int m_state;
};

void S08105014::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S08105054 {
    void set(const int &v) __asm__("FUN_08105054");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[700];
    int m_value;
    char m_704[4244];
    int m_state;
};

void S08105054::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000038);
}

struct S08105454 {
    void set(int v) __asm__("FUN_08105454");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[432];
    int m_value;
    char m_436[4468];
    int m_state;
};

void S08105454::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000005);
}

struct S08105490 {
    void set(unsigned char v) __asm__("FUN_08105490");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[428];
    unsigned char m_value;
    char m_429[4471];
    int m_state;
};

void S08105490::set(unsigned char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000000d);
}

struct S0810552c {
    void set(int v) __asm__("FUN_0810552c");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[420];
    int m_value;
    char m_424[4468];
    int m_state;
};

void S0810552c::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000000e);
}

struct S08105568 {
    void set(int v) __asm__("FUN_08105568");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[416];
    int m_value;
    char m_420[4468];
    int m_state;
};

void S08105568::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000020);
}

struct S08105624 {
    void set(int v) __asm__("FUN_08105624");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[376];
    int m_value;
    char m_380[4496];
    int m_state;
};

void S08105624::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000001e);
}

struct S08105660 {
    void set(const int &v) __asm__("FUN_08105660");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[372];
    int m_value;
    char m_376[4496];
    int m_state;
};

void S08105660::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000001f);
}

struct S081056a0 {
    void set(unsigned char v) __asm__("FUN_081056a0");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[368];
    unsigned char m_value;
    char m_369[4499];
    int m_state;
};

void S081056a0::set(unsigned char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000002a);
}

struct S081056dc {
    void set(const int &v) __asm__("FUN_081056dc");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[364];
    int m_value;
    char m_368[4496];
    int m_state;
};

void S081056dc::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000001d);
}

struct S08105800 {
    void set(const int &v) __asm__("FUN_08105800");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[144];
    int m_value;
    char m_148[4696];
    int m_state;
};

void S08105800::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000006);
}

struct S08105864 {
    void set(int v) __asm__("FUN_08105864");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[136];
    int m_value;
    char m_140[4696];
    int m_state;
};

void S08105864::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000012);
}

struct S081058a0 {
    void set(const int &v) __asm__("FUN_081058a0");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[132];
    int m_value;
    char m_136[4696];
    int m_state;
};

void S081058a0::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000044);
}

struct S08105904 {
    void set(const int &v) __asm__("FUN_08105904");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[124];
    int m_value;
    char m_128[4696];
    int m_state;
};

void S08105904::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000003d);
}

struct S08105944 {
    void set(int v) __asm__("FUN_08105944");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[120];
    int m_value;
    char m_124[4696];
    int m_state;
};

void S08105944::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000000f);
}

struct S08105980 {
    void set(int v) __asm__("FUN_08105980");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[116];
    int m_value;
    char m_120[4696];
    int m_state;
};

void S08105980::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000008);
}

struct S081059bc {
    void set(int v) __asm__("FUN_081059bc");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[112];
    int m_value;
    char m_116[4696];
    int m_state;
};

void S081059bc::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000009);
}

struct S081059f8 {
    void set(int v) __asm__("FUN_081059f8");
    void notify(unsigned id) __asm__("FUN_08102f14");
    char m_0[108];
    int m_value;
    char m_112[4696];
    int m_state;
};

void S081059f8::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000007);
}

struct S0810dd84 {
    void set(int v) __asm__("FUN_0810dd84");
    void notify(unsigned id) __asm__("FUN_0810db74");
    char m_0[148];
    int m_value;
    char m_152[36];
    int m_state;
};

void S0810dd84::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000003);
}

struct S0810de20 {
    void set(unsigned short v) __asm__("FUN_0810de20");
    void notify(unsigned id) __asm__("FUN_0810db74");
    char m_0[140];
    unsigned short m_value;
    char m_142[38];
    int m_state;
};

void S0810de20::set(unsigned short v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000002);
}

struct S0810de88 {
    void set(int v) __asm__("FUN_0810de88");
    void notify(unsigned id) __asm__("FUN_0810db74");
    char m_0[108];
    int m_value;
    char m_112[60];
    int m_state;
};

void S0810de88::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S08167a58 {
    void set(int v) __asm__("FUN_08167a58");
    void notify(unsigned id) __asm__("FUN_08166e70");
    char m_0[668];
    int m_value;
    char m_672[208];
    int m_state;
};

void S08167a58::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000001e);
}

struct S08167a94 {
    void set(const int &v) __asm__("FUN_08167a94");
    void notify(unsigned id) __asm__("FUN_08166e70");
    char m_0[664];
    int m_value;
    char m_668[208];
    int m_state;
};

void S08167a94::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000014);
}

struct S08167be4 {
    void set(const int &v) __asm__("FUN_08167be4");
    void notify(unsigned id) __asm__("FUN_08166e70");
    char m_0[612];
    int m_value;
    char m_616[244];
    int m_state;
};

void S08167be4::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000016);
}

struct S08167c78 {
    void set(int v) __asm__("FUN_08167c78");
    void notify(unsigned id) __asm__("FUN_08166e70");
    char m_0[516];
    int m_value;
    char m_520[328];
    int m_state;
};

void S08167c78::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000000f);
}

struct S08167d74 {
    void set(int v) __asm__("FUN_08167d74");
    void notify(unsigned id) __asm__("FUN_08166e70");
    char m_0[472];
    int m_value;
    char m_476[360];
    int m_state;
};

void S08167d74::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000010);
}

struct S08167e10 {
    void set(int v) __asm__("FUN_08167e10");
    void notify(unsigned id) __asm__("FUN_08166e70");
    char m_0[280];
    int m_value;
    char m_284[540];
    int m_state;
};

void S08167e10::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000000a);
}

struct S08167e4c {
    void set(unsigned short v) __asm__("FUN_08167e4c");
    void notify(unsigned id) __asm__("FUN_08166e70");
    char m_0[276];
    unsigned short m_value;
    char m_278[542];
    int m_state;
};

void S08167e4c::set(unsigned short v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000001f);
}

struct S08167f08 {
    void set(int v) __asm__("FUN_08167f08");
    void notify(unsigned id) __asm__("FUN_08166e70");
    char m_0[256];
    int m_value;
    char m_260[548];
    int m_state;
};

void S08167f08::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000020);
}

struct S08167f44 {
    void set(const int &v) __asm__("FUN_08167f44");
    void notify(unsigned id) __asm__("FUN_08166e70");
    char m_0[252];
    int m_value;
    char m_256[548];
    int m_state;
};

void S08167f44::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000001);
}

struct S08167f84 {
    void set(int v) __asm__("FUN_08167f84");
    void notify(unsigned id) __asm__("FUN_08166e70");
    char m_0[248];
    int m_value;
    char m_252[548];
    int m_state;
};

void S08167f84::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000008);
}

struct S08168020 {
    void set(const int &v) __asm__("FUN_08168020");
    void notify(unsigned id) __asm__("FUN_08166e70");
    char m_0[212];
    int m_value;
    char m_216[572];
    int m_state;
};

void S08168020::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000001a);
}

struct S08168060 {
    void set(const int &v) __asm__("FUN_08168060");
    void notify(unsigned id) __asm__("FUN_08166e70");
    char m_0[208];
    int m_value;
    char m_212[572];
    int m_state;
};

void S08168060::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000001c);
}

struct S081680a0 {
    void set(const int &v) __asm__("FUN_081680a0");
    void notify(unsigned id) __asm__("FUN_08166e70");
    char m_0[204];
    int m_value;
    char m_208[572];
    int m_state;
};

void S081680a0::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000021);
}

struct S081681cc {
    void set(int v) __asm__("FUN_081681cc");
    void notify(unsigned id) __asm__("FUN_08166e70");
    char m_0[120];
    int m_value;
    char m_124[636];
    int m_state;
};

void S081681cc::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000004);
}

struct S08168208 {
    void set(const int &v) __asm__("FUN_08168208");
    void notify(unsigned id) __asm__("FUN_08166e70");
    char m_0[116];
    int m_value;
    char m_120[636];
    int m_state;
};

void S08168208::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000013);
}

struct S08168248 {
    void set(unsigned char v) __asm__("FUN_08168248");
    void notify(unsigned id) __asm__("FUN_08166e70");
    char m_0[112];
    unsigned char m_value;
    char m_113[639];
    int m_state;
};

void S08168248::set(unsigned char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000003);
}

struct S08168288 {
    void set(int v) __asm__("FUN_08168288");
    void notify(unsigned id) __asm__("FUN_08166e70");
    char m_0[108];
    int m_value;
    char m_112[636];
    int m_state;
};

void S08168288::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S081739c8 {
    void set(const int &v) __asm__("FUN_081739c8");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[3512];
    int m_value;
    char m_3516[1152];
    int m_state;
};

void S081739c8::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000004c);
}

struct S08173a08 {
    void set(int v) __asm__("FUN_08173a08");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[3508];
    int m_value;
    char m_3512[1152];
    int m_state;
};

void S08173a08::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000004d);
}

struct S08173a44 {
    void set(int v) __asm__("FUN_08173a44");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[3504];
    int m_value;
    char m_3508[1152];
    int m_state;
};

void S08173a44::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000004f);
}

struct S08173b40 {
    void set(int v) __asm__("FUN_08173b40");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[3388];
    int m_value;
    char m_3392[1256];
    int m_state;
};

void S08173b40::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000053);
}

struct S08173e4c {
    void set(int v) __asm__("FUN_08173e4c");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[2432];
    int m_value;
    char m_2436[2176];
    int m_state;
};

void S08173e4c::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000041);
}

struct S08173fa8 {
    void set(int v) __asm__("FUN_08173fa8");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[2364];
    int m_value;
    char m_2368[2228];
    int m_state;
};

void S08173fa8::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000058);
}

struct S08173fe4 {
    void set(int v) __asm__("FUN_08173fe4");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[2360];
    int m_value;
    char m_2364[2228];
    int m_state;
};

void S08173fe4::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000000e);
}

struct S08174020 {
    void set(int v) __asm__("FUN_08174020");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[2356];
    int m_value;
    char m_2360[2228];
    int m_state;
};

void S08174020::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000000f);
}

struct S0817405c {
    void set(unsigned char v) __asm__("FUN_0817405c");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[2352];
    unsigned char m_value;
    char m_2353[2231];
    int m_state;
};

void S0817405c::set(unsigned char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000000a);
}

struct S08174098 {
    void set(int v) __asm__("FUN_08174098");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[2348];
    int m_value;
    char m_2352[2228];
    int m_state;
};

void S08174098::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000000b);
}

struct S081742b4 {
    void set(int v) __asm__("FUN_081742b4");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[1420];
    int m_value;
    char m_1424[3132];
    int m_state;
};

void S081742b4::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000002);
}

struct S081742f0 {
    void set(int v) __asm__("FUN_081742f0");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[1416];
    int m_value;
    char m_1420[3132];
    int m_state;
};

void S081742f0::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000001);
}

struct S081744ac {
    void set(int v) __asm__("FUN_081744ac");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[868];
    int m_value;
    char m_872[3660];
    int m_state;
};

void S081744ac::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000037);
}

struct S081745a8 {
    void set(int v) __asm__("FUN_081745a8");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[772];
    int m_value;
    char m_776[3744];
    int m_state;
};

void S081745a8::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000039);
}

struct S081745e4 {
    void set(const int &v) __asm__("FUN_081745e4");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[768];
    int m_value;
    char m_772[3744];
    int m_state;
};

void S081745e4::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000003a);
}

struct S08174684 {
    void set(int v) __asm__("FUN_08174684");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[664];
    int m_value;
    char m_668[3840];
    int m_state;
};

void S08174684::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000034);
}

struct S081746c0 {
    void set(int v) __asm__("FUN_081746c0");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[660];
    int m_value;
    char m_664[3840];
    int m_state;
};

void S081746c0::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000030);
}

struct S081746fc {
    void set(int v) __asm__("FUN_081746fc");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[656];
    int m_value;
    char m_660[3840];
    int m_state;
};

void S081746fc::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000003b);
}

struct S08174738 {
    void set(int v) __asm__("FUN_08174738");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[652];
    int m_value;
    char m_656[3840];
    int m_state;
};

void S08174738::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000035);
}

struct S08174774 {
    void set(int v) __asm__("FUN_08174774");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[648];
    int m_value;
    char m_652[3840];
    int m_state;
};

void S08174774::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000032);
}

struct S081747b0 {
    void set(int v) __asm__("FUN_081747b0");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[644];
    int m_value;
    char m_648[3840];
    int m_state;
};

void S081747b0::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000002f);
}

struct S0817484c {
    void set(const int &v) __asm__("FUN_0817484c");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[608];
    int m_value;
    char m_612[3868];
    int m_state;
};

void S0817484c::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000003c);
}

struct S081749ac {
    void set(int v) __asm__("FUN_081749ac");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[432];
    int m_value;
    char m_436[4028];
    int m_state;
};

void S081749ac::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000042);
}

struct S081749e8 {
    void set(int v) __asm__("FUN_081749e8");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[428];
    int m_value;
    char m_432[4028];
    int m_state;
};

void S081749e8::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000043);
}

struct S08174a24 {
    void set(int v) __asm__("FUN_08174a24");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[424];
    int m_value;
    char m_428[4028];
    int m_state;
};

void S08174a24::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000044);
}

struct S08174a60 {
    void set(int v) __asm__("FUN_08174a60");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[420];
    int m_value;
    char m_424[4028];
    int m_state;
};

void S08174a60::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000001a);
}

struct S08174b5c {
    void set(int v) __asm__("FUN_08174b5c");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[324];
    int m_value;
    char m_328[4112];
    int m_state;
};

void S08174b5c::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000028);
}

struct S08174b98 {
    void set(int v) __asm__("FUN_08174b98");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[320];
    int m_value;
    char m_324[4112];
    int m_state;
};

void S08174b98::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000025);
}

struct S08174bd4 {
    void set(const int &v) __asm__("FUN_08174bd4");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[316];
    int m_value;
    char m_320[4112];
    int m_state;
};

void S08174bd4::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000027);
}

struct S08174c14 {
    void set(const int &v) __asm__("FUN_08174c14");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[312];
    int m_value;
    char m_316[4112];
    int m_state;
};

void S08174c14::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000026);
}

struct S08174c54 {
    void set(int v) __asm__("FUN_08174c54");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[308];
    int m_value;
    char m_312[4112];
    int m_state;
};

void S08174c54::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000001e);
}

struct S08174c90 {
    void set(int v) __asm__("FUN_08174c90");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[304];
    int m_value;
    char m_308[4112];
    int m_state;
};

void S08174c90::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000001b);
}

struct S08174ccc {
    void set(int v) __asm__("FUN_08174ccc");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[300];
    int m_value;
    char m_304[4112];
    int m_state;
};

void S08174ccc::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000014);
}

struct S08174d68 {
    void set(const int &v) __asm__("FUN_08174d68");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[288];
    int m_value;
    char m_292[4116];
    int m_state;
};

void S08174d68::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000016);
}

struct S08174e08 {
    void set(int v) __asm__("FUN_08174e08");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[280];
    int m_value;
    char m_284[4116];
    int m_state;
};

void S08174e08::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000020);
}

struct S08174e44 {
    void set(int v) __asm__("FUN_08174e44");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[276];
    int m_value;
    char m_280[4116];
    int m_state;
};

void S08174e44::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000021);
}

struct S08174e80 {
    void set(int v) __asm__("FUN_08174e80");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[272];
    int m_value;
    char m_276[4116];
    int m_state;
};

void S08174e80::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000012);
}

struct S08174ebc {
    void set(int v) __asm__("FUN_08174ebc");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[268];
    int m_value;
    char m_272[4116];
    int m_state;
};

void S08174ebc::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000051);
}

struct S08174ef8 {
    void set(int v) __asm__("FUN_08174ef8");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[264];
    int m_value;
    char m_268[4116];
    int m_state;
};

void S08174ef8::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000050);
}

struct S08174f34 {
    void set(int v) __asm__("FUN_08174f34");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[260];
    int m_value;
    char m_264[4116];
    int m_state;
};

void S08174f34::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000019);
}

struct S08174f70 {
    void set(int v) __asm__("FUN_08174f70");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[256];
    int m_value;
    char m_260[4116];
    int m_state;
};

void S08174f70::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000018);
}

struct S0817506c {
    void set(unsigned char v) __asm__("FUN_0817506c");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[204];
    unsigned char m_value;
    char m_205[4159];
    int m_state;
};

void S0817506c::set(unsigned char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000046);
}

struct S081750a8 {
    void set(const int &v) __asm__("FUN_081750a8");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[200];
    int m_value;
    char m_204[4156];
    int m_state;
};

void S081750a8::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000002a);
}

struct S081750e8 {
    void set(const int &v) __asm__("FUN_081750e8");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[196];
    int m_value;
    char m_200[4156];
    int m_state;
};

void S081750e8::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000002c);
}

struct S08175128 {
    void set(int v) __asm__("FUN_08175128");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[192];
    int m_value;
    char m_196[4156];
    int m_state;
};

void S08175128::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000002d);
}

struct S08175164 {
    void set(const int &v) __asm__("FUN_08175164");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[188];
    int m_value;
    char m_192[4156];
    int m_state;
};

void S08175164::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000002b);
}

struct S081751a4 {
    void set(int v) __asm__("FUN_081751a4");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[184];
    int m_value;
    char m_188[4156];
    int m_state;
};

void S081751a4::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S081751e0 {
    void set(int v) __asm__("FUN_081751e0");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[180];
    int m_value;
    char m_184[4156];
    int m_state;
};

void S081751e0::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000001f);
}

struct S08175338 {
    void set(int v) __asm__("FUN_08175338");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[116];
    int m_value;
    char m_120[4204];
    int m_state;
};

void S08175338::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000022);
}

struct S08175374 {
    void set(const int &v) __asm__("FUN_08175374");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[112];
    int m_value;
    char m_116[4204];
    int m_state;
};

void S08175374::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000024);
}

struct S081753b4 {
    void set(int v) __asm__("FUN_081753b4");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    char m_0[108];
    int m_value;
    char m_112[4204];
    int m_state;
};

void S081753b4::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000023);
}

struct S0817d568 {
    void set(int v) __asm__("FUN_0817d568");
    void notify(unsigned id) __asm__("FUN_0817d3b8");
    char m_0[180];
    int m_value;
    char m_184[16];
    int m_state;
};

void S0817d568::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000001);
}

struct S0817d5a4 {
    void set(int v) __asm__("FUN_0817d5a4");
    void notify(unsigned id) __asm__("FUN_0817d3b8");
    char m_0[116];
    int m_value;
    char m_120[72];
    int m_state;
};

void S0817d5a4::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000003);
}

struct S0817d5e0 {
    void set(int v) __asm__("FUN_0817d5e0");
    void notify(unsigned id) __asm__("FUN_0817d3b8");
    char m_0[112];
    int m_value;
    char m_116[72];
    int m_state;
};

void S0817d5e0::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000004);
}

struct S0817d61c {
    void set(int v) __asm__("FUN_0817d61c");
    void notify(unsigned id) __asm__("FUN_0817d3b8");
    char m_0[108];
    int m_value;
    char m_112[72];
    int m_state;
};

void S0817d61c::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000002);
}

struct S0817fac8 {
    void set(const int &v) __asm__("FUN_0817fac8");
    void notify(unsigned id) __asm__("FUN_0817f78c");
    char m_0[964];
    int m_value;
    char m_968[36];
    int m_state;
};

void S0817fac8::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000002);
}

struct S0817fb3c {
    void set(int v) __asm__("FUN_0817fb3c");
    void notify(unsigned id) __asm__("FUN_0817f78c");
    char m_0[864];
    int m_value;
    char m_868[124];
    int m_state;
};

void S0817fb3c::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000009);
}

struct S0817fba8 {
    void set(int v) __asm__("FUN_0817fba8");
    void notify(unsigned id) __asm__("FUN_0817f78c");
    char m_0[124];
    int m_value;
    char m_128[856];
    int m_state;
};

void S0817fba8::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000003);
}

struct S0817fbe4 {
    void set(int v) __asm__("FUN_0817fbe4");
    void notify(unsigned id) __asm__("FUN_0817f78c");
    char m_0[120];
    int m_value;
    char m_124[856];
    int m_state;
};

void S0817fbe4::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000008);
}

struct S0817fc20 {
    void set(int v) __asm__("FUN_0817fc20");
    void notify(unsigned id) __asm__("FUN_0817f78c");
    char m_0[116];
    int m_value;
    char m_120[856];
    int m_state;
};

void S0817fc20::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000004);
}

struct S0817fc5c {
    void set(const int &v) __asm__("FUN_0817fc5c");
    void notify(unsigned id) __asm__("FUN_0817f78c");
    char m_0[112];
    int m_value;
    char m_116[856];
    int m_state;
};

void S0817fc5c::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000007);
}

struct S0817fc9c {
    void set(const int &v) __asm__("FUN_0817fc9c");
    void notify(unsigned id) __asm__("FUN_0817f78c");
    char m_0[108];
    int m_value;
    char m_112[856];
    int m_state;
};

void S0817fc9c::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000006);
}

struct S084584b0 {
    void set(int v) __asm__("FUN_084584b0");
    void notify(unsigned id) __asm__("FUN_0845800c");
    char m_0[264];
    int m_value;
    char m_268[52];
    int m_state;
};

void S084584b0::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000000c);
}

struct S084584ec {
    void set(const int &v) __asm__("FUN_084584ec");
    void notify(unsigned id) __asm__("FUN_0845800c");
    char m_0[260];
    int m_value;
    char m_264[52];
    int m_state;
};

void S084584ec::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000000a);
}

struct S0845b7f0 {
    void set(const int &v) __asm__("FUN_0845b7f0");
    void notify(unsigned id) __asm__("FUN_0845b56c");
    char m_0[196];
    int m_value;
    char m_200[24];
    int m_state;
};

void S0845b7f0::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000004);
}

struct S0845b82c {
    void set(const int &v) __asm__("FUN_0845b82c");
    void notify(unsigned id) __asm__("FUN_0845b56c");
    char m_0[192];
    int m_value;
    char m_196[24];
    int m_state;
};

void S0845b82c::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000003);
}

struct S084615ec {
    void set(const int &v) __asm__("FUN_084615ec");
    void notify(unsigned id) __asm__("FUN_08460ebc");
    char m_0[164];
    int m_value;
    char m_168[144];
    int m_state;
};

void S084615ec::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000004);
}

struct S0846162c {
    void set(const int &v) __asm__("FUN_0846162c");
    void notify(unsigned id) __asm__("FUN_08460ebc");
    char m_0[160];
    int m_value;
    char m_164[144];
    int m_state;
};

void S0846162c::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000002);
}

struct S0846ae54 {
    void set(int v) __asm__("FUN_0846ae54");
    void notify(unsigned id) __asm__("FUN_0846aca4");
    char m_0[116];
    int m_value;
    char m_120[24];
    int m_state;
};

void S0846ae54::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000003);
}

struct S0846ed34 {
    void set(unsigned char v) __asm__("FUN_0846ed34");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    char m_0[124];
    unsigned char m_value;
    char m_125[459];
    int m_state;
};

void S0846ed34::set(unsigned char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000011);
}

struct S084d6eac {
    void set(const int &v) __asm__("FUN_084d6eac");
    void notify(unsigned id) __asm__("FUN_084d6994");
    char m_0[380];
    int m_value;
    char m_384[56];
    int m_state;
};

void S084d6eac::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000000d);
}

struct S084db590 {
    void set(unsigned char v) __asm__("FUN_084db590");
    void notify(unsigned id) __asm__("FUN_084db518");
    char m_0[108];
    unsigned char m_value;
    char m_109[3];
    int m_state;
};

void S084db590::set(unsigned char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S08524520 {
    void set(const int &v) __asm__("FUN_08524520");
    void notify(unsigned id) __asm__("FUN_085244ac");
    char m_0[108];
    int m_value;
    int m_state;
};

void S08524520::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S085262f0 {
    void set(int v) __asm__("FUN_085262f0");
    void notify(unsigned id) __asm__("FUN_085261d8");
    char m_0[116];
    int m_value;
    char m_120[8];
    int m_state;
};

void S085262f0::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000002);
}

struct S0852632c {
    void set(unsigned char v) __asm__("FUN_0852632c");
    void notify(unsigned id) __asm__("FUN_085261d8");
    char m_0[112];
    unsigned char m_value;
    char m_113[11];
    int m_state;
};

void S0852632c::set(unsigned char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S0853bca0 {
    void set(int v) __asm__("FUN_0853bca0");
    void notify(unsigned id) __asm__("FUN_0853b98c");
    char m_0[428];
    int m_value;
    char m_432[44];
    int m_state;
};

void S0853bca0::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000006);
}

struct S0853bcdc {
    void set(int v) __asm__("FUN_0853bcdc");
    void notify(unsigned id) __asm__("FUN_0853b98c");
    char m_0[424];
    int m_value;
    char m_428[44];
    int m_state;
};

void S0853bcdc::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000005);
}

struct S0853be30 {
    void set(const int &v) __asm__("FUN_0853be30");
    void notify(unsigned id) __asm__("FUN_0853b98c");
    char m_0[112];
    int m_value;
    char m_116[340];
    int m_state;
};

void S0853be30::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S0853be70 {
    void set(const int &v) __asm__("FUN_0853be70");
    void notify(unsigned id) __asm__("FUN_0853b98c");
    char m_0[108];
    int m_value;
    char m_112[340];
    int m_state;
};

void S0853be70::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000002);
}

struct S0855487c {
    void set(short v) __asm__("FUN_0855487c");
    void notify(unsigned id) __asm__("FUN_0855441c");
    char m_0[136];
    short m_value;
    char m_138[86];
    int m_state;
};

void S0855487c::set(short v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000007);
}

struct S085548b8 {
    void set(const int &v) __asm__("FUN_085548b8");
    void notify(unsigned id) __asm__("FUN_0855441c");
    char m_0[132];
    int m_value;
    char m_136[84];
    int m_state;
};

void S085548b8::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000006);
}

struct S085548f8 {
    void set(const int &v) __asm__("FUN_085548f8");
    void notify(unsigned id) __asm__("FUN_0855441c");
    char m_0[128];
    int m_value;
    char m_132[84];
    int m_state;
};

void S085548f8::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000005);
}

struct S08554938 {
    void set(int v) __asm__("FUN_08554938");
    void notify(unsigned id) __asm__("FUN_0855441c");
    char m_0[124];
    int m_value;
    char m_128[84];
    int m_state;
};

void S08554938::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000003);
}

struct S08554974 {
    void set(int v) __asm__("FUN_08554974");
    void notify(unsigned id) __asm__("FUN_0855441c");
    char m_0[120];
    int m_value;
    char m_124[84];
    int m_state;
};

void S08554974::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000004);
}

struct S08554a0c {
    void set(short v) __asm__("FUN_08554a0c");
    void notify(unsigned id) __asm__("FUN_0855441c");
    char m_0[112];
    short m_value;
    char m_114[86];
    int m_state;
};

void S08554a0c::set(short v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000001);
}

struct S08554a48 {
    void set(const int &v) __asm__("FUN_08554a48");
    void notify(unsigned id) __asm__("FUN_0855441c");
    char m_0[108];
    int m_value;
    char m_112[84];
    int m_state;
};

void S08554a48::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S085f1970 {
    void set(unsigned short v) __asm__("FUN_085f1970");
    void notify(unsigned id) __asm__("FUN_085f1708");
    char m_0[132];
    unsigned short m_value;
    char m_134[30];
    int m_state;
};

void S085f1970::set(unsigned short v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000007);
}

struct S085f19e0 {
    void set(unsigned short v) __asm__("FUN_085f19e0");
    void notify(unsigned id) __asm__("FUN_085f1708");
    char m_0[126];
    unsigned short m_value;
    char m_128[28];
    int m_state;
};

void S085f19e0::set(unsigned short v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000005);
}

struct S085f1a54 {
    void set(int v) __asm__("FUN_085f1a54");
    void notify(unsigned id) __asm__("FUN_085f1708");
    char m_0[120];
    int m_value;
    char m_124[24];
    int m_state;
};

void S085f1a54::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000003);
}

struct S085f1a90 {
    void set(int v) __asm__("FUN_085f1a90");
    void notify(unsigned id) __asm__("FUN_085f1708");
    char m_0[116];
    int m_value;
    char m_120[24];
    int m_state;
};

void S085f1a90::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000002);
}

struct S085f1acc {
    void set(int v) __asm__("FUN_085f1acc");
    void notify(unsigned id) __asm__("FUN_085f1708");
    char m_0[112];
    int m_value;
    char m_116[24];
    int m_state;
};

void S085f1acc::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000001);
}

struct S085f1b08 {
    void set(unsigned short v) __asm__("FUN_085f1b08");
    void notify(unsigned id) __asm__("FUN_085f1708");
    char m_0[108];
    unsigned short m_value;
    char m_110[26];
    int m_state;
};

void S085f1b08::set(unsigned short v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S085f3228 {
    void set(const int &v) __asm__("FUN_085f3228");
    void notify(unsigned id) __asm__("FUN_085f31b4");
    char m_0[108];
    int m_value;
    int m_state;
};

void S085f3228::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S086c246c {
    void set(int v) __asm__("FUN_086c246c");
    void notify(unsigned id) __asm__("FUN_086c20ec");
    char m_0[172];
    int m_value;
    char m_176[40];
    int m_state;
};

void S086c246c::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000000a);
}

struct S086c24a8 {
    void set(int v) __asm__("FUN_086c24a8");
    void notify(unsigned id) __asm__("FUN_086c20ec");
    char m_0[168];
    int m_value;
    char m_172[40];
    int m_state;
};

void S086c24a8::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000009);
}

struct S086c2508 {
    void set(int v) __asm__("FUN_086c2508");
    void notify(unsigned id) __asm__("FUN_086c20ec");
    char m_0[160];
    int m_value;
    char m_164[40];
    int m_state;
};

void S086c2508::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000006);
}

struct S086c2544 {
    void set(int v) __asm__("FUN_086c2544");
    void notify(unsigned id) __asm__("FUN_086c20ec");
    char m_0[156];
    int m_value;
    char m_160[40];
    int m_state;
};

void S086c2544::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000007);
}

struct S086c263c {
    void set(int v) __asm__("FUN_086c263c");
    void notify(unsigned id) __asm__("FUN_086c20ec");
    char m_0[120];
    int m_value;
    char m_124[64];
    int m_state;
};

void S086c263c::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000002);
}

struct S086c2678 {
    void set(int v) __asm__("FUN_086c2678");
    void notify(unsigned id) __asm__("FUN_086c20ec");
    char m_0[116];
    int m_value;
    char m_120[64];
    int m_state;
};

void S086c2678::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000004);
}

struct S086c26b4 {
    void set(int v) __asm__("FUN_086c26b4");
    void notify(unsigned id) __asm__("FUN_086c20ec");
    char m_0[112];
    int m_value;
    char m_116[64];
    int m_state;
};

void S086c26b4::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000003);
}

struct S089c93f8 {
    void set(const int &v) __asm__("FUN_089c93f8");
    void notify(unsigned id) __asm__("FUN_089c9384");
    char m_0[108];
    int m_value;
    int m_state;
};

void S089c93f8::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S08d24190 {
    void set(unsigned short v) __asm__("FUN_08d24190");
    void notify(unsigned id) __asm__("FUN_08d24068");
    char m_0[112];
    unsigned short m_value;
    char m_114[66];
    int m_state;
};

void S08d24190::set(unsigned short v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000001);
}

struct S08d241cc {
    void set(int v) __asm__("FUN_08d241cc");
    void notify(unsigned id) __asm__("FUN_08d24068");
    char m_0[108];
    int m_value;
    char m_112[64];
    int m_state;
};

void S08d241cc::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S08d2a430 {
    void set(int v) __asm__("FUN_08d2a430");
    void notify(unsigned id) __asm__("FUN_08d29e64");
    char m_0[312];
    int m_value;
    char m_316[280];
    int m_state;
};

void S08d2a430::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000009);
}

struct S08d2a59c {
    void set(int v) __asm__("FUN_08d2a59c");
    void notify(unsigned id) __asm__("FUN_08d29e64");
    char m_0[128];
    int m_value;
    char m_132[448];
    int m_state;
};

void S08d2a59c::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000005);
}

struct S08d2a5d8 {
    void set(const int &v) __asm__("FUN_08d2a5d8");
    void notify(unsigned id) __asm__("FUN_08d29e64");
    char m_0[124];
    int m_value;
    char m_128[448];
    int m_state;
};

void S08d2a5d8::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000004);
}

struct S08d2a618 {
    void set(int v) __asm__("FUN_08d2a618");
    void notify(unsigned id) __asm__("FUN_08d29e64");
    char m_0[120];
    int m_value;
    char m_124[448];
    int m_state;
};

void S08d2a618::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000003);
}

struct S08d2a654 {
    void set(int v) __asm__("FUN_08d2a654");
    void notify(unsigned id) __asm__("FUN_08d29e64");
    char m_0[116];
    int m_value;
    char m_120[448];
    int m_state;
};

void S08d2a654::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000002);
}

struct S08d2a690 {
    void set(short v) __asm__("FUN_08d2a690");
    void notify(unsigned id) __asm__("FUN_08d29e64");
    char m_0[112];
    short m_value;
    char m_114[450];
    int m_state;
};

void S08d2a690::set(short v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000001);
}

struct S08dcf604 {
    void set(const int &v) __asm__("FUN_08dcf604");
    void notify(unsigned id) __asm__("FUN_08dcf3bc");
    char m_0[128];
    int m_value;
    char m_132[48];
    int m_state;
};

void S08dcf604::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000004);
}

struct S08dcf6dc {
    void set(int v) __asm__("FUN_08dcf6dc");
    void notify(unsigned id) __asm__("FUN_08dcf3bc");
    char m_0[108];
    int m_value;
    char m_112[52];
    int m_state;
};

void S08dcf6dc::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S08de7788 {
    void set(unsigned char v) __asm__("FUN_08de7788");
    void notify(unsigned id) __asm__("FUN_08de76c4");
    char m_0[109];
    unsigned char m_value;
    char m_110[6];
    int m_state;
};

void S08de7788::set(unsigned char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000001);
}

struct S08de9c88 {
    void set(const int &v) __asm__("FUN_08de9c88");
    void notify(unsigned id) __asm__("FUN_08de9ae0");
    char m_0[128];
    int m_value;
    char m_132[16];
    int m_state;
};

void S08de9c88::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000004);
}

struct S08de9d58 {
    void set(unsigned char v) __asm__("FUN_08de9d58");
    void notify(unsigned id) __asm__("FUN_08de9ae0");
    char m_0[108];
    unsigned char m_value;
    char m_109[23];
    int m_state;
};

void S08de9d58::set(unsigned char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S08dec1a0 {
    void set(int v) __asm__("FUN_08dec1a0");
    void notify(unsigned id) __asm__("FUN_08debe18");
    char m_0[156];
    int m_value;
    char m_160[44];
    int m_state;
};

void S08dec1a0::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000007);
}

struct S08dec1dc {
    void set(int v) __asm__("FUN_08dec1dc");
    void notify(unsigned id) __asm__("FUN_08debe18");
    char m_0[152];
    int m_value;
    char m_156[44];
    int m_state;
};

void S08dec1dc::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000006);
}

struct S08dec218 {
    void set(unsigned char v) __asm__("FUN_08dec218");
    void notify(unsigned id) __asm__("FUN_08debe18");
    char m_0[148];
    unsigned char m_value;
    char m_149[47];
    int m_state;
};

void S08dec218::set(unsigned char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000008);
}

struct S08dec2b4 {
    void set(int v) __asm__("FUN_08dec2b4");
    void notify(unsigned id) __asm__("FUN_08debe18");
    char m_0[124];
    int m_value;
    char m_128[60];
    int m_state;
};

void S08dec2b4::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000004);
}

struct S08dec2f0 {
    void set(int v) __asm__("FUN_08dec2f0");
    void notify(unsigned id) __asm__("FUN_08debe18");
    char m_0[120];
    int m_value;
    char m_124[60];
    int m_state;
};

void S08dec2f0::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000003);
}

struct S08dec32c {
    void set(int v) __asm__("FUN_08dec32c");
    void notify(unsigned id) __asm__("FUN_08debe18");
    char m_0[116];
    int m_value;
    char m_120[60];
    int m_state;
};

void S08dec32c::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000002);
}

struct S08dec368 {
    void set(int v) __asm__("FUN_08dec368");
    void notify(unsigned id) __asm__("FUN_08debe18");
    char m_0[112];
    int m_value;
    char m_116[60];
    int m_state;
};

void S08dec368::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000001);
}

struct S08dec3a4 {
    void set(int v) __asm__("FUN_08dec3a4");
    void notify(unsigned id) __asm__("FUN_08debe18");
    char m_0[108];
    int m_value;
    char m_112[60];
    int m_state;
};

void S08dec3a4::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S08dee038 {
    void set(int v) __asm__("FUN_08dee038");
    void notify(unsigned id) __asm__("FUN_08dede24");
    char m_0[124];
    int m_value;
    char m_128[20];
    int m_state;
};

void S08dee038::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000005);
}

struct S08dee074 {
    void set(int v) __asm__("FUN_08dee074");
    void notify(unsigned id) __asm__("FUN_08dede24");
    char m_0[120];
    int m_value;
    char m_124[20];
    int m_state;
};

void S08dee074::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000004);
}

struct S08dee0b0 {
    void set(int v) __asm__("FUN_08dee0b0");
    void notify(unsigned id) __asm__("FUN_08dede24");
    char m_0[116];
    int m_value;
    char m_120[20];
    int m_state;
};

void S08dee0b0::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000001);
}

struct S08dee0ec {
    void set(int v) __asm__("FUN_08dee0ec");
    void notify(unsigned id) __asm__("FUN_08dede24");
    char m_0[112];
    int m_value;
    char m_116[20];
    int m_state;
};

void S08dee0ec::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000002);
}

struct S08dee128 {
    void set(int v) __asm__("FUN_08dee128");
    void notify(unsigned id) __asm__("FUN_08dede24");
    char m_0[108];
    int m_value;
    char m_112[20];
    int m_state;
};

void S08dee128::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000003);
}

struct S08e44de8 {
    void set(const int &v) __asm__("FUN_08e44de8");
    void notify(unsigned id) __asm__("FUN_08e44d74");
    char m_0[108];
    int m_value;
    int m_state;
};

void S08e44de8::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S08e4f44c {
    void set(unsigned char v) __asm__("FUN_08e4f44c");
    void notify(unsigned id) __asm__("FUN_08e4f028");
    char m_0[289];
    unsigned char m_value;
    char m_290[66];
    int m_state;
};

void S08e4f44c::set(unsigned char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000008);
}

struct S08e4f488 {
    void set(unsigned char v) __asm__("FUN_08e4f488");
    void notify(unsigned id) __asm__("FUN_08e4f028");
    char m_0[288];
    unsigned char m_value;
    char m_289[63];
    int m_state;
};

void S08e4f488::set(unsigned char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000007);
}

struct S08e51af4 {
    void set(unsigned char v) __asm__("FUN_08e51af4");
    void notify(unsigned id) __asm__("FUN_08e512dc");
    char m_0[364];
    unsigned char m_value;
    char m_365[147];
    int m_state;
};

void S08e51af4::set(unsigned char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000000d);
}

struct S08e51b30 {
    void set(int v) __asm__("FUN_08e51b30");
    void notify(unsigned id) __asm__("FUN_08e512dc");
    char m_0[360];
    int m_value;
    char m_364[144];
    int m_state;
};

void S08e51b30::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000000c);
}

struct S08e51b6c {
    void set(unsigned char v) __asm__("FUN_08e51b6c");
    void notify(unsigned id) __asm__("FUN_08e512dc");
    char m_0[358];
    unsigned char m_value;
    char m_359[145];
    int m_state;
};

void S08e51b6c::set(unsigned char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000000b);
}

struct S08e51ba8 {
    void set(unsigned short v) __asm__("FUN_08e51ba8");
    void notify(unsigned id) __asm__("FUN_08e512dc");
    char m_0[356];
    unsigned short m_value;
    char m_358[142];
    int m_state;
};

void S08e51ba8::set(unsigned short v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000000a);
}

struct S08e54720 {
    void set(int v) __asm__("FUN_08e54720");
    void notify(unsigned id) __asm__("FUN_08e543cc");
    char m_0[288];
    int m_value;
    char m_292[84];
    int m_state;
};

void S08e54720::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000007);
}

struct S08e5478c {
    void set(int v) __asm__("FUN_08e5478c");
    void notify(unsigned id) __asm__("FUN_08e543cc");
    char m_0[240];
    int m_value;
    char m_244[124];
    int m_state;
};

void S08e5478c::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000005);
}

struct S08e54828 {
    void set(unsigned char v) __asm__("FUN_08e54828");
    void notify(unsigned id) __asm__("FUN_08e543cc");
    char m_0[198];
    unsigned char m_value;
    char m_199[161];
    int m_state;
};

void S08e54828::set(unsigned char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000003);
}

struct S08e55c48 {
    void set(int v) __asm__("FUN_08e55c48");
    void notify(unsigned id) __asm__("FUN_08e55b4c");
    char m_0[108];
    int m_value;
    char m_112[32];
    int m_state;
};

void S08e55c48::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S0902a0b4 {
    void set(const int &v) __asm__("FUN_0902a0b4");
    void notify(unsigned id) __asm__("FUN_0902a040");
    char m_0[108];
    int m_value;
    int m_state;
};

void S0902a0b4::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S09128d90 {
    void set(int v) __asm__("FUN_09128d90");
    void notify(unsigned id) __asm__("FUN_09128a0c");
    char m_0[124];
    int m_value;
    char m_128[32];
    int m_state;
};

void S09128d90::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000004);
}

struct S09128dcc {
    void set(unsigned short v) __asm__("FUN_09128dcc");
    void notify(unsigned id) __asm__("FUN_09128a0c");
    char m_0[120];
    unsigned short m_value;
    char m_122[34];
    int m_state;
};

void S09128dcc::set(unsigned short v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000003);
}

struct S09128e84 {
    void set(unsigned char v) __asm__("FUN_09128e84");
    void notify(unsigned id) __asm__("FUN_09128a0c");
    char m_0[108];
    unsigned char m_value;
    char m_109[35];
    int m_state;
};

void S09128e84::set(unsigned char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S091423e8 {
    void set(const int &v) __asm__("FUN_091423e8");
    void notify(unsigned id) __asm__("FUN_091420a4");
    char m_0[328];
    int m_value;
    char m_332[32];
    int m_state;
};

void S091423e8::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000007);
}

struct S09161a1c {
    void set(unsigned char v) __asm__("FUN_09161a1c");
    void notify(unsigned id) __asm__("FUN_09160c30");
    char m_0[112];
    unsigned char m_value;
    char m_113[187];
    int m_state;
};

void S09161a1c::set(unsigned char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000008);
}

struct S09194c5c {
    void set(unsigned char v) __asm__("FUN_09194c5c");
    void notify(unsigned id) __asm__("FUN_09194aa0");
    char m_0[108];
    unsigned char m_value;
    char m_109[11];
    int m_state;
};

void S09194c5c::set(unsigned char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S091a22f4 {
    void set(const int &v) __asm__("FUN_091a22f4");
    void notify(unsigned id) __asm__("FUN_091a1ee0");
    char m_0[320];
    int m_value;
    char m_324[44];
    int m_state;
};

void S091a22f4::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000007);
}

struct S091b57ac {
    void set(unsigned char v) __asm__("FUN_091b57ac");
    void notify(unsigned id) __asm__("FUN_091b55bc");
    char m_0[108];
    unsigned char m_value;
    char m_109[15];
    int m_state;
};

void S091b57ac::set(unsigned char v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S091b6ea8 {
    void set(const int &v) __asm__("FUN_091b6ea8");
    void notify(unsigned id) __asm__("FUN_091b6dcc");
    char m_0[108];
    int m_value;
    char m_112[4];
    int m_state;
};

void S091b6ea8::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S091bc988 {
    void set(int v) __asm__("FUN_091bc988");
    void notify(unsigned id) __asm__("FUN_091bc508");
    char m_0[188];
    int m_value;
    char m_192[52];
    int m_state;
};

void S091bc988::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc000000c);
}

struct S091bd6b8 {
    void set(unsigned short v) __asm__("FUN_091bd6b8");
    void notify(unsigned id) __asm__("FUN_091bd4b8");
    char m_0[110];
    unsigned short m_value;
    char m_112[12];
    int m_state;
};

void S091bd6b8::set(unsigned short v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000001);
}

struct S091bd6f4 {
    void set(unsigned short v) __asm__("FUN_091bd6f4");
    void notify(unsigned id) __asm__("FUN_091bd4b8");
    char m_0[108];
    unsigned short m_value;
    char m_110[10];
    int m_state;
};

void S091bd6f4::set(unsigned short v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000000);
}

struct S09217c40 {
    void set(int v) __asm__("FUN_09217c40");
    void notify(unsigned id) __asm__("FUN_092179e0");
    char m_0[180];
    int m_value;
    char m_184[24];
    int m_state;
};

void S09217c40::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000006);
}

struct S09217c7c {
    void set(int v) __asm__("FUN_09217c7c");
    void notify(unsigned id) __asm__("FUN_092179e0");
    char m_0[176];
    int m_value;
    char m_180[24];
    int m_state;
};

void S09217c7c::set(int v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000005);
}

struct S09217d78 {
    void set(const int &v) __asm__("FUN_09217d78");
    void notify(unsigned id) __asm__("FUN_092179e0");
    char m_0[140];
    int m_value;
    char m_144[48];
    int m_state;
};

void S09217d78::set(const int &v)
{
    if (m_state == 2 && m_value == v)
        return;
    m_value = v;
    notify(0xc0000002);
}

