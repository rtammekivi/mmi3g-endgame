/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBParaNumberInfo;

void constructSignedByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c094");
void constructByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c160");
void destroyRange(CHBParaNumberInfo *range) __asm__("FUN_0809c4cc");

extern CHBParaNumberInfo signedByteRange1 __asm__("d_09cd9210");
extern CHBParaNumberInfo signedByteRange2 __asm__("d_09cd9200");
extern CHBParaNumberInfo signedByteRange3 __asm__("d_09cd91f0");
extern CHBParaNumberInfo signedByteRange4 __asm__("d_09cd91e0");
extern CHBParaNumberInfo byteRange1 __asm__("d_09cd91d0");
extern CHBParaNumberInfo byteRange2 __asm__("d_09cd91c0");

void staticInitAmplifierFblockRanges(int initialize, int priority) __asm__("FUN_083760c4");

void staticInitAmplifierFblockRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructSignedByteRange(&signedByteRange1, -12, 12);
    if (int now = priority == 0xffff && initialize == 1)
        constructSignedByteRange(&signedByteRange2, -12, 12);
    if (int now = priority == 0xffff && initialize == 1)
        constructSignedByteRange(&signedByteRange3, -127, 127);
    if (int now = priority == 0xffff && initialize == 1)
        constructSignedByteRange(&signedByteRange4, -13, 13);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange1, 0, 11);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange2, 0, 52);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&signedByteRange4);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&signedByteRange3);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&signedByteRange2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&signedByteRange1);
}
