/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBParaNumberInfo;

void constructByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c160");
void destroyRange(CHBParaNumberInfo *range) __asm__("FUN_0809c4cc");

extern CHBParaNumberInfo byteRange1 __asm__("d_09d82ee8");
extern CHBParaNumberInfo byteRange2 __asm__("d_09d82ed8");
extern CHBParaNumberInfo byteRange3 __asm__("d_09d82ec8");
extern CHBParaNumberInfo byteRange4 __asm__("d_09d82eb8");
extern CHBParaNumberInfo byteRange5 __asm__("d_09d82ea8");
extern CHBParaNumberInfo byteRange6 __asm__("d_09d82e98");
extern CHBParaNumberInfo byteRange7 __asm__("d_09d82e88");
extern CHBParaNumberInfo byteRange8 __asm__("d_09d82e78");
extern CHBParaNumberInfo byteRange9 __asm__("d_09d82e68");
extern CHBParaNumberInfo byteRange10 __asm__("d_09d82e58");
extern CHBParaNumberInfo byteRange11 __asm__("d_09d82e48");
extern CHBParaNumberInfo byteRange12 __asm__("d_09d82e38");
extern CHBParaNumberInfo byteRange13 __asm__("d_09d82e28");
extern CHBParaNumberInfo byteRange14 __asm__("d_09d82e18");

void staticInitDABTunerLogDevRanges(int initialize, int priority) __asm__("FUN_0920196c");

void staticInitDABTunerLogDevRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange1, 0, 18);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange2, 0, 4);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange3, 0, 8);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange4, 0, 6);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange5, 0, 9);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange6, 0, 7);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange7, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange8, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange9, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange10, 0, 6);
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
