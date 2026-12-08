/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo trace090c5660 __asm__("d_09d7f010");
extern const char file090c5660[] __asm__("s_099a9d4c");
extern const char strA090c5660[] __asm__("s_099aa74c");
extern const char strB090c5660[] __asm__("s_099aa750");
extern const char msg090c5660[] __asm__("s_099aa758");

struct P090c5660 {
    int m_0;
};

struct Msg090c5660 {
    short m_0;
    short m_2;
    int m_4;
    void send() __asm__("FUN_090c5640");
};

struct S090c5660 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    void f(P090c5660 *p, int b) __asm__("FUN_090c5660");
};

void S090c5660::f(P090c5660 *p, int b)
{
    CHBTrace trace(&trace090c5660);
    if (!p)
        hbAssertFailed(178, file090c5660);
    int id = p->m_0;
    trace.info(msg090c5660, name(), id, b ? strA090c5660 : strB090c5660);
    Msg090c5660 m;
    int k = b == 0;
    m.m_2 = 0x9000 + k;
    m.m_4 = (int)p;
    m.m_0 = op0();
    m.send();
}

