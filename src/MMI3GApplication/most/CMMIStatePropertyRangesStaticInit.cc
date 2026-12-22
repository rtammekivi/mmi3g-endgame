/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBParaNumberInfo;

void constructByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c160");
void destroyRange(CHBParaNumberInfo *range) __asm__("FUN_0809c4cc");

extern CHBParaNumberInfo mmiStateRange __asm__("d_09d833b8");
extern CHBParaNumberInfo threeStateRange __asm__("d_09d833a8");
extern CHBParaNumberInfo fourStateRange __asm__("d_09d83398");

void initMMIStateRanges(int initialize, int priority) __asm__("FUN_09211128");

void initMMIStateRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&mmiStateRange, 0, 10);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&threeStateRange, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&fourStateRange, 0, 4);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&fourStateRange);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&threeStateRange);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&mmiStateRange);
}
