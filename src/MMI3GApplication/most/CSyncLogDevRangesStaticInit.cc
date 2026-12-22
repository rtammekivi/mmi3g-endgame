/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBParaNumberInfo;

void constructByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c160");
void destroyRange(CHBParaNumberInfo *range) __asm__("FUN_0809c4cc");

extern CHBParaNumberInfo byteRange1 __asm__("d_09d7d9f4");
extern CHBParaNumberInfo byteRange2 __asm__("d_09d7d9e4");
extern CHBParaNumberInfo byteRange3 __asm__("d_09d7d9d4");
extern CHBParaNumberInfo byteRange4 __asm__("d_09d7d9c4");
extern CHBParaNumberInfo byteRange5 __asm__("d_09d7d9b4");
extern CHBParaNumberInfo byteRange6 __asm__("d_09d7d9a4");
extern CHBParaNumberInfo byteRange7 __asm__("d_09d7d994");
extern CHBParaNumberInfo byteRange8 __asm__("d_09d7d984");

void staticInitSyncLogDevRanges(int initialize, int priority) __asm__("FUN_0904149c");

void staticInitSyncLogDevRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange1, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange2, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange3, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange4, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange5, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange6, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange7, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange8, 0, 3);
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
