/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti089b8948 __asm__("d_09d0891c");
extern const char m089b8948_1[] __asm__("d_097196b0");
extern const char m089b8948_2[] __asm__("d_097196c8");

struct Ev089b8948 {
    char pad[28];
    unsigned m_28;
};

struct C089b8948 {
    char pad[184];
    int m_184;
    void handle() __asm__("FUN_089b87ec");
    void f(const Ev089b8948 &ev) __asm__("FUN_089b8948");
};

void C089b8948::f(const Ev089b8948 &ev)
{
    CHBTrace trace(&ti089b8948);
    switch (ev.m_28) {
    case 0xc0000005U:
        handle();
        break;
    case 0x80000000U:
        trace.info(m089b8948_1, m_184);
        break;
    default:
        trace.info(m089b8948_2, m_184);
        break;
    }
}

extern const CHBTraceInfo ti089b6b5c __asm__("d_09d087f0");
extern const char m089b6b5c[] __asm__("d_0971851c");

struct Pair089b6b5c {
    int a;
    int b;
};

struct Sub089b6b5c {
    void send(const Pair089b6b5c &p) __asm__("FUN_084782c8");
};

struct C089b6b5c {
    char pad[0x36c];
    Sub089b6b5c *m_sub;
    Pair089b6b5c conv(const int *a, const int *b) __asm__("FUN_089b5fd4");
    void f(const int *a, const int *b) __asm__("FUN_089b6b5c");
};

void C089b6b5c::f(const int *a, const int *b)
{
    CHBTrace trace(&ti089b6b5c);
    Pair089b6b5c p = conv(a, b);
    if (p.a != 255 && p.b != 255)
        m_sub->send(p);
    else
        trace.info(m089b6b5c);
}
