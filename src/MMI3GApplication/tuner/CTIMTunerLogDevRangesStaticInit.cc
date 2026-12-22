/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBParaNumberInfo;

void constructByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c160");
void constructWordRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c2f0");
void destroyRange(CHBParaNumberInfo *range) __asm__("FUN_0809c4cc");

extern CHBParaNumberInfo byteRange1 __asm__("d_09d83378");
extern CHBParaNumberInfo wordRange1 __asm__("d_09d83368");
extern CHBParaNumberInfo byteRange2 __asm__("d_09d83358");
extern CHBParaNumberInfo byteRange3 __asm__("d_09d83348");
extern CHBParaNumberInfo byteRange4 __asm__("d_09d83338");
extern CHBParaNumberInfo byteRange5 __asm__("d_09d83328");
extern CHBParaNumberInfo byteRange6 __asm__("d_09d83318");
extern CHBParaNumberInfo byteRange7 __asm__("d_09d83308");
extern CHBParaNumberInfo byteRange8 __asm__("d_09d832f8");
extern CHBParaNumberInfo byteRange9 __asm__("d_09d832e8");
extern CHBParaNumberInfo byteRange10 __asm__("d_09d832d8");
extern CHBParaNumberInfo byteRange11 __asm__("d_09d832c8");
extern CHBParaNumberInfo byteRange12 __asm__("d_09d832b8");
extern CHBParaNumberInfo byteRange13 __asm__("d_09d832a8");
extern CHBParaNumberInfo byteRange14 __asm__("d_09d83298");
extern CHBParaNumberInfo byteRange15 __asm__("d_09d83288");
extern CHBParaNumberInfo byteRange16 __asm__("d_09d83278");
extern CHBParaNumberInfo byteRange17 __asm__("d_09d83268");

void staticInitTIMTunerLogDevRanges(int initialize, int priority) __asm__("FUN_0920e82c");

void staticInitTIMTunerLogDevRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange1, 0, 6);
    if (int now = priority == 0xffff && initialize == 1)
        constructWordRange(&wordRange1, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange2, 0, 59);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange3, 0, 23);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange4, 0, 31);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange5, 0, 12);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange6, 0, 5);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange7, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange8, 0, 59);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange9, 0, 23);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange10, 1, 31);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange11, 1, 12);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange12, 0, 59);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange13, 0, 23);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange14, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange15, 0, 100);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange16, 0, 9);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange17, 0, 11);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange17);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange16);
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
        destroyRange(&byteRange6);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange5);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange4);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange3);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&wordRange1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange1);
}
