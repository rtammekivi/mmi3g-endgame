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

