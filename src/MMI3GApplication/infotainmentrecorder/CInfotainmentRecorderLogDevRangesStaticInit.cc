/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBParaNumberInfo;

void constructByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c160");
void constructWordRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c2f0");
void destroyRange(CHBParaNumberInfo *range) __asm__("FUN_0809c4cc");

extern CHBParaNumberInfo byteRange1 __asm__("d_09cf6f18");
extern CHBParaNumberInfo byteRange2 __asm__("d_09cf6f08");
extern CHBParaNumberInfo byteRange3 __asm__("d_09cf6ef8");
extern CHBParaNumberInfo byteRange4 __asm__("d_09cf6ee8");
extern CHBParaNumberInfo byteRange5 __asm__("d_09cf6ed8");
extern CHBParaNumberInfo byteRange6 __asm__("d_09cf6ec8");
extern CHBParaNumberInfo byteRange7 __asm__("d_09cf6eb8");
extern CHBParaNumberInfo wordRange1 __asm__("d_09cf6ea8");
extern CHBParaNumberInfo byteRange8 __asm__("d_09cf6e98");
extern CHBParaNumberInfo byteRange9 __asm__("d_09cf6e88");

void staticInitInfotainmentRecorderLogDevRanges(int initialize, int priority) __asm__("FUN_08755568");

void staticInitInfotainmentRecorderLogDevRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange1, 1, 31);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange2, 1, 12);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange3, 0, 99);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange4, 1, 31);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange5, 1, 12);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange6, 0, 99);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange7, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructWordRange(&wordRange1, 1, 65535);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange8, 0, 16);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange9, 0, 4);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange9);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange8);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&wordRange1);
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
