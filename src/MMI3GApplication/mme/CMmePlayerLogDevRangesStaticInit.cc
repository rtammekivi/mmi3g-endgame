/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBParaNumberInfo;

void constructByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c160");
void constructWordRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c2f0");
void constructLongRange(CHBParaNumberInfo *range, unsigned min, unsigned max) __asm__("FUN_0809c450");
void destroyRange(CHBParaNumberInfo *range) __asm__("FUN_0809c4cc");

extern CHBParaNumberInfo byteRange1 __asm__("d_09d83138");
extern CHBParaNumberInfo byteRange2 __asm__("d_09d83128");
extern CHBParaNumberInfo byteRange3 __asm__("d_09d83118");
extern CHBParaNumberInfo byteRange4 __asm__("d_09d83108");
extern CHBParaNumberInfo byteRange5 __asm__("d_09d830f8");
extern CHBParaNumberInfo wordRange1 __asm__("d_09d830e8");
extern CHBParaNumberInfo byteRange6 __asm__("d_09d830d8");
extern CHBParaNumberInfo longRange1 __asm__("d_09d830c8");
extern CHBParaNumberInfo byteRange7 __asm__("d_09d830b8");
extern CHBParaNumberInfo byteRange8 __asm__("d_09d830a8");
extern CHBParaNumberInfo byteRange9 __asm__("d_09d83098");
extern CHBParaNumberInfo byteRange10 __asm__("d_09d83088");
extern CHBParaNumberInfo byteRange11 __asm__("d_09d83078");
extern CHBParaNumberInfo byteRange12 __asm__("d_09d83068");
extern CHBParaNumberInfo byteRange13 __asm__("d_09d83058");
extern CHBParaNumberInfo byteRange14 __asm__("d_09d83048");
extern CHBParaNumberInfo byteRange15 __asm__("d_09d83038");

void staticInitMmePlayerLogDevRanges(int initialize, int priority) __asm__("FUN_092080d0");

void staticInitMmePlayerLogDevRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange1, 0, 97);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange2, 1, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange3, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange4, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange5, 0, 0);
    if (int now = priority == 0xffff && initialize == 1)
        constructWordRange(&wordRange1, 0, 65491);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange6, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructLongRange(&longRange1, 1, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange7, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange8, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange9, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange10, 1, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange11, 0, 240);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange12, 1, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange13, 0, 240);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange14, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange15, 0, 255);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange15);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange14);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange13);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange12);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange11);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange10);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange9);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange8);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange7);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&longRange1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange6);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&wordRange1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange5);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange4);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange3);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange1);
}
