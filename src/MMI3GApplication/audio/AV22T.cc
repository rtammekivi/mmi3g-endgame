/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN9Q0836fe5cD1Ev=0x0836f47c _ZN11S0836fe5c32D1Ev=0x0836fe3c _ZN11S0836fe5c52D1Ev=0x08094ab4 _ZN9C0836fe5cD1Ev=0x0836fef0 _ZN9C0836fe5cD0Ev=0x0836fe5c _ZTV9C0836fe5c=0x0949835c */
#include "CHBTrace.h"
#include "C0836fe5c.h"

extern const CHBTraceInfo t0836fe5c __asm__("d_09cd91b0");
extern const char s0836fe5c[] __asm__("s_09498644");
void a0836fe5c(char *p, void *q) __asm__("FUN_08c6f068");

C0836fe5c::~C0836fe5c()
{
    CHBTrace trace(&t0836fe5c);
    trace.info(s0836fe5c);
    m_68 = 0;
    a0836fe5c(m_q.m20, &m_q);
}
