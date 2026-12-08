/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo trace08441848 __asm__("d_09cdc2cc");
extern const char msg08441848[] __asm__("s_0951ae68");
extern const char name08441848[] __asm__("s_0951aea8");
void *getProxy08524880(const char *name) __asm__("FUN_08524880");
void a08524988(void *) __asm__("FUN_08524988");
void b085248c4(void *) __asm__("FUN_085248c4");
int f08441848() __asm__("FUN_08441848");
int f08441848()
{
    CHBTrace trace(&trace08441848);
    trace.info(msg08441848);
    void *p = getProxy08524880(name08441848);
    a08524988(p);
    b085248c4(p);
    return 0;
}

extern const char msg084418b0[] __asm__("s_0951aeb4");
void a085249b0(void *) __asm__("FUN_085249b0");
int f084418b0() __asm__("FUN_084418b0");
int f084418b0()
{
    CHBTrace trace(&trace08441848);
    trace.info(msg084418b0);
    void *p = getProxy08524880(name08441848);
    a085249b0(p);
    b085248c4(p);
    return 0;
}

extern const CHBTraceInfo trace08409c0c __asm__("d_09cdb47c");
void h0841606c(int *) __asm__("FUN_0841606c");
void *g0850a1b4(int) __asm__("FUN_0850a1b4");
int p08509d80(void *) __asm__("FUN_08509d80");
int q08c6d43a(void *) __asm__("FUN_08c6d43a");
void f08409c0c(int *self) __asm__("FUN_08409c0c");
void f08409c0c(int *self)
{
    CHBTrace trace(&trace08409c0c);
    h0841606c(self);
    p08509d80(g0850a1b4(self[2]));
    q08c6d43a(g0850a1b4(self[2]));
}

extern const CHBTraceInfo trace0840a1f8 __asm__("d_09cdb490");
void g0841c024(int, int *) __asm__("FUN_0841c024");
void h0840b278(int *, char *) __asm__("FUN_0840b278");
void f0840a1f8(int *self, char *a) __asm__("FUN_0840a1f8");
void f0840a1f8(int *self, char *a)
{
    CHBTrace trace(&trace0840a1f8);
    if (*(short *)(a + 26) == 0xc08) {
        int v = 0;
        g0841c024(self[4], &v);
    } else
        h0840b278(self, a);
}
