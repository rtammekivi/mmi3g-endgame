/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBParaNumberInfo;

void constructByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c160");
void constructWordRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c2f0");
void constructSignedLongRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c3a0");
void destroyRange(CHBParaNumberInfo *range) __asm__("FUN_0809c4cc");

extern CHBParaNumberInfo byteRange1 __asm__("d_09cf6e78");
extern CHBParaNumberInfo wordRange1 __asm__("d_09cf6e68");
extern CHBParaNumberInfo signedLongRange1 __asm__("d_09cf6e58");
extern CHBParaNumberInfo byteRange2 __asm__("d_09cf6e48");
extern CHBParaNumberInfo byteRange3 __asm__("d_09cf6e38");
extern CHBParaNumberInfo signedLongRange2 __asm__("d_09cf6e28");
extern CHBParaNumberInfo byteRange4 __asm__("d_09cf6e18");
extern CHBParaNumberInfo byteRange5 __asm__("d_09cf6e08");
extern CHBParaNumberInfo byteRange6 __asm__("d_09cf6df8");
extern CHBParaNumberInfo byteRange7 __asm__("d_09cf6de8");
extern CHBParaNumberInfo byteRange8 __asm__("d_09cf6dd8");
extern CHBParaNumberInfo byteRange9 __asm__("d_09cf6dc8");

void staticInitExternalMediaPlayerLogDevRanges(int initialize, int priority) __asm__("FUN_08751750");

void staticInitExternalMediaPlayerLogDevRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange1, 0, 65);
    if (int now = priority == 0xffff && initialize == 1)
        constructWordRange(&wordRange1, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructSignedLongRange(&signedLongRange1, -2147483647, 2147483647);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange2, 0, 7);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange3, 0, 16);
    if (int now = priority == 0xffff && initialize == 1)
        constructSignedLongRange(&signedLongRange2, -2147483647, 2147483647);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange4, 0, 6);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange5, 0, 12);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange6, 0, 11);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange7, 0, 11);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange8, 0, 11);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange9, 0, 3);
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
        destroyRange(&signedLongRange2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange3);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&signedLongRange1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&wordRange1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange1);
}
