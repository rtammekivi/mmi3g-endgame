/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10Sub882c4a0C1Ev=0x0882c4a0 _ZN9S088393a0C1Ev=0x088393a0 _ZN9S088394e4C1Ev=0x088394e4 */
#include "CHBString.h"

struct SubSet {
    int apply(unsigned char c) __asm__("FUN_0883226c");
    void a(const int &v) __asm__("FUN_088322ac");
    void b(const int &v) __asm__("FUN_088322ec");
};

struct Cfg {
    char c;
    int b;
    int d;
};

class CBthsPhonebookCfg {
public:
    int set(char a, int b, int c) __asm__("FUN_088331c8");
    void f1() __asm__("FUN_088332f8");
    void f2() __asm__("FUN_0883342c");

private:
    char m_0[20];
    SubSet m_sub;
    char m_pad[64 - 21];
    char m_64[40];
    int m_104;
    char m_pad2[124 - 108];
    Cfg m_cfg;
};

int CBthsPhonebookCfg::set(char a, int b, int c)
{
    m_cfg.c = a;
    if (b)
        m_cfg.b = 1;
    else
        m_cfg.b = b;
    if (c)
        m_cfg.d = 1;
    else
        m_cfg.d = c;
    m_104 = 1;
    m_sub.apply(m_cfg.c);
    return 1;
}

void CBthsPhonebookCfg::f1()
{
    if (m_cfg.b) {
        int t = 1;
        m_sub.a(t);
    } else {
        int t = m_cfg.b;
        m_sub.a(t);
    }
}

void CBthsPhonebookCfg::f2()
{
    m_104 = 0;
    if (m_cfg.d) {
        int t = 1;
        m_sub.b(t);
    } else {
        int t = m_cfg.d;
        m_sub.b(t);
    }
}

class Fwd8837ec8 {
public:
    void f(int a, int b, int c, int d, int e, int g) __asm__("FUN_08837ec8");
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47(int a, int b, int c, int d, int e, int f);
};

void Fwd8837ec8::f(int a, int b, int c, int d, int e, int g)
{
    s47(a, b, c, d, e, g);
}

struct Sub882c4a0 {
    Sub882c4a0();
    int m_0;
};

struct S088393a0 {
    S088393a0();
    int m_0, m_4, m_8;
    Sub882c4a0 m_c;
};

S088393a0::S088393a0() : m_0(0), m_4(0), m_8(0) {}

struct S088394e4 {
    S088394e4();
    int m_0;
    char *m_4;
    char *m_8;
};

S088394e4::S088394e4() : m_4(hbEmptyString), m_8(hbEmptyString) {}
