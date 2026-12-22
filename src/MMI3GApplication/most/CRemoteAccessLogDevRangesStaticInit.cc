/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBParaNumberInfo;

void constructWordRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c2f0");
void constructByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c160");
void destroyRange(CHBParaNumberInfo *range) __asm__("FUN_0809c4cc");

extern CHBParaNumberInfo wordRange1 __asm__("d_09cf70f8");
extern CHBParaNumberInfo byteRange1 __asm__("d_09cf70e8");
extern CHBParaNumberInfo byteRange2 __asm__("d_09cf70d8");
extern CHBParaNumberInfo byteRange3 __asm__("d_09cf70c8");
extern CHBParaNumberInfo byteRange4 __asm__("d_09cf70b8");
extern CHBParaNumberInfo byteRange5 __asm__("d_09cf70a8");
extern CHBParaNumberInfo byteRange6 __asm__("d_09cf7098");
extern CHBParaNumberInfo byteRange7 __asm__("d_09cf7088");
extern CHBParaNumberInfo byteRange8 __asm__("d_09cf7078");
extern CHBParaNumberInfo byteRange9 __asm__("d_09cf7068");
extern CHBParaNumberInfo byteRange10 __asm__("d_09cf7058");
extern CHBParaNumberInfo byteRange11 __asm__("d_09cf7048");
extern CHBParaNumberInfo byteRange12 __asm__("d_09cf7038");

void staticInitRemoteAccessLogDevRanges(int initialize, int priority) __asm__("FUN_0875d2f0");

void staticInitRemoteAccessLogDevRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructWordRange(&wordRange1, 1, 65535);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange1, 0, 16);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange2, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange3, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange4, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange5, 0, 7);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange6, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange7, 0, 240);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange8, 0, 240);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange9, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange10, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange11, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange12, 0, 2);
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
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&wordRange1);
}
