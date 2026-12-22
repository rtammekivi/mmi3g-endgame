/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"
#include "CHBTrace.h"

inline void *operator new(unsigned, void *place) throw()
{
    return place;
}

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void destroyString(CHBString *string) __asm__("FUN_08077774");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceCHBString __asm__("d_09a6b4d0");
extern const char textCHBString[] __asm__("s_093d5438");
extern const CHBTraceInfo traceFormat __asm__("d_09a6b4c4");
extern const char textFormat[] __asm__("s_093d5468");
extern CHBString defaultString __asm__("d_09a6b4c0");

void staticInitHBString(int initialize, int priority) __asm__("FUN_08079458");

void staticInitHBString(int initialize, int priority)
{
    int k = 0xffff;
    int first = priority == k;
    int starting = initialize == 1;
    int g = first & starting;
    if (int c = g)
        traceInfoInit(&traceCHBString, textCHBString);
    if (int c = g)
        traceInfoInit(&traceFormat, textFormat);
    if (int c = g)
        new (&defaultString) CHBString;
    int stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        destroyString(&defaultString);
    if (int c = g)
        traceInfoFini(&traceFormat);
    if (int c = g)
        traceInfoFini(&traceCHBString);
}
