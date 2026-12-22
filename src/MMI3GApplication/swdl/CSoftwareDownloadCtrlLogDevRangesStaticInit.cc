/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBParaNumberInfo;

void constructByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c160");
void constructLongRange(CHBParaNumberInfo *range, unsigned min, unsigned max) __asm__("FUN_0809c450");
void constructWordRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c2f0");
void constructSignedLongRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c3a0");
void constructSignedByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c094");
void destroyRange(CHBParaNumberInfo *range) __asm__("FUN_0809c4cc");

extern CHBParaNumberInfo byteRange1 __asm__("d_09cf73b8");
extern CHBParaNumberInfo byteRange2 __asm__("d_09cf73a8");
extern CHBParaNumberInfo byteRange3 __asm__("d_09cf7398");
extern CHBParaNumberInfo byteRange4 __asm__("d_09cf7388");
extern CHBParaNumberInfo byteRange5 __asm__("d_09cf7378");
extern CHBParaNumberInfo byteRange6 __asm__("d_09cf7368");
extern CHBParaNumberInfo byteRange7 __asm__("d_09cf7358");
extern CHBParaNumberInfo longRange1 __asm__("d_09cf7348");
extern CHBParaNumberInfo byteRange8 __asm__("d_09cf7338");
extern CHBParaNumberInfo byteRange9 __asm__("d_09cf7328");
extern CHBParaNumberInfo byteRange10 __asm__("d_09cf7318");
extern CHBParaNumberInfo byteRange11 __asm__("d_09cf7308");
extern CHBParaNumberInfo byteRange12 __asm__("d_09cf72f8");
extern CHBParaNumberInfo byteRange13 __asm__("d_09cf72e8");
extern CHBParaNumberInfo byteRange14 __asm__("d_09cf72d8");
extern CHBParaNumberInfo byteRange15 __asm__("d_09cf72c8");
extern CHBParaNumberInfo byteRange16 __asm__("d_09cf72b8");
extern CHBParaNumberInfo wordRange1 __asm__("d_09cf72a8");
extern CHBParaNumberInfo byteRange17 __asm__("d_09cf7298");
extern CHBParaNumberInfo signedLongRange1 __asm__("d_09cf7288");
extern CHBParaNumberInfo byteRange18 __asm__("d_09cf7278");
extern CHBParaNumberInfo byteRange19 __asm__("d_09cf7268");
extern CHBParaNumberInfo signedLongRange2 __asm__("d_09cf7258");
extern CHBParaNumberInfo byteRange20 __asm__("d_09cf7248");
extern CHBParaNumberInfo byteRange21 __asm__("d_09cf7238");
extern CHBParaNumberInfo byteRange22 __asm__("d_09cf7228");
extern CHBParaNumberInfo byteRange23 __asm__("d_09cf7218");
extern CHBParaNumberInfo byteRange24 __asm__("d_09cf7208");
extern CHBParaNumberInfo byteRange25 __asm__("d_09cf71f8");
extern CHBParaNumberInfo byteRange26 __asm__("d_09cf71e8");
extern CHBParaNumberInfo byteRange27 __asm__("d_09cf71d8");
extern CHBParaNumberInfo byteRange28 __asm__("d_09cf71c8");
extern CHBParaNumberInfo signedLongRange3 __asm__("d_09cf71b8");
extern CHBParaNumberInfo byteRange29 __asm__("d_09cf71a8");
extern CHBParaNumberInfo byteRange30 __asm__("d_09cf7198");
extern CHBParaNumberInfo byteRange31 __asm__("d_09cf7188");
extern CHBParaNumberInfo signedLongRange4 __asm__("d_09cf7178");
extern CHBParaNumberInfo signedByteRange1 __asm__("d_09cf7168");
extern CHBParaNumberInfo byteRange32 __asm__("d_09cf7158");
extern CHBParaNumberInfo byteRange33 __asm__("d_09cf7148");
extern CHBParaNumberInfo byteRange34 __asm__("d_09cf7138");
extern CHBParaNumberInfo byteRange35 __asm__("d_09cf7128");
extern CHBParaNumberInfo byteRange36 __asm__("d_09cf7118");
extern CHBParaNumberInfo byteRange37 __asm__("d_09cf7108");

void staticInitSoftwareDownloadCtrlLogDevRanges(int initialize, int priority) __asm__("FUN_08761a80");

void staticInitSoftwareDownloadCtrlLogDevRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange1, 0, 67);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange2, 0, 67);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange3, 0, 64);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange4, 0, 67);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange5, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange6, 0, 64);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange7, 0, 6);
    if (int now = priority == 0xffff && initialize == 1)
        constructLongRange(&longRange1, 0, -1);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange8, 0, 67);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange9, 0, 194);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange10, 0, 64);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange11, 0, 67);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange12, 0, 8);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange13, 0, 64);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange14, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange15, 0, 67);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange16, 0, 64);
    if (int now = priority == 0xffff && initialize == 1)
        constructWordRange(&wordRange1, 0, 300);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange17, 0, 67);
    if (int now = priority == 0xffff && initialize == 1)
        constructSignedLongRange(&signedLongRange1, 0, 2147483647);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange18, 0, 64);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange19, 0, 67);
    if (int now = priority == 0xffff && initialize == 1)
        constructSignedLongRange(&signedLongRange2, 0, 2147483647);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange20, 0, 64);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange21, 0, 67);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange22, 0, 64);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange23, 0, 67);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange24, 0, 64);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange25, 0, 67);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange26, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange27, 0, 67);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange28, 0, 64);
    if (int now = priority == 0xffff && initialize == 1)
        constructSignedLongRange(&signedLongRange3, 0, 2147483647);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange29, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange30, 0, 67);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange31, 0, 64);
    if (int now = priority == 0xffff && initialize == 1)
        constructSignedLongRange(&signedLongRange4, 0, 2147483647);
    if (int now = priority == 0xffff && initialize == 1)
        constructSignedByteRange(&signedByteRange1, -1, 100);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange32, 0, 67);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange33, 0, 64);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange34, 0, 67);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange35, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange36, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange37, 0, 64);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange37);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange36);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange35);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange34);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange33);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange32);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&signedByteRange1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&signedLongRange4);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange31);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange30);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange29);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&signedLongRange3);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange28);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange27);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange26);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange25);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange24);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange23);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange22);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange21);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange20);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&signedLongRange2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange19);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange18);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&signedLongRange1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange17);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&wordRange1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange16);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange15);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange14);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange13);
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
        destroyRange(&longRange1);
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
