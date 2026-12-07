/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090f0b50 __asm__("d_09cf5e04");
extern const char file090f0b50[] __asm__("d_099bbe34");
extern const char file09097400[] __asm__("d_09993ca8");

struct L090f0b50 {
    int m_count;
    unsigned &at(int) __asm__("FUN_080d3950");
};

struct A090f0b50 {
    unsigned m_0;
    CHBString m_4;
    CHBString m_8;
    L090f0b50 m_12;
};

struct C090f0b50 {
    void op087000d4_0(unsigned long long) __asm__("FUN_087000d4");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A090f0b50 &p) __asm__("FUN_090f0b50");
};

void C090f0b50::f(A090f0b50 &p)
{
    if (!this)
        hbAssertFailed(623, file090f0b50);
    op087000d4_0(p.m_0);
    if (lockStatus(&lock090f0b50) != -1)
        return;
    {
        CHBString s = p.m_4;
        opStr(s);
        if (lockStatus(&lock090f0b50) != -1)
            return;
    }
    {
        CHBString s = p.m_8;
        opStr(s);
        if (lockStatus(&lock090f0b50) != -1)
            return;
    }
    int n = p.m_12.m_count;
    op0870018c_1(n);
    if (lockStatus(&lock090f0b50) != -1)
        return;
    for (int i = 0; i < n; i++) {
        op087000d4_0(p.m_12.at(i));
        if (lockStatus(&lock090f0b50) != -1)
            return;
    }
}

struct L09097400 {
    int m_count;
    int &at(int) __asm__("FUN_080d3950");
};

struct A09097400 {
    CHBString m_0;
    CHBString m_4;
    CHBString m_8;
    L09097400 m_12;
};

struct C09097400 {
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(A09097400 &p) __asm__("FUN_09097400");
};

void C09097400::f(A09097400 &p)
{
    if (!this)
        hbAssertFailed(691, file09097400);
    {
        CHBString s = p.m_0;
        opStr(s);
        if (lockStatus(&lock090f0b50) != -1)
            return;
    }
    {
        CHBString s = p.m_4;
        opStr(s);
        if (lockStatus(&lock090f0b50) != -1)
            return;
    }
    {
        CHBString s = p.m_8;
        opStr(s);
        if (lockStatus(&lock090f0b50) != -1)
            return;
    }
    int n = p.m_12.m_count;
    op0870018c_1(n);
    if (lockStatus(&lock090f0b50) != -1)
        return;
    for (int i = 0; i < n; i++) {
        op0870018c_1(p.m_12.at(i));
        if (lockStatus(&lock090f0b50) != -1)
            return;
    }
}
