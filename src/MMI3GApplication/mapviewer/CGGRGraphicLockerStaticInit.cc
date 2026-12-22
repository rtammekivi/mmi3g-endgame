/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CGGraphicLock;

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructLock(CGGraphicLock *lock, int count, int shared) __asm__("FUN_09255ec8");
void destroyLock(CGGraphicLock *lock) __asm__("FUN_09255edc");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceOutputWarning __asm__("d_09d0cb54");
extern const char textOutputWarning[] __asm__("s_098300d0");
extern CGGraphicLock graphicLock __asm__("d_09d0cb4c");

void staticInitGGRGraphicLocker(int initialize, int priority) __asm__("FUN_08d0f704");

void staticInitGGRGraphicLocker(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceOutputWarning, textOutputWarning);
    if (int now = priority == 0xffff && initialize == 1)
        constructLock(&graphicLock, 1, 0);
    if (int now = priority == 0xffff && initialize == 0)
        destroyLock(&graphicLock);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceOutputWarning);
}
