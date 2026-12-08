/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void traceInfoInitB(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void traceInfoFiniB(const CHBTraceInfo *info) __asm__("FUN_08084e30");

extern const CHBTraceInfo t08923a54_9d04330 __asm__("d_09d04330");
extern const char n08923a54_96d094c[] __asm__("s_096d094c");
extern const CHBTraceInfo t08923a54_9d04324 __asm__("d_09d04324");
extern const char n08923a54_96d09a8[] __asm__("s_096d09a8");
extern const CHBTraceInfo t08923a54_9d04318 __asm__("d_09d04318");
extern const char n08923a54_96d0a04[] __asm__("s_096d0a04");
extern const CHBTraceInfo t08923a54_9d0430c __asm__("d_09d0430c");
extern const char n08923a54_96d0a64[] __asm__("s_096d0a64");
extern const CHBTraceInfo t08923a54_9d04300 __asm__("d_09d04300");
extern const char n08923a54_96d0abc[] __asm__("s_096d0abc");
void f08923a54(int initialize, int priority) __asm__("FUN_08923a54");

void f08923a54(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t08923a54_9d04330, n08923a54_96d094c);
    if (int c = g)
        traceInfoInit(&t08923a54_9d04324, n08923a54_96d09a8);
    if (int c = g)
        traceInfoInit(&t08923a54_9d04318, n08923a54_96d0a04);
    if (int c = g)
        traceInfoInit(&t08923a54_9d0430c, n08923a54_96d0a64);
    if (int c = g)
        traceInfoInit(&t08923a54_9d04300, n08923a54_96d0abc);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t08923a54_9d04300);
    if (int c = g)
        traceInfoFini(&t08923a54_9d0430c);
    if (int c = g)
        traceInfoFini(&t08923a54_9d04318);
    if (int c = g)
        traceInfoFini(&t08923a54_9d04324);
    if (int c = g)
        traceInfoFini(&t08923a54_9d04330);
}

extern const CHBTraceInfo t0897b908_9d06048 __asm__("d_09d06048");
extern const char n0897b908_96f3d50[] __asm__("s_096f3d50");
extern const CHBTraceInfo t0897b908_9d0603c __asm__("d_09d0603c");
extern const char n0897b908_96f3d80[] __asm__("s_096f3d80");
extern const CHBTraceInfo t0897b908_9d06030 __asm__("d_09d06030");
extern const char n0897b908_96f3db0[] __asm__("s_096f3db0");
extern const CHBTraceInfo t0897b908_9d06024 __asm__("d_09d06024");
extern const char n0897b908_96f3de0[] __asm__("s_096f3de0");
extern const CHBTraceInfo t0897b908_9d06018 __asm__("d_09d06018");
extern const char n0897b908_96f3e18[] __asm__("s_096f3e18");
extern const CHBTraceInfo t0897b908_9d0600c __asm__("d_09d0600c");
extern const char n0897b908_96f3e4c[] __asm__("s_096f3e4c");
extern const CHBTraceInfo t0897b908_9d06000 __asm__("d_09d06000");
extern const char n0897b908_96f3e7c[] __asm__("s_096f3e7c");
extern const CHBTraceInfo t0897b908_9d05ff4 __asm__("d_09d05ff4");
extern const char n0897b908_96f3eb4[] __asm__("s_096f3eb4");
extern const CHBTraceInfo t0897b908_9d05fe8 __asm__("d_09d05fe8");
extern const char n0897b908_96f3ef8[] __asm__("s_096f3ef8");
extern const CHBTraceInfo t0897b908_9d05fdc __asm__("d_09d05fdc");
extern const char n0897b908_96f3f34[] __asm__("s_096f3f34");
void f0897b908(int initialize, int priority) __asm__("FUN_0897b908");

void f0897b908(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0897b908_9d06048, n0897b908_96f3d50);
    if (int c = g)
        traceInfoInit(&t0897b908_9d0603c, n0897b908_96f3d80);
    if (int c = g)
        traceInfoInit(&t0897b908_9d06030, n0897b908_96f3db0);
    if (int c = g)
        traceInfoInit(&t0897b908_9d06024, n0897b908_96f3de0);
    if (int c = g)
        traceInfoInit(&t0897b908_9d06018, n0897b908_96f3e18);
    if (int c = g)
        traceInfoInit(&t0897b908_9d0600c, n0897b908_96f3e4c);
    if (int c = g)
        traceInfoInit(&t0897b908_9d06000, n0897b908_96f3e7c);
    if (int c = g)
        traceInfoInit(&t0897b908_9d05ff4, n0897b908_96f3eb4);
    if (int c = g)
        traceInfoInit(&t0897b908_9d05fe8, n0897b908_96f3ef8);
    if (int c = g)
        traceInfoInit(&t0897b908_9d05fdc, n0897b908_96f3f34);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0897b908_9d05fdc);
    if (int c = g)
        traceInfoFini(&t0897b908_9d05fe8);
    if (int c = g)
        traceInfoFini(&t0897b908_9d05ff4);
    if (int c = g)
        traceInfoFini(&t0897b908_9d06000);
    if (int c = g)
        traceInfoFini(&t0897b908_9d0600c);
    if (int c = g)
        traceInfoFini(&t0897b908_9d06018);
    if (int c = g)
        traceInfoFini(&t0897b908_9d06024);
    if (int c = g)
        traceInfoFini(&t0897b908_9d06030);
    if (int c = g)
        traceInfoFini(&t0897b908_9d0603c);
    if (int c = g)
        traceInfoFini(&t0897b908_9d06048);
}

