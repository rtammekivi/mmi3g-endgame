/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CHBThreadAttributes;

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void constructAttributes(CHBThreadAttributes *attributes, short priority, int stackSize, signed char policy, int flags, short floor, short ceiling) __asm__("FUN_0804d37c");

extern const CHBTraceInfo traceRunThreadProc __asm__("d_09a6b5d8");
extern const char textRunThreadProc[] __asm__("s_093d6410");
extern CHBThreadAttributes defaultAttributes __asm__("d_09a6b5c4");

void staticInitHBThread(int initialize, int priority) __asm__("FUN_080840a0");

void staticInitHBThread(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRunThreadProc, textRunThreadProc);
    if (int now = priority == 0xffff && initialize == 1)
        constructAttributes(&defaultAttributes, 0x7fff, 0, -1, 0, 0x7fff, 0x7fff);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRunThreadProc);
}
