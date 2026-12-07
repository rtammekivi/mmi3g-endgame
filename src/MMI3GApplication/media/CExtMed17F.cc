/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t085d3f40 __asm__("d_09ce1a68");
extern const char m085d3f400[] __asm__("s_0958d700");
extern const char m085d3f401[] __asm__("s_0958d72c");
extern const char m085d3f402[] __asm__("s_0958d758");
extern const char m085d3f403[] __asm__("s_0958d780");
extern const char m085d3f404[] __asm__("s_0958d7a8");
extern const char m085d3f405[] __asm__("s_0958d7d0");
extern const char m085d3f406[] __asm__("s_0958d7fc");
extern const char m085d3f407[] __asm__("s_0958d828");
extern const char m085d3f408[] __asm__("s_0958d854");
int h085d3f40(void *p) __asm__("FUN_08c5d65c");
void *g085d3f400(void *p) __asm__("FUN_0874fdea");
void *g085d3f401(void *p) __asm__("FUN_0874fe26");
void *g085d3f402(void *p) __asm__("FUN_0874fe9e");
void *g085d3f403(void *p) __asm__("FUN_0874fe8a");
void *g085d3f404(void *p) __asm__("FUN_0874feb2");
void *g085d3f405(void *p) __asm__("FUN_0874fe3a");
void *g085d3f406(void *p) __asm__("FUN_0874fe62");
void *g085d3f407(void *p) __asm__("FUN_0874fe76");
void *g085d3f408(void *p) __asm__("FUN_0874feda");

void f085d3f40(char *self) __asm__("FUN_085d3f40");

void f085d3f40(char *self)
{
    CHBTrace trace(&t085d3f40);
    if (*(void **)(self + 44)) {
        if (!h085d3f40(g085d3f400(*(void **)(self + 44))))
            trace.error(m085d3f400);
        if (!h085d3f40(g085d3f401(*(void **)(self + 44))))
            trace.error(m085d3f401);
        if (!h085d3f40(g085d3f402(*(void **)(self + 44))))
            trace.error(m085d3f402);
        if (!h085d3f40(g085d3f403(*(void **)(self + 44))))
            trace.error(m085d3f403);
        if (!h085d3f40(g085d3f404(*(void **)(self + 44))))
            trace.error(m085d3f404);
        if (!h085d3f40(g085d3f405(*(void **)(self + 44))))
            trace.error(m085d3f405);
        if (!h085d3f40(g085d3f406(*(void **)(self + 44))))
            trace.error(m085d3f406);
        if (!h085d3f40(g085d3f407(*(void **)(self + 44))))
            trace.error(m085d3f407);
        if (!h085d3f40(g085d3f408(*(void **)(self + 44))))
            trace.error(m085d3f408);
    }
}
