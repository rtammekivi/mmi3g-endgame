/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock0910fd98 __asm__("d_09cf5e04");
extern const char file0910fd98[] __asm__("d_099c8f24");

struct E0910fd98a {
    int m_0;
};

struct E0910fd98b {
    int m_0;
};

struct E0910fd98c {
    int m_0;
};

struct L0910fd98a {
    int m_count;
    E0910fd98a &at(int) __asm__("FUN_0882bcf8");
};

struct L0910fd98b {
    int m_count;
    E0910fd98b &at(int) __asm__("FUN_0882ba94");
};

struct L0910fd98c {
    int m_count;
    E0910fd98c &at(int) __asm__("FUN_0882b824");
};

struct A0910fd98 {
    L0910fd98a m_0;
    char m_pad4[16];
    L0910fd98b m_20;
    char m_pad24[24];
    L0910fd98c m_48;
    char m_pad52[12];
    int m_64;
    int m_68;
    int m_72;
    int m_76;
    int m_80;
    CHBString m_84;
};

struct C0910fd98 {
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void opA(const E0910fd98a &) __asm__("FUN_0910e80c");
    void opB(const E0910fd98b &) __asm__("FUN_0910e87c");
    void opC(const E0910fd98c &) __asm__("FUN_0910e964");
    void f(A0910fd98 &p) __asm__("FUN_0910fd98");
};

void C0910fd98::f(A0910fd98 &p)
{
    if (!this)
        hbAssertFailed(1281, file0910fd98);
    int n = p.m_0.m_count;
    op0870018c_1(n);
    if (lockStatus(&lock0910fd98) != -1)
        return;
    for (int i = 0; i < n; i++) {
        opA(p.m_0.at(i));
        if (lockStatus(&lock0910fd98) != -1)
            return;
    }
    int m = p.m_20.m_count;
    op0870018c_1(m);
    if (lockStatus(&lock0910fd98) != -1)
        return;
    for (int i = 0; i < m; i++) {
        opB(p.m_20.at(i));
        if (lockStatus(&lock0910fd98) != -1)
            return;
    }
    int k = p.m_48.m_count;
    op0870018c_1(k);
    if (lockStatus(&lock0910fd98) != -1)
        return;
    for (int i = 0; i < k; i++) {
        opC(p.m_48.at(i));
        if (lockStatus(&lock0910fd98) != -1)
            return;
    }
    op0870018c_1(p.m_72);
    if (lockStatus(&lock0910fd98) != -1)
        return;
    op0870018c_1(p.m_76);
    if (lockStatus(&lock0910fd98) != -1)
        return;
    op0870018c_1(p.m_80);
    if (lockStatus(&lock0910fd98) != -1)
        return;
    {
        CHBString s = p.m_84;
        opStr(s);
        if (lockStatus(&lock0910fd98) != -1)
            return;
    }
}
