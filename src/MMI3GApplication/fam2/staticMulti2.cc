/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void traceInfoInitB(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void traceInfoFiniB(const CHBTraceInfo *info) __asm__("FUN_08084e30");

extern const CHBTraceInfo t08588ca0_9ce0be0 __asm__("d_09ce0be0");
extern const char n08588ca0_956e164[] __asm__("s_0956e164");
extern const CHBTraceInfo t08588ca0_9ce0bd4 __asm__("d_09ce0bd4");
extern const char n08588ca0_956e1ac[] __asm__("s_0956e1ac");
extern const CHBTraceInfo t08588ca0_9ce0bd0 __asm__("d_09ce0bd0");
extern const char n08588ca0_956e1e8[] __asm__("s_0956e1e8");
void f08588ca0(int initialize, int priority) __asm__("FUN_08588ca0");

void f08588ca0(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t08588ca0_9ce0be0, n08588ca0_956e164);
    if (int c = g)
        traceInfoInit(&t08588ca0_9ce0bd4, n08588ca0_956e1ac);
    if (int c = g)
        traceInfoInitB(&t08588ca0_9ce0bd0, n08588ca0_956e1e8);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t08588ca0_9ce0bd0);
    if (int c = g)
        traceInfoFini(&t08588ca0_9ce0bd4);
    if (int c = g)
        traceInfoFini(&t08588ca0_9ce0be0);
}

extern const CHBTraceInfo t085e17a8_9ce1dd0 __asm__("d_09ce1dd0");
extern const char n085e17a8_95937cc[] __asm__("s_095937cc");
extern const CHBTraceInfo t085e17a8_9ce1dcc __asm__("d_09ce1dcc");
extern const char n085e17a8_95937e8[] __asm__("s_095937e8");
extern const CHBTraceInfo t085e17a8_9ce1dc8 __asm__("d_09ce1dc8");
extern const char n085e17a8_9593800[] __asm__("s_09593800");
extern const CHBTraceInfo t085e17a8_9ce1dc4 __asm__("d_09ce1dc4");
extern const char n085e17a8_959381c[] __asm__("s_0959381c");
void f085e17a8(int initialize, int priority) __asm__("FUN_085e17a8");

void f085e17a8(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInitB(&t085e17a8_9ce1dd0, n085e17a8_95937cc);
    if (int c = g)
        traceInfoInitB(&t085e17a8_9ce1dcc, n085e17a8_95937e8);
    if (int c = g)
        traceInfoInitB(&t085e17a8_9ce1dc8, n085e17a8_9593800);
    if (int c = g)
        traceInfoInitB(&t085e17a8_9ce1dc4, n085e17a8_959381c);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t085e17a8_9ce1dc4);
    if (int c = g)
        traceInfoFiniB(&t085e17a8_9ce1dc8);
    if (int c = g)
        traceInfoFiniB(&t085e17a8_9ce1dcc);
    if (int c = g)
        traceInfoFiniB(&t085e17a8_9ce1dd0);
}

