/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

class CHBMutex;

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructMutex(CHBMutex *mutex, int recursive, int shared) __asm__("FUN_080847d8");
void destroyMutex(CHBMutex *mutex) __asm__("FUN_080847ec");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceSetClipping __asm__("d_09d0cac0");
extern const char textSetClipping[] __asm__("s_0982ff8c");
extern const CHBTraceInfo traceDisableClipping __asm__("d_09d0cab4");
extern const char textDisableClipping[] __asm__("s_0982ffbc");
extern CHBMutex mutex __asm__("d_09d0caac");

void staticInitGAGLBase(int initialize, int priority) __asm__("FUN_08d0ed08");

void staticInitGAGLBase(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetClipping, textSetClipping);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDisableClipping, textDisableClipping);
    if (int now = priority == 0xffff && initialize == 1)
        constructMutex(&mutex, 1, 0);
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullScreenPointGuard == 1) {
            nullScreenPoint.m_first = 0;
            nullScreenPoint.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 0)
        --nullScreenPointGuard;
    if (int now = priority == 0xffff && initialize == 0)
        destroyMutex(&mutex);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDisableClipping);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetClipping);
}
