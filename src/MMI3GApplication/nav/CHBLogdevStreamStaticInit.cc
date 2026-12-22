/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CHBEventName;

const char *implVersion() __asm__("FUN_08df175c");
void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void eventNameInit(CHBEventName *event, const char *name) __asm__("FUN_08084e20");
void eventNameFini(CHBEventName *event) __asm__("FUN_08084e30");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const char *moduleVersion __asm__("d_09d10258");
extern const CHBTraceInfo traceMemCopyToBytePtr __asm__("d_09d1024c");
extern const char textMemCopyToBytePtr[] __asm__("s_09859da8");
extern const CHBTraceInfo traceReadValUInt8 __asm__("d_09d10240");
extern const char textReadValUInt8[] __asm__("s_09859de0");
extern const CHBTraceInfo traceReadValUInt16 __asm__("d_09d10234");
extern const char textReadValUInt16[] __asm__("s_09859e14");
extern const CHBTraceInfo traceReadValUInt32 __asm__("d_09d10228");
extern const char textReadValUInt32[] __asm__("s_09859e48");
extern const CHBTraceInfo traceReadValString __asm__("d_09d1021c");
extern const char textReadValString[] __asm__("s_09859e7c");
extern const CHBTraceInfo traceReadValString2 __asm__("d_09d10210");
extern const char textReadValString2[] __asm__("s_09859eb0");
extern const CHBTraceInfo traceReadASCII __asm__("d_09d10204");
extern const char textReadASCII[] __asm__("s_09859ee4");
extern const CHBTraceInfo traceReadUNICODE __asm__("d_09d101f8");
extern const char textReadUNICODE[] __asm__("s_09859f14");
extern const CHBTraceInfo traceReadValLogdevStream __asm__("d_09d101ec");
extern const char textReadValLogdevStream[] __asm__("s_09859f44");
extern const CHBTraceInfo traceReadValLogdevStream2 __asm__("d_09d101e0");
extern const char textReadValLogdevStream2[] __asm__("s_09859f7c");
extern const CHBTraceInfo traceWriteValNavByteVector __asm__("d_09d101d4");
extern const char textWriteValNavByteVector[] __asm__("s_09859fb8");
extern const CHBTraceInfo traceWriteValLogdevStream __asm__("d_09d101c8");
extern const char textWriteValLogdevStream[] __asm__("s_09859ff4");
extern const CHBTraceInfo traceWriteValLogdevStream2 __asm__("d_09d101bc");
extern const char textWriteValLogdevStream2[] __asm__("s_0985a030");
extern CHBEventName eventNameCHBLogdevStream __asm__("d_09d101b8");
extern const char textCHBLogdevStream[] __asm__("s_0985a06c");

void staticInitHBLogdevStream(int initialize, int priority) __asm__("FUN_08df09f8");

void staticInitHBLogdevStream(int initialize, int priority)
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
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceWriteValNavByteVector, textWriteValNavByteVector);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceWriteValLogdevStream, textWriteValLogdevStream);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceWriteValLogdevStream2, textWriteValLogdevStream2);
    if (int now = priority == 0xffff && initialize == 1)
        eventNameInit(&eventNameCHBLogdevStream, textCHBLogdevStream);
    if (int now = priority == 0xffff && initialize == 0)
        eventNameFini(&eventNameCHBLogdevStream);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceWriteValLogdevStream2);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceWriteValLogdevStream);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceWriteValNavByteVector);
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
