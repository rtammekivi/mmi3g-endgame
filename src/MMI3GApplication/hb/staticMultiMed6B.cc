/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void traceInfoInitB(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void traceInfoFiniB(const CHBTraceInfo *info) __asm__("FUN_08084e30");

extern const CHBTraceInfo t087b2940_9cf9c30 __asm__("d_09cf9c30");
extern const char n087b2940_960c3bc[] __asm__("s_0960c3bc");
extern const CHBTraceInfo t087b2940_9cf9c24 __asm__("d_09cf9c24");
extern const char n087b2940_960c3fc[] __asm__("s_0960c3fc");
extern const CHBTraceInfo t087b2940_9cf9c20 __asm__("d_09cf9c20");
extern const char n087b2940_960c438[] __asm__("s_0960c438");
void f087b2940(int initialize, int priority) __asm__("FUN_087b2940");

void f087b2940(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t087b2940_9cf9c30, n087b2940_960c3bc);
    if (int c = g)
        traceInfoInit(&t087b2940_9cf9c24, n087b2940_960c3fc);
    if (int c = g)
        traceInfoInitB(&t087b2940_9cf9c20, n087b2940_960c438);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFiniB(&t087b2940_9cf9c20);
    if (int c = g)
        traceInfoFini(&t087b2940_9cf9c24);
    if (int c = g)
        traceInfoFini(&t087b2940_9cf9c30);
}

extern const CHBTraceInfo t0879c4c4_9cf9340 __asm__("d_09cf9340");
extern const char n0879c4c4_95ff1ec[] __asm__("s_095ff1ec");
extern const CHBTraceInfo t0879c4c4_9cf9334 __asm__("d_09cf9334");
extern const char n0879c4c4_95ff224[] __asm__("s_095ff224");
extern const CHBTraceInfo t0879c4c4_9cf9328 __asm__("d_09cf9328");
extern const char n0879c4c4_95ff264[] __asm__("s_095ff264");
extern const CHBTraceInfo t0879c4c4_9cf931c __asm__("d_09cf931c");
extern const char n0879c4c4_95ff29c[] __asm__("s_095ff29c");
extern const CHBTraceInfo t0879c4c4_9cf9310 __asm__("d_09cf9310");
extern const char n0879c4c4_95ff2d8[] __asm__("s_095ff2d8");
extern const CHBTraceInfo t0879c4c4_9cf9304 __asm__("d_09cf9304");
extern const char n0879c4c4_95ff324[] __asm__("s_095ff324");
extern const CHBTraceInfo t0879c4c4_9cf92f8 __asm__("d_09cf92f8");
extern const char n0879c4c4_95ff36c[] __asm__("s_095ff36c");
extern const CHBTraceInfo t0879c4c4_9cf92ec __asm__("d_09cf92ec");
extern const char n0879c4c4_95ff3b0[] __asm__("s_095ff3b0");
extern const CHBTraceInfo t0879c4c4_9cf92e0 __asm__("d_09cf92e0");
extern const char n0879c4c4_95ff3f4[] __asm__("s_095ff3f4");
extern const CHBTraceInfo t0879c4c4_9cf92d4 __asm__("d_09cf92d4");
extern const char n0879c4c4_95ff43c[] __asm__("s_095ff43c");
extern const CHBTraceInfo t0879c4c4_9cf92c8 __asm__("d_09cf92c8");
extern const char n0879c4c4_95ff488[] __asm__("s_095ff488");
extern const CHBTraceInfo t0879c4c4_9cf92bc __asm__("d_09cf92bc");
extern const char n0879c4c4_95ff4d4[] __asm__("s_095ff4d4");
extern const CHBTraceInfo t0879c4c4_9cf92b0 __asm__("d_09cf92b0");
extern const char n0879c4c4_95ff524[] __asm__("s_095ff524");
extern const CHBTraceInfo t0879c4c4_9cf92a4 __asm__("d_09cf92a4");
extern const char n0879c4c4_95ff570[] __asm__("s_095ff570");
extern const CHBTraceInfo t0879c4c4_9cf9298 __asm__("d_09cf9298");
extern const char n0879c4c4_95ff5bc[] __asm__("s_095ff5bc");
extern const CHBTraceInfo t0879c4c4_9cf928c __asm__("d_09cf928c");
extern const char n0879c4c4_95ff604[] __asm__("s_095ff604");
extern const CHBTraceInfo t0879c4c4_9cf9280 __asm__("d_09cf9280");
extern const char n0879c4c4_95ff654[] __asm__("s_095ff654");
extern const CHBTraceInfo t0879c4c4_9cf9274 __asm__("d_09cf9274");
extern const char n0879c4c4_95ff69c[] __asm__("s_095ff69c");
extern const CHBTraceInfo t0879c4c4_9cf9268 __asm__("d_09cf9268");
extern const char n0879c4c4_95ff6e4[] __asm__("s_095ff6e4");
extern const CHBTraceInfo t0879c4c4_9cf925c __asm__("d_09cf925c");
extern const char n0879c4c4_95ff730[] __asm__("s_095ff730");
extern const CHBTraceInfo t0879c4c4_9cf9250 __asm__("d_09cf9250");
extern const char n0879c4c4_95ff780[] __asm__("s_095ff780");
extern const CHBTraceInfo t0879c4c4_9cf9244 __asm__("d_09cf9244");
extern const char n0879c4c4_95ff7cc[] __asm__("s_095ff7cc");
extern const CHBTraceInfo t0879c4c4_9cf9238 __asm__("d_09cf9238");
extern const char n0879c4c4_95ff818[] __asm__("s_095ff818");
extern const CHBTraceInfo t0879c4c4_9cf922c __asm__("d_09cf922c");
extern const char n0879c4c4_95ff864[] __asm__("s_095ff864");
extern const CHBTraceInfo t0879c4c4_9cf9220 __asm__("d_09cf9220");
extern const char n0879c4c4_95ff8b0[] __asm__("s_095ff8b0");
extern const CHBTraceInfo t0879c4c4_9cf9214 __asm__("d_09cf9214");
extern const char n0879c4c4_95ff900[] __asm__("s_095ff900");
extern const CHBTraceInfo t0879c4c4_9cf9208 __asm__("d_09cf9208");
extern const char n0879c4c4_95ff944[] __asm__("s_095ff944");
extern const CHBTraceInfo t0879c4c4_9cf91fc __asm__("d_09cf91fc");
extern const char n0879c4c4_95ff990[] __asm__("s_095ff990");
extern const CHBTraceInfo t0879c4c4_9cf91f0 __asm__("d_09cf91f0");
extern const char n0879c4c4_95ff9e4[] __asm__("s_095ff9e4");
extern const CHBTraceInfo t0879c4c4_9cf91e4 __asm__("d_09cf91e4");
extern const char n0879c4c4_95ffa38[] __asm__("s_095ffa38");
extern const CHBTraceInfo t0879c4c4_9cf91d8 __asm__("d_09cf91d8");
extern const char n0879c4c4_95ffa80[] __asm__("s_095ffa80");
extern const CHBTraceInfo t0879c4c4_9cf91cc __asm__("d_09cf91cc");
extern const char n0879c4c4_95ffacc[] __asm__("s_095ffacc");
extern const CHBTraceInfo t0879c4c4_9cf91c0 __asm__("d_09cf91c0");
extern const char n0879c4c4_95ffb18[] __asm__("s_095ffb18");
extern const CHBTraceInfo t0879c4c4_9cf91b4 __asm__("d_09cf91b4");
extern const char n0879c4c4_95ffb64[] __asm__("s_095ffb64");
void f0879c4c4(int initialize, int priority) __asm__("FUN_0879c4c4");

