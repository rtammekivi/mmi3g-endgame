/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBParaNumberInfo;

void constructWordRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c2f0");
void constructByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c160");
void destroyRange(CHBParaNumberInfo *range) __asm__("FUN_0809c4cc");

extern CHBParaNumberInfo wordRange1 __asm__("d_09cdfca8");
extern CHBParaNumberInfo byteRange1 __asm__("d_09cdfc98");
extern CHBParaNumberInfo wordRange2 __asm__("d_09cdfc88");
extern CHBParaNumberInfo wordRange3 __asm__("d_09cdfc78");
extern CHBParaNumberInfo wordRange4 __asm__("d_09cdfc68");

void staticInitResourcePrioManagerLogDevRanges(int initialize, int priority) __asm__("FUN_0853ede8");

void staticInitResourcePrioManagerLogDevRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructWordRange(&wordRange1, 1, 65535);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange1, 0, 7);
    if (int now = priority == 0xffff && initialize == 1)
        constructWordRange(&wordRange2, 1, 65535);
    if (int now = priority == 0xffff && initialize == 1)
        constructWordRange(&wordRange3, 1, 65535);
    if (int now = priority == 0xffff && initialize == 1)
        constructWordRange(&wordRange4, 1, 65535);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&wordRange4);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&wordRange3);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&wordRange2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&wordRange1);
}
