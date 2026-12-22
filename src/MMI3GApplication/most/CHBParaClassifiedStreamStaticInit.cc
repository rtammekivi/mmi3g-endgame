/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"
#include "CHBTrace.h"

inline void *operator new(unsigned, void *place) throw()
{
    return place;
}

class CHBMemoryStream;

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructStream(CHBMemoryStream *stream) __asm__("FUN_0807dd08");
void destroyString(CHBString *string) __asm__("FUN_08077774");
void destroyStream(CHBMemoryStream *stream) __asm__("FUN_0807d524");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceSetValueStream __asm__("d_09d0ae4c");
extern const char textSetValueStream[] __asm__("s_098083c0");
extern const CHBTraceInfo traceValidateStream __asm__("d_09d0ae40");
extern const char textValidateStream[] __asm__("s_0980840c");
extern CHBMemoryStream memoryStream __asm__("d_09d0ae28");
extern CHBString defaultString __asm__("d_09d0ae24");

void staticInitHBParaClassifiedStream(int initialize, int priority) __asm__("FUN_08c7d6e0");

void staticInitHBParaClassifiedStream(int initialize, int priority)
{
    int k = 0xffff;
    int first = priority == k;
    int starting = initialize == 1;
    int g = first & starting;
    if (int c = g)
        traceInfoInit(&traceSetValueStream, textSetValueStream);
    if (int c = g)
        traceInfoInit(&traceValidateStream, textValidateStream);
    if (int c = g)
        constructStream(&memoryStream);
    if (int c = g)
        new (&defaultString) CHBString;
    int stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        destroyString(&defaultString);
    if (int c = g)
        destroyStream(&memoryStream);
    if (int c = g)
        traceInfoFini(&traceValidateStream);
    if (int c = g)
        traceInfoFini(&traceSetValueStream);
}