void f0879c4c4(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf9340, n0879c4c4_95ff1ec);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf9334, n0879c4c4_95ff224);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf9328, n0879c4c4_95ff264);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf931c, n0879c4c4_95ff29c);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf9310, n0879c4c4_95ff2d8);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf9304, n0879c4c4_95ff324);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf92f8, n0879c4c4_95ff36c);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf92ec, n0879c4c4_95ff3b0);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf92e0, n0879c4c4_95ff3f4);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf92d4, n0879c4c4_95ff43c);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf92c8, n0879c4c4_95ff488);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf92bc, n0879c4c4_95ff4d4);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf92b0, n0879c4c4_95ff524);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf92a4, n0879c4c4_95ff570);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf9298, n0879c4c4_95ff5bc);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf928c, n0879c4c4_95ff604);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf9280, n0879c4c4_95ff654);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf9274, n0879c4c4_95ff69c);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf9268, n0879c4c4_95ff6e4);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf925c, n0879c4c4_95ff730);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf9250, n0879c4c4_95ff780);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf9244, n0879c4c4_95ff7cc);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf9238, n0879c4c4_95ff818);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf922c, n0879c4c4_95ff864);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf9220, n0879c4c4_95ff8b0);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf9214, n0879c4c4_95ff900);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf9208, n0879c4c4_95ff944);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf91fc, n0879c4c4_95ff990);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf91f0, n0879c4c4_95ff9e4);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf91e4, n0879c4c4_95ffa38);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf91d8, n0879c4c4_95ffa80);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf91cc, n0879c4c4_95ffacc);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf91c0, n0879c4c4_95ffb18);
    if (int c = g)
        traceInfoInit(&t0879c4c4_9cf91b4, n0879c4c4_95ffb64);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf91b4);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf91c0);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf91cc);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf91d8);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf91e4);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf91f0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf91fc);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf9208);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf9214);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf9220);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf922c);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf9238);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf9244);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf9250);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf925c);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf9268);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf9274);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf9280);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf928c);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf9298);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf92a4);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf92b0);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf92bc);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf92c8);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf92d4);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf92e0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf92ec);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf92f8);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf9304);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf9310);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf931c);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf9328);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf9334);
    if (int c = g)
        traceInfoFini(&t0879c4c4_9cf9340);
}
