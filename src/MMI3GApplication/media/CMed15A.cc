/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace087c046c __asm__("d_09cf9ef8");

class Cls087c046c {
public:
    void f087c046c() __asm__("FUN_087c046c");
    void g(void *p) __asm__("FUN_0879cea0");
};

struct Sub4ac087c046c {
    void h() __asm__("FUN_087a4f20");
};

struct Sub4c0087c046c {
    void k() __asm__("FUN_087c03d8");
};

void Cls087c046c::f087c046c()
{
    CHBTrace trace(&trace087c046c);
    g((char *)this + 0x478);
    g((char *)this + 0x47c);
    g((char *)this + 0x480);
    ((Sub4ac087c046c *)((char *)this + 0x4ac))->h();
    g((char *)this + 0x484);
    g((char *)this + 0x488);
    g((char *)this + 0x490);
    g((char *)this + 0x48c);
    g((char *)this + 0x494);
    g((char *)this + 0x498);
    g((char *)this + 0x474);
    g((char *)this + 0x470);
    g((char *)this + 0x49c);
    g((char *)this + 0x4a0);
    g((char *)this + 0x4a4);
    g((char *)this + 0x4a8);
    g((char *)this + 40);
    ((Sub4c0087c046c *)((char *)this + 0x4c0))->k();
}
