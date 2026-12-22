/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBParaNumberInfo;

void constructByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c160");
void constructWordRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c2f0");
void destroyRange(CHBParaNumberInfo *range) __asm__("FUN_0809c4cc");

extern CHBParaNumberInfo byteRange1 __asm__("d_09d7d098");
extern CHBParaNumberInfo byteRange2 __asm__("d_09d7d088");
extern CHBParaNumberInfo byteRange3 __asm__("d_09d7d078");
extern CHBParaNumberInfo wordRange1 __asm__("d_09d7d068");
extern CHBParaNumberInfo byteRange4 __asm__("d_09d7d058");

void staticInitPhonebookFblockRanges(int initialize, int priority) __asm__("FUN_0900cc58");

void staticInitPhonebookFblockRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange1, 0, 10);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange2, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange3, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructWordRange(&wordRange1, 1, 65535);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange4, 0, 4);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange4);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&wordRange1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange3);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange1);
}
