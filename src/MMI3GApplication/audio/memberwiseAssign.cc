/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 memcpy=0x08049910 */

struct P090b0aa8 { int a, b; };
struct A090b0aa8 { int m[4]; void set(const A090b0aa8 &) __asm__("FUN_090b0a1c"); };
struct B090b0aa8 { int m; void set(const B090b0aa8 &) __asm__("FUN_090b0a30"); };
struct C090b0aa8 { int m[2]; void set(const C090b0aa8 &) __asm__("FUN_090b0a44"); };
struct D090b0aa8 { int m[16]; void set(const D090b0aa8 &) __asm__("FUN_090b0a58"); };
struct E090b0aa8 { int m[12]; void set(const E090b0aa8 &) __asm__("FUN_090b0a6c"); };
struct F090b0aa8 { int m[3]; void set(const F090b0aa8 &) __asm__("FUN_090b0a80"); };
struct G090b0aa8 { int m; void set(const G090b0aa8 &) __asm__("FUN_090b0a94"); };

struct T090b0aa8 {
    P090b0aa8 m_0;
    A090b0aa8 m_8;
    B090b0aa8 m_18;
    C090b0aa8 m_1c;
    int m_24;
    D090b0aa8 m_28;
    E090b0aa8 m_68;
    F090b0aa8 m_98;
    int m_a4, m_a8, m_ac, m_b0, m_b4, m_b8;
    int m_bc, m_c0, m_c4, m_c8;
    G090b0aa8 m_cc;
    void assign(const T090b0aa8 &o) __asm__("FUN_090b0aa8");
};

void T090b0aa8::assign(const T090b0aa8 &o)
{
    m_0 = o.m_0;
    m_8.set(o.m_8);
    m_18.set(o.m_18);
    m_1c.set(o.m_1c);
    m_24 = o.m_24;
    m_28.set(o.m_28);
    m_68.set(o.m_68);
    m_98.set(o.m_98);
    m_a4 = o.m_a4;
    m_a8 = o.m_a8;
    m_ac = o.m_ac;
    m_b0 = o.m_b0;
    m_b4 = o.m_b4;
    m_b8 = o.m_b8;
    m_bc = o.m_bc;
    m_c0 = o.m_c0;
    m_c4 = o.m_c4;
    m_c8 = o.m_c8;
    m_cc.set(o.m_cc);
}


struct P090eca04 { int a, b; };
struct B090eca04 { char m[16]; };
struct T090eca04 { int a, b, c; };
struct X090eca04 { int m[7]; void set(const X090eca04 &) __asm__("FUN_090ec948"); X090eca04 &operator=(const X090eca04 &o) { set(o); return *this; } };
struct Y090eca04 { int m[4]; void set(const Y090eca04 &) __asm__("FUN_090ec96c"); Y090eca04 &operator=(const Y090eca04 &o) { set(o); return *this; } };
struct Z090eca04 { int m[7]; void set(const Z090eca04 &) __asm__("FUN_090ec990"); Z090eca04 &operator=(const Z090eca04 &o) { set(o); return *this; } };
struct V090eca04 { int m[8]; void set(const V090eca04 &) __asm__("FUN_090ec9b4"); };
struct W090eca04 { int m[8]; void set(const W090eca04 &) __asm__("FUN_090ec9dc"); };
struct E090eca04 { int m; E090eca04 &operator=(const E090eca04 &) { return *this; } };
struct SX090eca04 { T090eca04 t; X090eca04 x; };
struct SY090eca04 { T090eca04 t; Y090eca04 y; };
struct SZ090eca04 { T090eca04 t; Z090eca04 z; };

struct R090eca04 {
    P090eca04 m_0;
    B090eca04 m_8;
    SX090eca04 m_18;
    SY090eca04 m_40;
    SZ090eca04 m_5c;
    T090eca04 m_84;
    V090eca04 m_90;
    B090eca04 m_b0;
    W090eca04 m_c0;
    B090eca04 m_e0;
    int m_f0;
    int m_f4;
    E090eca04 m_f8;
    int m_fc;
    void assign(const R090eca04 &o) __asm__("FUN_090eca04");
};

