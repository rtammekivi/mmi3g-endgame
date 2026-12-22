/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

const char *implVersion() __asm__("FUN_08df175c");
void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const char *moduleVersion __asm__("d_09d102d4");
extern const CHBTraceInfo traceMemCopyToBytePtr __asm__("d_09d102c8");
extern const char textMemCopyToBytePtr[] __asm__("s_0985a450");
extern const CHBTraceInfo traceReadValUInt8 __asm__("d_09d102bc");
extern const char textReadValUInt8[] __asm__("s_0985a488");
extern const CHBTraceInfo traceReadValUInt16 __asm__("d_09d102b0");
extern const char textReadValUInt16[] __asm__("s_0985a4bc");
extern const CHBTraceInfo traceReadValUInt32 __asm__("d_09d102a4");
extern const char textReadValUInt32[] __asm__("s_0985a4f4");
extern const CHBTraceInfo traceReadValString __asm__("d_09d10298");
extern const char textReadValString[] __asm__("s_0985a52c");
extern const CHBTraceInfo traceReadValString2 __asm__("d_09d1028c");
extern const char textReadValString2[] __asm__("s_0985a564");
extern const CHBTraceInfo traceReadASCII __asm__("d_09d10280");
extern const char textReadASCII[] __asm__("s_0985a59c");
extern const CHBTraceInfo traceReadUNICODE __asm__("d_09d10274");
extern const char textReadUNICODE[] __asm__("s_0985a5d0");
extern const CHBTraceInfo traceReadValLogdevStream __asm__("d_09d10268");
extern const char textReadValLogdevStream[] __asm__("s_0985a604");
extern const CHBTraceInfo traceReadValLogdevStream2 __asm__("d_09d1025c");
extern const char textReadValLogdevStream2[] __asm__("s_0985a640");

void staticInitHBIStreamMOSTRead(int initialize, int priority) __asm__("FUN_08df1534");

void staticInitHBIStreamMOSTRead(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        moduleVersion = implVersion();
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMemCopyToBytePtr, textMemCopyToBytePtr);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadValUInt8, textReadValUInt8);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadValUInt16, textReadValUInt16);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadValUInt32, textReadValUInt32);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadValString, textReadValString);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadValString2, textReadValString2);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadASCII, textReadASCII);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadUNICODE, textReadUNICODE);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadValLogdevStream, textReadValLogdevStream);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadValLogdevStream2, textReadValLogdevStream2);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadValLogdevStream2);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadValLogdevStream);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadUNICODE);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadASCII);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadValString2);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadValString);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadValUInt32);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadValUInt16);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadValUInt8);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMemCopyToBytePtr);
}
