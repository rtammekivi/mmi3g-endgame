/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBParaNumberInfo;

void constructByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c160");
void constructSignedWordRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c224");
void constructSignedByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c094");
void destroyRange(CHBParaNumberInfo *range) __asm__("FUN_0809c4cc");

extern CHBParaNumberInfo byteRange1 __asm__("d_09d7cf38");
extern CHBParaNumberInfo signedWordRange1 __asm__("d_09d7cf28");
extern CHBParaNumberInfo byteRange2 __asm__("d_09d7cf18");
extern CHBParaNumberInfo byteRange3 __asm__("d_09d7cf08");
extern CHBParaNumberInfo byteRange4 __asm__("d_09d7cef8");
extern CHBParaNumberInfo byteRange5 __asm__("d_09d7cee8");
extern CHBParaNumberInfo byteRange6 __asm__("d_09d7ced8");
extern CHBParaNumberInfo byteRange7 __asm__("d_09d7cec8");
extern CHBParaNumberInfo byteRange8 __asm__("d_09d7ceb8");
extern CHBParaNumberInfo byteRange9 __asm__("d_09d7cea8");
extern CHBParaNumberInfo byteRange10 __asm__("d_09d7ce98");
extern CHBParaNumberInfo signedByteRange1 __asm__("d_09d7ce88");

void staticInitBluetoothLogDevRanges(int initialize, int priority) __asm__("FUN_08ffba98");

void staticInitBluetoothLogDevRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange1, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructSignedWordRange(&signedWordRange1, 128, 6044);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange2, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange3, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange4, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange5, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange6, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange7, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange8, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange9, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange10, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructSignedByteRange(&signedByteRange1, -30, 20);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&signedByteRange1);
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
        destroyRange(&signedWordRange1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange1);
}
