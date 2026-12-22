/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBParaNumberInfo;

void constructByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c160");
void destroyRange(CHBParaNumberInfo *range) __asm__("FUN_0809c4cc");

extern CHBParaNumberInfo byteRange1 __asm__("d_09d111bc");
extern CHBParaNumberInfo byteRange2 __asm__("d_09d111ac");
extern CHBParaNumberInfo byteRange3 __asm__("d_09d1119c");
extern CHBParaNumberInfo byteRange4 __asm__("d_09d1118c");
extern CHBParaNumberInfo byteRange5 __asm__("d_09d1117c");

void staticInitLogDevProxyBaseRanges(int initialize, int priority) __asm__("FUN_08e44acc");

void staticInitLogDevProxyBaseRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange1, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange2, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange3, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange4, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange5, 0, 3);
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