void R090eca04::assign(const R090eca04 &o)
{
    m_0 = o.m_0;
    m_8 = o.m_8;
    m_18 = o.m_18;
    m_40 = o.m_40;
    m_5c = o.m_5c;
    m_84 = o.m_84;
    m_90.set(o.m_90);
    m_b0 = o.m_b0;
    m_c0.set(o.m_c0);
    m_e0 = o.m_e0;
    m_f0 = o.m_f0;
    m_f4 = o.m_f4;
    m_f8 = o.m_f8;
    m_fc = o.m_fc;
}

struct P090fc118 { int a, b; };
struct T090fc118 { int a, b, c; };
struct X090fc118 { int m[2]; void set(const X090fc118 &) __asm__("FUN_090fc0c0"); };
struct Y090fc118 { int m[2]; void set(const Y090fc118 &) __asm__("FUN_090fc0ec"); };

struct R090fc118 {
    P090fc118 m_0;
    P090fc118 m_8;
    int m_10;
    P090fc118 m_14;
    P090fc118 m_1c;
    P090fc118 m_24;
    int m_2c;
    P090fc118 m_30;
    P090fc118 m_38;
    P090fc118 m_40;
    int m_48;
    P090fc118 m_4c;
    P090fc118 m_54;
    P090fc118 m_5c;
    int m_64;
    P090fc118 m_68;
    P090fc118 m_70;
    P090fc118 m_78;
    int m_80;
    P090fc118 m_84;
    P090fc118 m_8c;
    P090fc118 m_94;
    int m_9c;
    P090fc118 m_a0;
    int m_a8;
    P090fc118 m_ac;
    int m_b4;
    P090fc118 m_b8;
    int m_c0;
    P090fc118 m_c4;
    int m_cc;
    P090fc118 m_d0;
    int m_d8;
    T090fc118 m_dc;
    P090fc118 m_e8;
    int m_f0;
    int m_f4;
    int m_f8;
    P090fc118 m_fc;
    int m_104;
    X090fc118 m_108;
    Y090fc118 m_110;
    void assign(const R090fc118 &o) __asm__("FUN_090fc118");
};

void R090fc118::assign(const R090fc118 &o)
{
    m_0 = o.m_0;
    m_8 = o.m_8;
    m_10 = o.m_10;
    m_14 = o.m_14;
    m_1c = o.m_1c;
    m_24 = o.m_24;
    m_2c = o.m_2c;
    m_30 = o.m_30;
    m_38 = o.m_38;
    m_40 = o.m_40;
    m_48 = o.m_48;
    m_4c = o.m_4c;
    m_54 = o.m_54;
    m_5c = o.m_5c;
    m_64 = o.m_64;
    m_68 = o.m_68;
    m_70 = o.m_70;
    m_78 = o.m_78;
    m_80 = o.m_80;
    m_84 = o.m_84;
    m_8c = o.m_8c;
    m_94 = o.m_94;
    m_9c = o.m_9c;
    m_a0 = o.m_a0;
    m_a8 = o.m_a8;
    m_ac = o.m_ac;
    m_b4 = o.m_b4;
    m_b8 = o.m_b8;
    m_c0 = o.m_c0;
    m_c4 = o.m_c4;
    m_cc = o.m_cc;
    m_d0 = o.m_d0;
    m_d8 = o.m_d8;
    m_dc = o.m_dc;
    m_e8 = o.m_e8;
    m_f0 = o.m_f0;
    m_f4 = o.m_f4;
    m_f8 = o.m_f8;
    m_fc = o.m_fc;
    m_104 = o.m_104;
    m_108.set(o.m_108);
    m_110.set(o.m_110);
}
