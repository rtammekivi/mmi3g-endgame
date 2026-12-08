/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090df87c __asm__("d_09cf5e04");
extern const char file090df87c[] __asm__("d_099b22c8");
extern const char file0908c2e8[] __asm__("d_0998f4a8");

struct E090df87c {
    int m_0;
};

struct L090df87c {
    int m_count;
    E090df87c &at(int) __asm__("FUN_085cd428");
};

struct A090df87c {
    unsigned m_0;
    unsigned m_4;
    L090df87c m_8;
    char m_pad12[16];
    CHBString m_28;
    CHBString m_32;
    int m_36;
    int m_40;
};

struct C090df87c {
    void op087000d4_0(unsigned long long) __asm__("FUN_087000d4");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void opE(const E090df87c &) __asm__("FUN_090dcb58");
    void f(A090df87c &p) __asm__("FUN_090df87c");
};

void C090df87c::f(A090df87c &p)
{
    if (!this)
        hbAssertFailed(4383, file090df87c);
    op087000d4_0(p.m_0);
    if (lockStatus(&lock090df87c) != -1)
        return;
    op087000d4_0(p.m_4);
    if (lockStatus(&lock090df87c) != -1)
        return;
    int n = p.m_8.m_count;
    op0870018c_1(n);
    if (lockStatus(&lock090df87c) != -1)
        return;
    for (int i = 0; i < n; i++) {
        opE(p.m_8.at(i));
        if (lockStatus(&lock090df87c) != -1)
            return;
    }
    {
        CHBString s = p.m_28;
        opStr(s);
        if (lockStatus(&lock090df87c) != -1)
            return;
    }
    {
        CHBString s = p.m_32;
        opStr(s);
        if (lockStatus(&lock090df87c) != -1)
            return;
    }
    op0870018c_1(p.m_36);
    if (lockStatus(&lock090df87c) != -1)
        return;
    op0870018c_1(p.m_40);
    lockStatus(&lock090df87c);
}

struct E0908c2e8 {
    int m_0;
};

struct A0908c2e8 {
    int m_0;
    unsigned long long m_4;
    unsigned m_12;
    int m_16;
    E0908c2e8 m_20;
    char m_pad24[100];
    unsigned m_124;
    CHBString m_128;
    CHBString m_132;
    CHBString m_136;
};

struct C0908c2e8 {
    void op087000d4_0(unsigned long long) __asm__("FUN_087000d4");
    void op08700344_1(int) __asm__("FUN_08700344");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void opE(const E0908c2e8 &) __asm__("FUN_090dfe88");
    void f(const A0908c2e8 &p) __asm__("FUN_0908c2e8");
};

void C0908c2e8::f(const A0908c2e8 &p)
{
    if (!this)
        hbAssertFailed(1553, file0908c2e8);
    op087000d4_0(p.m_4);
    if (lockStatus(&lock090df87c) != -1)
        return;
    op087000d4_0(p.m_12);
    if (lockStatus(&lock090df87c) != -1)
        return;
    op08700344_1(p.m_16);
    if (lockStatus(&lock090df87c) != -1)
        return;
    opE(p.m_20);
    if (lockStatus(&lock090df87c) != -1)
        return;
    op087000d4_0(p.m_124);
    if (lockStatus(&lock090df87c) != -1)
        return;
    {
        CHBString s = p.m_128;
        opStr(s);
        if (lockStatus(&lock090df87c) != -1)
            return;
    }
    {
        CHBString s = p.m_132;
        opStr(s);
        if (lockStatus(&lock090df87c) != -1)
            return;
    }
    {
        CHBString s = p.m_136;
        opStr(s);
        if (lockStatus(&lock090df87c) != -1)
            return;
    }
}
