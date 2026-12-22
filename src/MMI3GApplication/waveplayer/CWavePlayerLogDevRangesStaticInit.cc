/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBParaNumberInfo;

void constructByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c160");
void constructWordRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c2f0");
void destroyRange(CHBParaNumberInfo *range) __asm__("FUN_0809c4cc");

extern CHBParaNumberInfo byteRange1 __asm__("d_09ce0070");
extern CHBParaNumberInfo byteRange2 __asm__("d_09ce0060");
extern CHBParaNumberInfo byteRange3 __asm__("d_09ce0050");
extern CHBParaNumberInfo byteRange4 __asm__("d_09ce0040");
extern CHBParaNumberInfo byteRange5 __asm__("d_09ce0030");
extern CHBParaNumberInfo byteRange6 __asm__("d_09ce0020");
extern CHBParaNumberInfo byteRange7 __asm__("d_09ce0010");
extern CHBParaNumberInfo byteRange8 __asm__("d_09ce0000");
extern CHBParaNumberInfo wordRange1 __asm__("d_09cdfff0");
extern CHBParaNumberInfo byteRange9 __asm__("d_09cdffe0");
extern CHBParaNumberInfo byteRange10 __asm__("d_09cdffd0");

void staticInitWavePlayerLogDevRanges(int initialize, int priority) __asm__("FUN_08552be4");

void staticInitWavePlayerLogDevRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange1, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange2, 0, 67);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange3, 0, 8);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange4, 0, 67);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange5, 0, 5);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange6, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange7, 0, 0);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange8, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructWordRange(&wordRange1, 0, 22050);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange9, 0, 67);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange10, 0, 9);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange10);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange9);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&wordRange1);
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
