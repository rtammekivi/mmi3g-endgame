/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBParaNumberInfo;

void constructWordRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c2f0");
void constructByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c160");
void destroyRange(CHBParaNumberInfo *range) __asm__("FUN_0809c4cc");

extern CHBParaNumberInfo property200WordRange __asm__("d_09d83494");
extern CHBParaNumberInfo property200ByteRange __asm__("d_09d83484");
extern CHBParaNumberInfo unusedRange __asm__("d_09d83474");
extern CHBParaNumberInfo property461Range __asm__("d_09d83464");
extern CHBParaNumberInfo property461ModeRange __asm__("d_09d83454");
extern CHBParaNumberInfo property462Range __asm__("d_09d83444");
extern CHBParaNumberInfo property462FlagRange __asm__("d_09d83434");
extern CHBParaNumberInfo property465Range __asm__("d_09d83424");
extern CHBParaNumberInfo property466Range __asm__("d_09d83414");
extern CHBParaNumberInfo property466ByteRange __asm__("d_09d83404");
extern CHBParaNumberInfo propertyF20Range __asm__("d_09d833f4");
extern CHBParaNumberInfo propertyF30Range __asm__("d_09d833e4");
extern CHBParaNumberInfo propertyF50Range __asm__("d_09d833d4");

void initRemotePropertyRanges(int initialize, int priority) __asm__("FUN_0921746c");

void initRemotePropertyRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructWordRange(&property200WordRange, 1, 65535);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&property200ByteRange, 0, 16);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&unusedRange, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&property461Range, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&property461ModeRange, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&property462Range, 0, 7);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&property462FlagRange, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&property465Range, 0, 240);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&property466Range, 0, 240);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&property466ByteRange, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&propertyF20Range, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&propertyF30Range, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&propertyF50Range, 0, 2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&propertyF50Range);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&propertyF30Range);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&propertyF20Range);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&property466ByteRange);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&property466Range);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&property465Range);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&property462FlagRange);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&property462Range);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&property461ModeRange);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&property461Range);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&unusedRange);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&property200ByteRange);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&property200WordRange);
}
