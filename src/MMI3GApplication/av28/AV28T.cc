/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock0908c1e8 __asm__("d_09cf5e04");
extern const char file0908c1e8[] __asm__("d_0998f4a8");

struct A0908c1e8 {
    unsigned long long m_0;
    int m_8;
    unsigned m_12;
    CHBString m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
};

struct C0908c1e8 {
    void op087000d4_0(unsigned long long) __asm__("FUN_087000d4");
    void op0870018c_1(int) __asm__("FUN_0870018c");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A0908c1e8 &p) __asm__("FUN_0908c1e8");
};

void C0908c1e8::f(const A0908c1e8 &p)
{
    if (!this)
        hbAssertFailed(1075, file0908c1e8);
    op087000d4_0(p.m_0);
    if (lockStatus(&lock0908c1e8) != -1)
        return;
    op0870018c_1(p.m_8);
    if (lockStatus(&lock0908c1e8) != -1)
        return;
    op087000d4_0(p.m_12);
    if (lockStatus(&lock0908c1e8) != -1)
        return;
    {
        CHBString s = p.m_16;
        opStr(s);
        if (lockStatus(&lock0908c1e8) != -1)
            return;
    }
    op0870018c_1(p.m_20);
    if (lockStatus(&lock0908c1e8) != -1)
        return;
    op0870018c_1(p.m_24);
    if (lockStatus(&lock0908c1e8) != -1)
        return;
    op0870018c_1(p.m_28);
    if (lockStatus(&lock0908c1e8) != -1)
        return;
    op0870018c_1(p.m_32);
    lockStatus(&lock0908c1e8);
}
