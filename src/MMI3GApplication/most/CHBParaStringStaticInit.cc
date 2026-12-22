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

extern const CHBTraceInfo traceSetValueString __asm__("d_09d0a7ac");
extern const char textSetValueString[] __asm__("s_098016f0");
extern const CHBTraceInfo traceWriteToStream __asm__("d_09d0a7a0");
extern const char textWriteToStream[] __asm__("s_09801730");
extern const CHBTraceInfo traceReadFromStream __asm__("d_09d0a794");
extern const char textReadFromStream[] __asm__("s_09801770");
extern const CHBTraceInfo traceValidateStream __asm__("d_09d0a788");
extern const char textValidateStream[] __asm__("s_098017b0");
extern CHBString defaultString __asm__("d_09d0a784");

void staticInitHBParaString(int initialize, int priority) __asm__("FUN_08c57d88");

void staticInitHBParaString(int initialize, int priority)
{
    int k = 0xffff;
    int first = priority == k;
    int starting = initialize == 1;
    int g = first & starting;
    if (int c = g)
        traceInfoInit(&traceSetValueString, textSetValueString);
    if (int c = g)
        traceInfoInit(&traceWriteToStream, textWriteToStream);
    if (int c = g)
        traceInfoInit(&traceReadFromStream, textReadFromStream);
    if (int c = g)
        traceInfoInit(&traceValidateStream, textValidateStream);
    if (int c = g)
        new (&defaultString) CHBString;
    int stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        destroyString(&defaultString);
    if (int c = g)
        traceInfoFini(&traceValidateStream);
    if (int c = g)
        traceInfoFini(&traceReadFromStream);
    if (int c = g)
        traceInfoFini(&traceWriteToStream);
    if (int c = g)
        traceInfoFini(&traceSetValueString);
}
