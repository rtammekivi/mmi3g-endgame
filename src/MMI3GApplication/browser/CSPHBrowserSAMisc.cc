/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceInfo9d7e8cc __asm__("d_09d7e8cc");
extern const CHBTraceInfo traceInfo9d7e8d8 __asm__("d_09d7e8d8");
extern const CHBTraceInfo traceInfo9d7e8e4 __asm__("d_09d7e8e4");
extern const char text999591c[] __asm__("s_0999591c");
int call913df48(int a) __asm__("FUN_0913df48");
int call86fcfd8(void *o) __asm__("FUN_086fcfd8");
void call913df90(void *p) __asm__("FUN_0913df90");
int call86fd11c(void *o) __asm__("FUN_086fd11c");
void *call913df64(int r) __asm__("FUN_0913df64");
struct SASub { char m_0[56]; void *m_38; };
void call9099124(void *o) __asm__("FUN_09099124");

class CSPHBrowserSA {
public:
    int f09099540(int a) __asm__("FUN_09099540");
    void f090991a4() __asm__("FUN_090991a4");
    void f09099140() __asm__("FUN_09099140");

private:
    char m_pad0[124];
    SASub m_7c;
};

int CSPHBrowserSA::f09099540(int a)
{
        CHBTrace trace(&traceInfo9d7e8cc);
    return call913df48(a);
}

void CSPHBrowserSA::f090991a4()
{
        CHBTrace trace(&traceInfo9d7e8d8);
    int v = call86fcfd8(this);
    trace.info(text999591c, v);
    if (m_7c.m_38)
        call913df90(m_7c.m_38);
}

void CSPHBrowserSA::f09099140()
{
        CHBTrace trace(&traceInfo9d7e8e4);
    SASub *slot = &m_7c;
    void *h = call913df64(call86fd11c(this));
    slot->m_38 = h;
    call9099124((char *)this + 164);
}
