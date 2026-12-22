/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBParaNumberInfo;

void constructByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c160");
void constructLongRange(CHBParaNumberInfo *range, unsigned min, unsigned max) __asm__("FUN_0809c450");
void destroyRange(CHBParaNumberInfo *range) __asm__("FUN_0809c4cc");

extern CHBParaNumberInfo byteRange1 __asm__("d_09d7d6c8");
extern CHBParaNumberInfo byteRange2 __asm__("d_09d7d6b8");
extern CHBParaNumberInfo byteRange3 __asm__("d_09d7d6a8");
extern CHBParaNumberInfo byteRange4 __asm__("d_09d7d698");
extern CHBParaNumberInfo byteRange5 __asm__("d_09d7d688");
extern CHBParaNumberInfo longRange1 __asm__("d_09d7d678");
extern CHBParaNumberInfo byteRange6 __asm__("d_09d7d668");
extern CHBParaNumberInfo longRange2 __asm__("d_09d7d658");
extern CHBParaNumberInfo longRange3 __asm__("d_09d7d648");
extern CHBParaNumberInfo byteRange7 __asm__("d_09d7d638");
extern CHBParaNumberInfo byteRange8 __asm__("d_09d7d628");
extern CHBParaNumberInfo byteRange9 __asm__("d_09d7d618");
extern CHBParaNumberInfo byteRange10 __asm__("d_09d7d608");
extern CHBParaNumberInfo byteRange11 __asm__("d_09d7d5f8");
extern CHBParaNumberInfo byteRange12 __asm__("d_09d7d5e8");
extern CHBParaNumberInfo byteRange13 __asm__("d_09d7d5d8");
extern CHBParaNumberInfo byteRange14 __asm__("d_09d7d5c8");
extern CHBParaNumberInfo byteRange15 __asm__("d_09d7d5b8");
extern CHBParaNumberInfo byteRange16 __asm__("d_09d7d5a8");
extern CHBParaNumberInfo byteRange17 __asm__("d_09d7d598");
extern CHBParaNumberInfo byteRange18 __asm__("d_09d7d588");

void staticInitTVHI01LogDevRanges(int initialize, int priority) __asm__("FUN_09027294");

void staticInitTVHI01LogDevRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange1, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange2, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange3, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange4, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange5, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructLongRange(&longRange1, 0, -1);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange6, 1, 127);
    if (int now = priority == 0xffff && initialize == 1)
        constructLongRange(&longRange2, 0, -1);
    if (int now = priority == 0xffff && initialize == 1)
        constructLongRange(&longRange3, 0, -1);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange7, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange8, 1, 127);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange9, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange10, 0, 15);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange11, 0, 153);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange12, 0, 6);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange13, 0, 11);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange14, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange15, 1, 127);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange16, 0, 64);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange17, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange18, 0, 1);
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
        destroyRange(&longRange3);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&longRange2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange6);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&longRange1);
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
