/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7Rec12FAC1ERKS_=0x0877facc */
#include "CHBTrace.h"
#include "CHBString.h"

struct Ent12F {
    char m_0[32];
    long long m_32;
    char m_40[64];
};

struct Key12F {
    long long m_0;
};

struct Lst12F {
    int m_count;
    Ent12F *at(int i) __asm__("FUN_087b2df4");
};

class Cls12F {
public:
    int f087b30a0(const Key12F *k) __asm__("FUN_087b30a0");
    char m_0[32];
    Lst12F m_32;
};

int Cls12F::f087b30a0(const Key12F *k)
{
    for (int i = 0; i < m_32.m_count; i++) {
        Ent12F *e = m_32.at(i);
        if (k->m_0 == e->m_32)
            return 1;
    }
    return 0;
}

struct Pair12F {
    int m_0;
    int m_4;
};

struct Rec12FA {
    Rec12FA(const Rec12FA &o);
    Pair12F m_0;
    CHBString m_8;
    CHBString m_12;
    int m_16;
    int m_20;
    int m_24;
};

Rec12FA::Rec12FA(const Rec12FA &o)
    : m_0(o.m_0), m_8(o.m_8), m_12(o.m_12), m_16(o.m_16), m_20(o.m_20), m_24(o.m_24)
{
}

extern const CHBTraceInfo trace087d0abc __asm__("d_09cfa480");
void init087d0abc(char *p) __asm__("FUN_087d0a28");

void f087d0abc(char *self) __asm__("FUN_087d0abc");

void f087d0abc(char *self)
{
    CHBTrace trace(&trace087d0abc);
    *(int *)(self + 64 + 20) = 0;
    *(int *)(self + 20) = 0;
    self += 28;
    init087d0abc(self);
    *(int *)(self + 52) = 0;
}
