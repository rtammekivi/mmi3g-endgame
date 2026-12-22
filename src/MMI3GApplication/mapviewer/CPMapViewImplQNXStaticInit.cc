/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

class CHBMutex;

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructMutex(CHBMutex *mutex, int recursive, int shared) __asm__("FUN_080847d8");
void destroyMutex(CHBMutex *mutex) __asm__("FUN_080847ec");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceGetStyleArchiv __asm__("d_09ce0184");
extern const char textGetStyleArchiv[] __asm__("s_0955bbb8");
extern CHBMutex mutex __asm__("d_09ce017c");

void staticInitPMapViewImplQNX(int initialize, int priority) __asm__("FUN_085577c4");

void staticInitPMapViewImplQNX(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetStyleArchiv, textGetStyleArchiv);
    if (int now = priority == 0xffff && initialize == 1)
        constructMutex(&mutex, 1, 0);
    if (int now = priority == 0xffff && initialize == 0)
        destroyMutex(&mutex);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetStyleArchiv);
}
