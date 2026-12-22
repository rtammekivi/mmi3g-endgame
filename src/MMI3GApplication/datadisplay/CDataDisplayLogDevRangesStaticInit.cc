/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBParaNumberInfo;

void constructByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c160");
void destroyRange(CHBParaNumberInfo *range) __asm__("FUN_0809c4cc");

extern CHBParaNumberInfo byteRange1 __asm__("d_09d83028");
extern CHBParaNumberInfo byteRange2 __asm__("d_09d83018");
extern CHBParaNumberInfo byteRange3 __asm__("d_09d83008");
extern CHBParaNumberInfo byteRange4 __asm__("d_09d82ff8");
extern CHBParaNumberInfo byteRange5 __asm__("d_09d82fe8");
extern CHBParaNumberInfo byteRange6 __asm__("d_09d82fd8");
extern CHBParaNumberInfo byteRange7 __asm__("d_09d82fc8");
extern CHBParaNumberInfo byteRange8 __asm__("d_09d82fb8");
extern CHBParaNumberInfo byteRange9 __asm__("d_09d82fa8");
extern CHBParaNumberInfo byteRange10 __asm__("d_09d82f98");
extern CHBParaNumberInfo byteRange11 __asm__("d_09d82f88");
extern CHBParaNumberInfo byteRange12 __asm__("d_09d82f78");
extern CHBParaNumberInfo byteRange13 __asm__("d_09d82f68");
extern CHBParaNumberInfo byteRange14 __asm__("d_09d82f58");
extern CHBParaNumberInfo byteRange15 __asm__("d_09d82f48");
extern CHBParaNumberInfo byteRange16 __asm__("d_09d82f38");
extern CHBParaNumberInfo byteRange17 __asm__("d_09d82f28");
extern CHBParaNumberInfo byteRange18 __asm__("d_09d82f18");
extern CHBParaNumberInfo byteRange19 __asm__("d_09d82f08");
extern CHBParaNumberInfo byteRange20 __asm__("d_09d82ef8");

void staticInitDataDisplayLogDevRanges(int initialize, int priority) __asm__("FUN_09204428");

void staticInitDataDisplayLogDevRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange1, 0, 100);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange2, 0, 4);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange3, 0, 4);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange4, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange5, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange6, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange7, 0, 24);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange8, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange9, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange10, 0, 5);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange11, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange12, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange13, 2, 18);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange14, 1, 17);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange15, 0, 6);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange16, 0, 4);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange17, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange18, 1, 17);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange19, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange20, 0, 3);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange20);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange19);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange18);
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
        destroyRange(&byteRange1);
}
