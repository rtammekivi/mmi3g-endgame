/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CHBParaNumberInfo;

void constructFullRange(CHBParaNumberInfo *range, int type) __asm__("FUN_0809c004");
void constructByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c160");
void constructWordRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c2f0");
void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void destroyRange(CHBParaNumberInfo *range) __asm__("FUN_0809c4cc");

extern CHBParaNumberInfo fullRange1 __asm__("d_09a6ba18");
extern CHBParaNumberInfo fullRange2 __asm__("d_09a6ba08");
extern CHBParaNumberInfo fullRange3 __asm__("d_09a6b9f8");
extern CHBParaNumberInfo fullRange4 __asm__("d_09a6b9e8");
extern CHBParaNumberInfo fullRange5 __asm__("d_09a6b9d8");
extern CHBParaNumberInfo fullRange6 __asm__("d_09a6b9c8");
extern CHBParaNumberInfo byteRange1 __asm__("d_09a6b9b8");
extern CHBParaNumberInfo byteRange2 __asm__("d_09a6b9a8");
extern CHBParaNumberInfo wordRange1 __asm__("d_09a6b998");
extern const CHBTraceInfo trace __asm__("d_09a6ba28");
extern const char textEmpty[] __asm__("s_093d8788");

void staticInitHBParaNumberInfo(int initialize, int priority) __asm__("FUN_0809c540");

void staticInitHBParaNumberInfo(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructFullRange(&fullRange1, 1);
    if (int now = priority == 0xffff && initialize == 1)
        constructFullRange(&fullRange2, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructFullRange(&fullRange3, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructFullRange(&fullRange4, 4);
    if (int now = priority == 0xffff && initialize == 1)
        constructFullRange(&fullRange5, 5);
    if (int now = priority == 0xffff && initialize == 1)
        constructFullRange(&fullRange6, 6);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange1, 1, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange2, 0, 5);
    if (int now = priority == 0xffff && initialize == 1)
        constructWordRange(&wordRange1, 0, 4095);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&trace, textEmpty);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&trace);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&wordRange1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&fullRange6);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&fullRange5);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&fullRange4);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&fullRange3);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&fullRange2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&fullRange1);
}
