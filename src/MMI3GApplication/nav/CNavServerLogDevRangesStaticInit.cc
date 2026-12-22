/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBParaNumberInfo;

void constructByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c160");
void constructSignedByteRange(CHBParaNumberInfo *range, int min, int max) __asm__("FUN_0809c094");
void destroyRange(CHBParaNumberInfo *range) __asm__("FUN_0809c4cc");

extern CHBParaNumberInfo byteRange1 __asm__("d_09a75d8c");
extern CHBParaNumberInfo byteRange2 __asm__("d_09a75d7c");
extern CHBParaNumberInfo byteRange3 __asm__("d_09a75d6c");
extern CHBParaNumberInfo byteRange4 __asm__("d_09a75d5c");
extern CHBParaNumberInfo byteRange5 __asm__("d_09a75d4c");
extern CHBParaNumberInfo byteRange6 __asm__("d_09a75d3c");
extern CHBParaNumberInfo byteRange7 __asm__("d_09a75d2c");
extern CHBParaNumberInfo byteRange8 __asm__("d_09a75d1c");
extern CHBParaNumberInfo byteRange9 __asm__("d_09a75d0c");
extern CHBParaNumberInfo byteRange10 __asm__("d_09a75cfc");
extern CHBParaNumberInfo signedByteRange1 __asm__("d_09a75cec");
extern CHBParaNumberInfo signedByteRange2 __asm__("d_09a75cdc");
extern CHBParaNumberInfo byteRange11 __asm__("d_09a75ccc");
extern CHBParaNumberInfo byteRange12 __asm__("d_09a75cbc");
extern CHBParaNumberInfo byteRange13 __asm__("d_09a75cac");
extern CHBParaNumberInfo byteRange14 __asm__("d_09a75c9c");
extern CHBParaNumberInfo byteRange15 __asm__("d_09a75c8c");
extern CHBParaNumberInfo byteRange16 __asm__("d_09a75c7c");
extern CHBParaNumberInfo byteRange17 __asm__("d_09a75c6c");
extern CHBParaNumberInfo byteRange18 __asm__("d_09a75c5c");
extern CHBParaNumberInfo byteRange19 __asm__("d_09a75c4c");
extern CHBParaNumberInfo byteRange20 __asm__("d_09a75c3c");
extern CHBParaNumberInfo byteRange21 __asm__("d_09a75c2c");
extern CHBParaNumberInfo byteRange22 __asm__("d_09a75c1c");
extern CHBParaNumberInfo byteRange23 __asm__("d_09a75c0c");
extern CHBParaNumberInfo byteRange24 __asm__("d_09a75bfc");
extern CHBParaNumberInfo byteRange25 __asm__("d_09a75bec");
extern CHBParaNumberInfo byteRange26 __asm__("d_09a75bdc");
extern CHBParaNumberInfo byteRange27 __asm__("d_09a75bcc");
extern CHBParaNumberInfo byteRange28 __asm__("d_09a75bbc");
extern CHBParaNumberInfo byteRange29 __asm__("d_09a75bac");
extern CHBParaNumberInfo byteRange30 __asm__("d_09a75b9c");
extern CHBParaNumberInfo byteRange31 __asm__("d_09a75b8c");
extern CHBParaNumberInfo byteRange32 __asm__("d_09a75b7c");
extern CHBParaNumberInfo byteRange33 __asm__("d_09a75b6c");
extern CHBParaNumberInfo byteRange34 __asm__("d_09a75b5c");
extern CHBParaNumberInfo byteRange35 __asm__("d_09a75b4c");
extern CHBParaNumberInfo byteRange36 __asm__("d_09a75b3c");
extern CHBParaNumberInfo byteRange37 __asm__("d_09a75b2c");
extern CHBParaNumberInfo byteRange38 __asm__("d_09a75b1c");
extern CHBParaNumberInfo byteRange39 __asm__("d_09a75b0c");
extern CHBParaNumberInfo byteRange40 __asm__("d_09a75afc");
extern CHBParaNumberInfo byteRange41 __asm__("d_09a75aec");
extern CHBParaNumberInfo byteRange42 __asm__("d_09a75adc");
extern CHBParaNumberInfo byteRange43 __asm__("d_09a75acc");
extern CHBParaNumberInfo byteRange44 __asm__("d_09a75abc");
extern CHBParaNumberInfo byteRange45 __asm__("d_09a75aac");
extern CHBParaNumberInfo byteRange46 __asm__("d_09a75a9c");
extern CHBParaNumberInfo byteRange47 __asm__("d_09a75a8c");
extern CHBParaNumberInfo byteRange48 __asm__("d_09a75a7c");
extern CHBParaNumberInfo byteRange49 __asm__("d_09a75a6c");
extern CHBParaNumberInfo byteRange50 __asm__("d_09a75a5c");
extern CHBParaNumberInfo byteRange51 __asm__("d_09a75a4c");

void staticInitNavServerLogDevRanges(int initialize, int priority) __asm__("FUN_081af9a0");

void staticInitNavServerLogDevRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange1, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange2, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange3, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange4, 0, 64);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange5, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange6, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange7, 1, 12);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange8, 1, 31);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange9, 0, 23);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange10, 0, 59);
    if (int now = priority == 0xffff && initialize == 1)
        constructSignedByteRange(&signedByteRange1, -12, 12);
    if (int now = priority == 0xffff && initialize == 1)
        constructSignedByteRange(&signedByteRange2, -59, 59);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange11, 10, 80);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange12, 1, 12);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange13, 1, 31);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange14, 0, 23);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange15, 0, 59);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange16, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange17, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange18, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange19, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange20, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange21, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange22, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange23, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange24, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange25, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange26, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange27, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange28, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange29, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange30, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange31, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange32, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange33, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange34, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange35, 0, 100);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange36, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange37, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange38, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange39, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange40, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange41, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange42, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange43, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange44, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange45, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange46, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange47, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange48, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange49, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange50, 0, 255);
    if (int now = priority == 0xffff && initialize == 1)
        constructByteRange(&byteRange51, 0, 2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange51);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange50);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange49);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange48);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange47);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange46);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange45);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange44);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange43);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange42);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange41);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange40);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange39);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange38);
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
        destroyRange(&byteRange31);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange30);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange29);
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
        destroyRange(&byteRange19);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange18);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&byteRange17);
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
        destroyRange(&signedByteRange2);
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
        destroyRange(&byteRange1);
}
