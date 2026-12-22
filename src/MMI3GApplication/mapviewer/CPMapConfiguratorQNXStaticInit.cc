/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceInitCGGROpenGL __asm__("d_09ce0220");
extern const char textInitCGGROpenGL[] __asm__("s_0955bd38");
extern const CHBTraceInfo traceCreateMapView __asm__("d_09ce0214");
extern const char textCreateMapView[] __asm__("s_0955bd80");

void staticInitPMapConfiguratorQNX(int initialize, int priority) __asm__("FUN_08558510");

void staticInitPMapConfiguratorQNX(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceInitCGGROpenGL, textInitCGGROpenGL);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCreateMapView, textCreateMapView);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCreateMapView);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceInitCGGROpenGL);
}
