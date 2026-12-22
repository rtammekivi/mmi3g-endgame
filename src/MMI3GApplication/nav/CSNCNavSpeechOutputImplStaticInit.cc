/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CNavCoreRingSpeicher;
typedef int (*ReadRing)();

const char *implVersion() __asm__("FUN_081f0ecc");
void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructRing(CNavCoreRingSpeicher *ring, ReadRing read, ReadRing readNext) __asm__("FUN_08e45f30");
void destroyRing(CNavCoreRingSpeicher *ring) __asm__("FUN_081b3e64");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const char *moduleVersion __asm__("d_09a76954");
extern const CHBTraceInfo traceRequestRGVoiceAdvice __asm__("d_09a76948");
extern const char textRequestRGVoiceAdvice[] __asm__("s_09415230");
extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a7693c");
extern const char textReadRingSpeicher[] __asm__("s_0941527c");
extern CNavCoreRingSpeicher navCoreRingSpeicher __asm__("d_09a7692c");
int readRing() __asm__("FUN_081fcc00");
int readRing2() __asm__("FUN_081fcbe4");
extern CNavCoreRingSpeicher navCoreRingSpeicher2 __asm__("d_09a7691c");
int readRing3() __asm__("FUN_081fcb58");
int readRing4() __asm__("FUN_081fcb3c");

void staticInitSNCNavSpeechOutputImpl(int initialize, int priority) __asm__("FUN_081f0d94");

void staticInitSNCNavSpeechOutputImpl(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        moduleVersion = implVersion();
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestRGVoiceAdvice, textRequestRGVoiceAdvice);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadRingSpeicher, textReadRingSpeicher);
    if (int now = priority == 0xffff && initialize == 1)
        constructRing(&navCoreRingSpeicher, readRing, readRing2);
    if (int now = priority == 0xffff && initialize == 1)
        constructRing(&navCoreRingSpeicher2, readRing3, readRing4);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRing(&navCoreRingSpeicher2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRing(&navCoreRingSpeicher);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadRingSpeicher);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestRGVoiceAdvice);
}
