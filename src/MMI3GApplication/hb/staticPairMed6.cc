/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void eventInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void eventInfoFini(const CHBTraceInfo *info) __asm__("FUN_08084e30");
void eventCreatorInit(const CHBTraceInfo *info, const char *name, void *creator) __asm__("FUN_0807c900");
void eventCreatorFini(const CHBTraceInfo *info) __asm__("FUN_0807c94c");

extern const CHBTraceInfo traceE08f655e8A __asm__("d_09d769ac");
extern const CHBTraceInfo traceE08f655e8B __asm__("d_09d769a0");
extern const char nameE08f655e8[] __asm__("s_09930c50");
extern char creatorE08f655e8[] __asm__("FUN_08f65570");
void staticInitE08f655e8(int initialize, int priority) __asm__("FUN_08f655e8");

void staticInitE08f655e8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08f655e8A, nameE08f655e8);
    if (int c = g)
        eventCreatorInit(&traceE08f655e8B, nameE08f655e8, creatorE08f655e8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08f655e8B);
    if (int c = g)
        eventInfoFini(&traceE08f655e8A);
}

extern const CHBTraceInfo traceE08f65ed8A __asm__("d_09d769bc");
extern const CHBTraceInfo traceE08f65ed8B __asm__("d_09d769b0");
extern const char nameE08f65ed8[] __asm__("s_09930c9c");
extern char creatorE08f65ed8[] __asm__("FUN_08f65ea0");
void staticInitE08f65ed8(int initialize, int priority) __asm__("FUN_08f65ed8");

void staticInitE08f65ed8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08f65ed8A, nameE08f65ed8);
    if (int c = g)
        eventCreatorInit(&traceE08f65ed8B, nameE08f65ed8, creatorE08f65ed8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08f65ed8B);
    if (int c = g)
        eventInfoFini(&traceE08f65ed8A);
}

