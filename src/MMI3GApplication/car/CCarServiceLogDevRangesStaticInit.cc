/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBParaNumberInfo;

void constructByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c160");
void destroyRange(CHBParaNumberInfo *range) __asm__("FUN_0809c4cc");

extern CHBParaNumberInfo byteRange1 __asm__("d_09d82e08");
extern CHBParaNumberInfo byteRange2 __asm__("d_09d82df8");
extern CHBParaNumberInfo byteRange3 __asm__("d_09d82de8");
extern CHBParaNumberInfo byteRange4 __asm__("d_09d82dd8");
extern CHBParaNumberInfo byteRange5 __asm__("d_09d82dc8");
extern CHBParaNumberInfo byteRange6 __asm__("d_09d82db8");
extern CHBParaNumberInfo byteRange7 __asm__("d_09d82da8");
extern CHBParaNumberInfo byteRange8 __asm__("d_09d82d98");
extern CHBParaNumberInfo byteRange9 __asm__("d_09d82d88");
extern CHBParaNumberInfo byteRange10 __asm__("d_09d82d78");
extern CHBParaNumberInfo byteRange11 __asm__("d_09d82d68");
extern CHBParaNumberInfo byteRange12 __asm__("d_09d82d58");
extern CHBParaNumberInfo byteRange13 __asm__("d_09d82d48");
extern CHBParaNumberInfo byteRange14 __asm__("d_09d82d38");
extern CHBParaNumberInfo byteRange15 __asm__("d_09d82d28");
extern CHBParaNumberInfo byteRange16 __asm__("d_09d82d18");
extern CHBParaNumberInfo byteRange17 __asm__("d_09d82d08");
extern CHBParaNumberInfo byteRange18 __asm__("d_09d82cf8");
extern CHBParaNumberInfo byteRange19 __asm__("d_09d82ce8");

void staticInitCarServiceLogDevRanges(int initialize, int priority) __asm__("FUN_091f7e58");

void staticInitCarServiceLogDevRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange1, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange2, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange3, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange4, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange5, 0, 7);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange6, 0, 4);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange7, 0, 100);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange8, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange9, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange10, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange11, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange12, 0, 100);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange13, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange14, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange15, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange16, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange17, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange18, 0, 15);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange19, 0, 31);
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
