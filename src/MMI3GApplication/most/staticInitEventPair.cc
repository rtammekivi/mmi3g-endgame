/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void eventInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void eventInfoFini(const CHBTraceInfo *info) __asm__("FUN_08084e30");
void eventCreatorInit(const CHBTraceInfo *info, const char *name, void *creator) __asm__("FUN_0807c900");
void eventCreatorFini(const CHBTraceInfo *info) __asm__("FUN_0807c94c");

extern const CHBTraceInfo traceE089d7108A __asm__("d_09d08d88");
extern const CHBTraceInfo traceE089d7108B __asm__("d_09d08d7c");
extern const char nameE089d7108[] __asm__("s_09723064");
extern char creatorE089d7108[] __asm__("FUN_089d7090");
void staticInitE089d7108(int initialize, int priority) __asm__("FUN_089d7108");

void staticInitE089d7108(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE089d7108A, nameE089d7108);
    if (int c = g)
        eventCreatorInit(&traceE089d7108B, nameE089d7108, creatorE089d7108);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE089d7108B);
    if (int c = g)
        eventInfoFini(&traceE089d7108A);
}

extern const CHBTraceInfo traceE089dd7d4A __asm__("d_09d08e14");
extern const CHBTraceInfo traceE089dd7d4B __asm__("d_09d08e08");
extern const char nameE089dd7d4[] __asm__("s_09724c28");
extern char creatorE089dd7d4[] __asm__("FUN_089dd75c");
void staticInitE089dd7d4(int initialize, int priority) __asm__("FUN_089dd7d4");

void staticInitE089dd7d4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE089dd7d4A, nameE089dd7d4);
    if (int c = g)
        eventCreatorInit(&traceE089dd7d4B, nameE089dd7d4, creatorE089dd7d4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE089dd7d4B);
    if (int c = g)
        eventInfoFini(&traceE089dd7d4A);
}

extern const CHBTraceInfo traceE089dd9c8A __asm__("d_09d08e24");
extern const CHBTraceInfo traceE089dd9c8B __asm__("d_09d08e18");
extern const char nameE089dd9c8[] __asm__("s_09724c78");
extern char creatorE089dd9c8[] __asm__("FUN_089dd990");
void staticInitE089dd9c8(int initialize, int priority) __asm__("FUN_089dd9c8");

void staticInitE089dd9c8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE089dd9c8A, nameE089dd9c8);
    if (int c = g)
        eventCreatorInit(&traceE089dd9c8B, nameE089dd9c8, creatorE089dd9c8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE089dd9c8B);
    if (int c = g)
        eventInfoFini(&traceE089dd9c8A);
}

extern const CHBTraceInfo traceE089ea868A __asm__("d_09d08e60");
extern const CHBTraceInfo traceE089ea868B __asm__("d_09d08e54");
extern const char nameE089ea868[] __asm__("s_09726a40");
extern char creatorE089ea868[] __asm__("FUN_089ea7f0");
void staticInitE089ea868(int initialize, int priority) __asm__("FUN_089ea868");

void staticInitE089ea868(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE089ea868A, nameE089ea868);
    if (int c = g)
        eventCreatorInit(&traceE089ea868B, nameE089ea868, creatorE089ea868);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE089ea868B);
    if (int c = g)
        eventInfoFini(&traceE089ea868A);
}
