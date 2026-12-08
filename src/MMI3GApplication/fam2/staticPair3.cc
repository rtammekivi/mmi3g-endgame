/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void eventInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void eventInfoFini(const CHBTraceInfo *info) __asm__("FUN_08084e30");
void eventCreatorInit(const CHBTraceInfo *info, const char *name, void *creator) __asm__("FUN_0807c900");
void eventCreatorFini(const CHBTraceInfo *info) __asm__("FUN_0807c94c");

extern const CHBTraceInfo traceE08538cecA __asm__("d_09cdfb78");
extern const CHBTraceInfo traceE08538cecB __asm__("d_09cdfb6c");
extern const char nameE08538cec[] __asm__("s_0955345c");
extern char creatorE08538cec[] __asm__("FUN_08538c74");
void staticInitE08538cec(int initialize, int priority) __asm__("FUN_08538cec");

void staticInitE08538cec(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08538cecA, nameE08538cec);
    if (int c = g)
        eventCreatorInit(&traceE08538cecB, nameE08538cec, creatorE08538cec);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08538cecB);
    if (int c = g)
        eventInfoFini(&traceE08538cecA);
}

extern const CHBTraceInfo traceE0853f504A __asm__("d_09cdfccc");
extern const CHBTraceInfo traceE0853f504B __asm__("d_09cdfcc0");
extern const char nameE0853f504[] __asm__("s_09554360");
extern char creatorE0853f504[] __asm__("FUN_0853f48c");
void staticInitE0853f504(int initialize, int priority) __asm__("FUN_0853f504");

void staticInitE0853f504(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0853f504A, nameE0853f504);
    if (int c = g)
        eventCreatorInit(&traceE0853f504B, nameE0853f504, creatorE0853f504);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0853f504B);
    if (int c = g)
        eventInfoFini(&traceE0853f504A);
}

extern const CHBTraceInfo traceE085408a0A __asm__("d_09cdfd18");
extern const CHBTraceInfo traceE085408a0B __asm__("d_09cdfd0c");
extern const char nameE085408a0[] __asm__("s_09554528");
extern char creatorE085408a0[] __asm__("FUN_08540828");
void staticInitE085408a0(int initialize, int priority) __asm__("FUN_085408a0");

void staticInitE085408a0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE085408a0A, nameE085408a0);
    if (int c = g)
        eventCreatorInit(&traceE085408a0B, nameE085408a0, creatorE085408a0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE085408a0B);
    if (int c = g)
        eventInfoFini(&traceE085408a0A);
}

extern const CHBTraceInfo traceE08540c20A __asm__("d_09cdfd28");
extern const CHBTraceInfo traceE08540c20B __asm__("d_09cdfd1c");
extern const char nameE08540c20[] __asm__("s_09554570");
extern char creatorE08540c20[] __asm__("FUN_08540be8");
void staticInitE08540c20(int initialize, int priority) __asm__("FUN_08540c20");

void staticInitE08540c20(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08540c20A, nameE08540c20);
    if (int c = g)
        eventCreatorInit(&traceE08540c20B, nameE08540c20, creatorE08540c20);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08540c20B);
    if (int c = g)
        eventInfoFini(&traceE08540c20A);
}

