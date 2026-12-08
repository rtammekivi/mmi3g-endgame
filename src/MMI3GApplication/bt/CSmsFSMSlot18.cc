/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0897dd24 __asm__("d_09d06200");

typedef void (*SlotFn)(void *, int);

void fnA0897dd24(void *o, int v) __asm__("FUN_0898eb10");
void fnB0897dd24(void *o, int a, int b, int c, int d) __asm__("FUN_08588fe0");

class CSmsJ {
public:
    void f0897dd24(const int *p) __asm__("FUN_0897dd24");

private:
    char m_0[0x4e4];
    void *m_4e4;
    char m_4e8[0xd84 - 0x4e8];
    char m_d84[4];
};

void CSmsJ::f0897dd24(const int *p)
{
    CHBTrace trace(&trace0897dd24);
    fnA0897dd24(m_4e4, *p);
    (*(SlotFn *)(*(char **)this + 64 + 32))(this, *p);
    int v = *p;
    if (v)
        fnB0897dd24(m_d84, 4, 0x30001, 0, 1);
    else
        fnB0897dd24(m_d84, 4, 0x30001, 0, v);
}
