/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN7Rec12DAC1EiiiRK9CHBStringii=0x083a3828 */
#include "CHBString.h"

void init083a3828(int *p) __asm__("FUN_0839e44c");
void rel083a3828(int p) __asm__("FUN_0839ee74");

void f0839e4c0(int *p) __asm__("FUN_0839e4c0");
void f0839ef38(int *p) __asm__("FUN_0839ef38");

void f0839e4c0(int *p)
{
    *p = 0;
    init083a3828(p);
}

void f0839ef38(int *p)
{
    if (*p) {
        rel083a3828(*p);
        *p = 0;
    }
}

struct Rec12DA {
    Rec12DA(int a, int b, int c, const CHBString &s, int d, int e);
    int m_0;
    int m_4;
    int m_8;
    CHBString m_12;
    int m_16;
    int m_20;
};

Rec12DA::Rec12DA(int a, int b, int c, const CHBString &s, int d, int e)
    : m_0(a), m_4(b), m_8(c), m_12(s), m_16(d), m_20(e)
{
}
