/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CHBBinary;
class CHBBinaryBuffer;

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
CHBBinaryBuffer *createBuffer(int size, int owned) __asm__("FUN_0832c1a4");
void constructBinary(CHBBinary *binary, CHBBinaryBuffer *buffer) __asm__("FUN_08322db8");
void destroyBinary(CHBBinary *binary) __asm__("FUN_08322df4");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceStreamInOperator __asm__("d_09cd8ca8");
extern const char textStreamInOperator[] __asm__("s_094897d4");
extern const CHBTraceInfo traceStreamOutOperator __asm__("d_09cd8c9c");
extern const char textStreamOutOperator[] __asm__("s_09489818");
extern CHBBinary binary __asm__("d_09cd8c98");

void staticInitHBBinaryData(int initialize, int priority) __asm__("FUN_0832caa0");

void staticInitHBBinaryData(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceStreamInOperator, textStreamInOperator);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceStreamOutOperator, textStreamOutOperator);
    if (int now = priority == 0xffff && initialize == 1)
        constructBinary(&binary, createBuffer(1, 1));
    if (int now = priority == 0xffff && initialize == 0)
        destroyBinary(&binary);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceStreamOutOperator);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceStreamInOperator);
}
