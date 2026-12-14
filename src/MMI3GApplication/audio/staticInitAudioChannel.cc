/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

struct CSoundFifo;
extern CSoundFifo soundFifo __asm__("d_09cd958c");
void fifoInit(CSoundFifo *fifo, int size) __asm__("FUN_0806b5d4");
void fifoFini(CSoundFifo *fifo) __asm__("FUN_080624a4");

extern const CHBTraceInfo tracePrintStates __asm__("d_09cd95cc");
extern const char namePrintStates[] __asm__("s_094e3914");
extern const CHBTraceInfo traceGlobal __asm__("d_09cd95c0");
extern const char nameGlobal[] __asm__("s_094e394c");
extern const CHBTraceInfo traceConstructor __asm__("d_09cd95b4");
extern const char nameConstructor[] __asm__("s_094e3980");
extern const CHBTraceInfo traceStorage __asm__("d_09cd95a8");
extern const char nameStorage[] __asm__("s_094e39b8");
extern const CHBTraceInfo traceRPM __asm__("d_09cd959c");
extern const char nameRPM[] __asm__("s_094e39ec");

void staticInitAudioChannel(int initialize, int priority) __asm__("FUN_083866e0");

void staticInitAudioChannel(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&tracePrintStates, namePrintStates);
    if (int c = g)
        traceInfoInit(&traceGlobal, nameGlobal);
    if (int c = g)
        traceInfoInit(&traceConstructor, nameConstructor);
    if (int c = g)
        traceInfoInit(&traceStorage, nameStorage);
    if (int c = g)
        traceInfoInit(&traceRPM, nameRPM);
    if (int c = g)
        fifoInit(&soundFifo, 13);
    g = priority == k && initialize == 0;
    if (int c = g)
        fifoFini(&soundFifo);
    if (int c = g)
        traceInfoFini(&traceRPM);
    if (int c = g)
        traceInfoFini(&traceStorage);
    if (int c = g)
        traceInfoFini(&traceConstructor);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceGlobal);
    if (int c = g)
        traceInfoFini(&tracePrintStates);
}
