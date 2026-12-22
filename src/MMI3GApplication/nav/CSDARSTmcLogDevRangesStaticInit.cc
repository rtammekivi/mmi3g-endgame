/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBParaNumberInfo;

void constructByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c160");
void destroyRange(CHBParaNumberInfo *range) __asm__("FUN_0809c4cc");

extern CHBParaNumberInfo byteRange1 __asm__("d_09a76e00");
extern CHBParaNumberInfo byteRange2 __asm__("d_09a76df0");
extern CHBParaNumberInfo byteRange3 __asm__("d_09a76de0");
extern CHBParaNumberInfo byteRange4 __asm__("d_09a76dd0");
extern CHBParaNumberInfo byteRange5 __asm__("d_09a76dc0");
extern CHBParaNumberInfo byteRange6 __asm__("d_09a76db0");
extern CHBParaNumberInfo byteRange7 __asm__("d_09a76da0");
extern CHBParaNumberInfo byteRange8 __asm__("d_09a76d90");
extern CHBParaNumberInfo byteRange9 __asm__("d_09a76d80");
extern CHBParaNumberInfo byteRange10 __asm__("d_09a76d70");
extern CHBParaNumberInfo byteRange11 __asm__("d_09a76d60");
extern CHBParaNumberInfo byteRange12 __asm__("d_09a76d50");
extern CHBParaNumberInfo byteRange13 __asm__("d_09a76d40");
extern CHBParaNumberInfo byteRange14 __asm__("d_09a76d30");

void staticInitSDARSTmcLogDevRanges(int initialize, int priority) __asm__("FUN_081fb37c");

void staticInitSDARSTmcLogDevRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange1, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange2, 0, 15);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange3, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange4, 0, 4);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange5, 0, 4);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange6, 0, 4);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange7, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange8, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange9, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange10, 0, 100);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange11, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange12, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange13, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange14, 0, 4);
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
        destroyRange(&byteRange1);
}
