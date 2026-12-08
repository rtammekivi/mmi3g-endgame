/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock0910a450 __asm__("d_09cf5e04");
extern const char file0910a450[] __asm__("d_099c68f8");
extern const char file090bf444[] __asm__("d_099a72dc");

struct L0910a450 {
    int m_count;
    CHBString &at(int) __asm__("FUN_0806c590");
};

struct A0910a450 {
    CHBString m_0;
    L0910a450 m_4;
    char m_pad8[12];
    L0910a450 m_20;
};

struct C0910a450 {
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A0910a450 &p) __asm__("FUN_0910a450");
};

void C0910a450::f(A0910a450 &p)
{
    if (!this)
        hbAssertFailed(905, file0910a450);
    {
        CHBString s = p.m_0;
        opStr(s);
        if (lockStatus(&lock0910a450) != -1)
            return;
    }
    int n = p.m_4.m_count;
    op0870018c_1(n);
    if (lockStatus(&lock0910a450) != -1)
        return;
    for (int i = 0; i < n; i++) {
        CHBString s = p.m_4.at(i);
        opStr(s);
        if (lockStatus(&lock0910a450) != -1)
            return;
    }
    int m = p.m_20.m_count;
    op0870018c_1(m);
    if (lockStatus(&lock0910a450) != -1)
        return;
    for (int i = 0; i < m; i++) {
        CHBString s = p.m_20.at(i);
        opStr(s);
        if (lockStatus(&lock0910a450) != -1)
            return;
    }
}

struct L090bf444 {
    int m_count;
    signed char &at(int) __asm__("FUN_0832be04");
};

struct A090bf444 {
    unsigned short m_0;
    unsigned char m_2;
    char m_pad3;
    unsigned short m_4;
    char m_pad6[2];
    CHBString m_8;
    CHBString m_12;
    unsigned m_16;
    L090bf444 m_20;
};

struct C090bf444 {
    void op087000d4_0(unsigned long long) __asm__("FUN_087000d4");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void op08700200_2(int) __asm__("FUN_08700200");
    void op087002b8_3(int) __asm__("FUN_087002b8");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A090bf444 &p) __asm__("FUN_090bf444");
};

void C090bf444::f(A090bf444 &p)
{
    if (!this)
        hbAssertFailed(775, file090bf444);
    op0870018c_1(p.m_0);
    if (lockStatus(&lock0910a450) != -1)
        return;
    op08700200_2(p.m_2);
    if (lockStatus(&lock0910a450) != -1)
        return;
    op087000d4_0(p.m_16);
    if (lockStatus(&lock0910a450) != -1)
        return;
    op0870018c_1(p.m_4);
    if (lockStatus(&lock0910a450) != -1)
        return;
    {
        CHBString s = p.m_8;
        opStr(s);
        if (lockStatus(&lock0910a450) != -1)
            return;
    }
    {
        CHBString s = p.m_12;
        opStr(s);
        if (lockStatus(&lock0910a450) != -1)
            return;
    }
    int n = p.m_20.m_count;
    op0870018c_1(n);
    if (lockStatus(&lock0910a450) != -1)
        return;
    for (int i = 0; i < n; i++) {
        op087002b8_3(p.m_20.at(i));
        if (lockStatus(&lock0910a450) != -1)
            return;
    }
}
