/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo trace08703f1c __asm__("d_09cf6298");
extern const char file08703f1c[] __asm__("s_095d6bc8");
extern const char msgA08703f1c[] __asm__("s_095d6bd8");
extern const char msgB08703f1c[] __asm__("s_095d6be4");

struct P08703f1c {
};

struct Y08703f1c {
    void put(P08703f1c *p, void *q) __asm__("FUN_087059d4");
};

struct S08703f1c {
    void f(P08703f1c *p) __asm__("FUN_08703f1c");
    int test(P08703f1c *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P08703f1c *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y08703f1c *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S08703f1c::f(P08703f1c *p)
{
    CHBTrace trace(&trace08703f1c);
    if (!sub().m_y)
        hbAssertFailed(116, file08703f1c);
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA08703f1c, n, value(p));
    } else {
        int n = name();
        trace.info(msgB08703f1c, n, value(p));
    }
}
