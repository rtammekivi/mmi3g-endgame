/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

struct P2 {
    int a, b;
};

extern char lock090dc8f8 __asm__("d_09cf5e04");
extern const char file090dc8f8[] __asm__("d_099b22c8");

struct A090dc8f8 {
    unsigned m_0;
    unsigned m_4;
    CHBString m_8;
};

struct C090dc8f8 {
    void op087000d4_0(unsigned long long) __asm__("FUN_087000d4");
    void opStr(const CHBString &) __asm__("FUN_08700698");
    void f(const A090dc8f8 &p) __asm__("FUN_090dc8f8");
    void g(const A090dc8f8 &p) __asm__("FUN_090dcab0");
};

void C090dc8f8::f(const A090dc8f8 &p)
{
    if (!this)
        hbAssertFailed(1836, file090dc8f8);
    op087000d4_0(p.m_0);
    if (lockStatus(&lock090dc8f8) == -1) {
        op087000d4_0(p.m_4);
        if (lockStatus(&lock090dc8f8) == -1) {
            CHBString s = p.m_8;
            opStr(s);
            if (lockStatus(&lock090dc8f8) != -1)
                return;
        }
    }
}

void C090dc8f8::g(const A090dc8f8 &p)
{
    if (!this)
        hbAssertFailed(2360, file090dc8f8);
    op087000d4_0(p.m_0);
    if (lockStatus(&lock090dc8f8) == -1) {
        op087000d4_0(p.m_4);
        if (lockStatus(&lock090dc8f8) == -1) {
            CHBString s = p.m_8;
            opStr(s);
            if (lockStatus(&lock090dc8f8) != -1)
                return;
        }
    }
}
