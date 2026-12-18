/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

struct P2 {
    int a, b;
};

extern char lock090d3410 __asm__("d_09cf5e04");
extern const char file090d3410[] __asm__("d_099afe88");
struct Q090d3410 {
    char c;
};
struct A090d3410 {
    int m_0;
    int m_4;
    CHBString m_8;
    CHBString m_12;
    int m_16;
    int m_20;
    int m_24;
};
struct C090d3410 {
    void op087000d4_0(P2) __asm__("FUN_087000d4");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090d3410 &p) __asm__("FUN_090d3410");
};

void C090d3410::f(const A090d3410 &p)
{
    if (!this)
        hbAssertFailed(835, file090d3410);
    op087000d4_0(*(const P2 *)&p.m_0);
    if (lockStatus(&lock090d3410) == -1) {
        {
            CHBString s(p.m_8);
            opStr(s);
            if (lockStatus(&lock090d3410) != -1)
                return;
        }
        {
            CHBString s(p.m_12);
            opStr(s);
            if (lockStatus(&lock090d3410) != -1)
                return;
        }
        op0870018c_1(p.m_16);
        if (lockStatus(&lock090d3410) == -1) {
            op0870018c_1(p.m_20);
            if (lockStatus(&lock090d3410) == -1) {
                op0870018c_1(p.m_24);
                lockStatus(&lock090d3410);
            }
        }
    }
}


extern char lock0911a26c __asm__("d_09cf5e04");
extern const char file0911a26c[] __asm__("d_099cdd18");
struct S0911a26c {
    char m[16];
};
struct H0911a26c {
    short m;
};
struct A0911a26c {
    S0911a26c m_0;
    CHBString m_16;
    unsigned m_20;
    unsigned char m_24;
    unsigned m_28, m_32, m_36, m_40, m_44, m_48, m_52, m_56, m_60, m_64;
    unsigned char m_68, m_69;
    H0911a26c m_70, m_72;
    CHBString m_76;
};
struct C0911a26c {
    void opS(const S0911a26c &) __asm__("FUN_0911a1b4");
    void opH(const H0911a26c &) __asm__("FUN_0911a144");
    void opU(unsigned) __asm__("FUN_0870018c");
    void opB(unsigned char) __asm__("FUN_08700200");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A0911a26c &p) __asm__("FUN_0911a26c");
};

void C0911a26c::f(const A0911a26c &p)
{
    if (!this)
        hbAssertFailed(936, file0911a26c);
    opS(p.m_0);
    if (lockStatus(&lock0911a26c) != -1)
        return;
    {
        CHBString s(p.m_16);
        opStr(s);
        if (lockStatus(&lock0911a26c) != -1)
            return;
    }
    opU(p.m_20);
    if (lockStatus(&lock0911a26c) != -1)
        return;
    opB(p.m_24);
    if (lockStatus(&lock0911a26c) != -1)
        return;
    opU(p.m_28);
    if (lockStatus(&lock0911a26c) != -1)
        return;
    opU(p.m_32);
    if (lockStatus(&lock0911a26c) != -1)
        return;
    opU(p.m_36);
    if (lockStatus(&lock0911a26c) != -1)
        return;
    opU(p.m_40);
    if (lockStatus(&lock0911a26c) != -1)
        return;
    opU(p.m_44);
    if (lockStatus(&lock0911a26c) != -1)
        return;
    opU(p.m_48);
    if (lockStatus(&lock0911a26c) != -1)
        return;
    opU(p.m_52);
    if (lockStatus(&lock0911a26c) != -1)
        return;
    opU(p.m_56);
    if (lockStatus(&lock0911a26c) != -1)
        return;
    opU(p.m_60);
    if (lockStatus(&lock0911a26c) != -1)
        return;
    opU(p.m_64);
    if (lockStatus(&lock0911a26c) != -1)
        return;
    opB(p.m_68);
    if (lockStatus(&lock0911a26c) != -1)
        return;
    opB(p.m_69);
    if (lockStatus(&lock0911a26c) != -1)
        return;
    opH(p.m_70);
    if (lockStatus(&lock0911a26c) != -1)
        return;
    opH(p.m_72);
    if (lockStatus(&lock0911a26c) != -1)
        return;
    {
        CHBString s(p.m_76);
        opStr(s);
        if (lockStatus(&lock0911a26c) != -1)
            return;
    }
}

extern char lock0911a5e8 __asm__("d_09cf5e04");
extern const char file0911a5e8[] __asm__("d_099cdd18");
struct S0911a5e8 {
    int m[2];
};
struct A0911a5e8 {
    S0911a5e8 m_0;
    unsigned m_8;
    unsigned char m_12, m_13;
    unsigned m_16;
    CHBString m_20, m_24, m_28, m_32;
};
struct C0911a5e8 {
    void opS(const S0911a5e8 &) __asm__("FUN_0911a470");
    void opU(unsigned) __asm__("FUN_0870018c");
    void opB(unsigned char) __asm__("FUN_08700200");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A0911a5e8 &p) __asm__("FUN_0911a5e8");
};

void C0911a5e8::f(const A0911a5e8 &p)
{
    if (!this)
        hbAssertFailed(1258, file0911a5e8);
    opS(p.m_0);
    if (lockStatus(&lock0911a5e8) != -1)
        return;
    opU(p.m_8);
    if (lockStatus(&lock0911a5e8) != -1)
        return;
    opB(p.m_12);
    if (lockStatus(&lock0911a5e8) != -1)
        return;
    opB(p.m_13);
    if (lockStatus(&lock0911a5e8) != -1)
        return;
    opU(p.m_16);
    if (lockStatus(&lock0911a5e8) != -1)
        return;
    {
        CHBString s(p.m_20);
        opStr(s);
        if (lockStatus(&lock0911a5e8) != -1)
            return;
    }
    {
        CHBString s(p.m_24);
        opStr(s);
        if (lockStatus(&lock0911a5e8) != -1)
            return;
    }
    {
        CHBString s(p.m_28);
        opStr(s);
        if (lockStatus(&lock0911a5e8) != -1)
            return;
    }
    {
        CHBString s(p.m_32);
        opStr(s);
        if (lockStatus(&lock0911a5e8) != -1)
            return;
    }
}
