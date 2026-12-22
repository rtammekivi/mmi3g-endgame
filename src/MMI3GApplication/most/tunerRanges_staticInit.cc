/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct SMostByteRange;
struct SMostWordRange;

void initRange(SMostByteRange *range, int min, int max) __asm__("FUN_0809c160");
void initRange(SMostWordRange *range, int min, int max) __asm__("FUN_0809c2f0");
void destroyRange(void *range) __asm__("FUN_0809c4cc");

extern SMostByteRange sByteRange1 __asm__("d_09cdeef0");
extern SMostByteRange sByteRange2 __asm__("d_09cdeee0");
extern SMostByteRange sByteRange3 __asm__("d_09cdeed0");
extern SMostByteRange sByteRange4 __asm__("d_09cdeec0");
extern SMostWordRange sWordRange1 __asm__("d_09cdeeb0");
extern SMostByteRange sByteRange5 __asm__("d_09cdeea0");
extern SMostByteRange sByteRange6 __asm__("d_09cdee90");
extern SMostByteRange sByteRange7 __asm__("d_09cdee80");
extern SMostByteRange sByteRange8 __asm__("d_09cdee70");
extern SMostByteRange sByteRange9 __asm__("d_09cdee60");
extern SMostByteRange sByteRange10 __asm__("d_09cdee50");
extern SMostByteRange sByteRange11 __asm__("d_09cdee40");
extern SMostByteRange sByteRange12 __asm__("d_09cdee30");
extern SMostByteRange sByteRange13 __asm__("d_09cdee20");
extern SMostByteRange sByteRange14 __asm__("d_09cdee10");
extern SMostByteRange sByteRange15 __asm__("d_09cdee00");
extern SMostByteRange sByteRange16 __asm__("d_09cdedf0");
extern SMostByteRange sByteRange17 __asm__("d_09cdede0");
extern SMostByteRange sByteRange18 __asm__("d_09cdedd0");
extern SMostByteRange sByteRange19 __asm__("d_09cdedc0");
extern SMostByteRange sByteRange20 __asm__("d_09cdedb0");
extern SMostByteRange sByteRange21 __asm__("d_09cdeda0");
extern SMostByteRange sByteRange22 __asm__("d_09cded90");
extern SMostByteRange sByteRange23 __asm__("d_09cded80");
extern SMostByteRange sByteRange24 __asm__("d_09cded70");
extern SMostWordRange sWordRange2 __asm__("d_09cded60");
extern SMostByteRange sByteRange25 __asm__("d_09cded50");
extern SMostByteRange sByteRange26 __asm__("d_09cded40");
extern SMostByteRange sByteRange27 __asm__("d_09cded30");
extern SMostByteRange sByteRange28 __asm__("d_09cded20");
extern SMostByteRange sByteRange29 __asm__("d_09cded10");
extern SMostByteRange sByteRange30 __asm__("d_09cded00");
extern SMostByteRange sByteRange31 __asm__("d_09cdecf0");
extern SMostByteRange sByteRange32 __asm__("d_09cdece0");
extern SMostByteRange sByteRange33 __asm__("d_09cdecd0");
extern SMostByteRange sByteRange34 __asm__("d_09cdecc0");
extern SMostByteRange sByteRange35 __asm__("d_09cdecb0");
extern SMostByteRange sByteRange36 __asm__("d_09cdeca0");
extern SMostByteRange sByteRange37 __asm__("d_09cdec90");
extern SMostByteRange sByteRange38 __asm__("d_09cdec80");
extern SMostByteRange sByteRange39 __asm__("d_09cdec70");
extern SMostByteRange sByteRange40 __asm__("d_09cdec60");
extern SMostByteRange sByteRange41 __asm__("d_09cdec50");
extern SMostByteRange sByteRange42 __asm__("d_09cdec40");
extern SMostByteRange sByteRange43 __asm__("d_09cdec30");
extern SMostByteRange sByteRange44 __asm__("d_09cdec20");
extern SMostByteRange sByteRange45 __asm__("d_09cdec10");
extern SMostByteRange sByteRange46 __asm__("d_09cdec00");
extern SMostWordRange sWordRange3 __asm__("d_09cdebf0");
extern SMostByteRange sByteRange47 __asm__("d_09cdebe0");
extern SMostByteRange sByteRange48 __asm__("d_09cdebd0");
extern SMostByteRange sByteRange49 __asm__("d_09cdebc0");
extern SMostByteRange sByteRange50 __asm__("d_09cdebb0");
extern SMostByteRange sByteRange51 __asm__("d_09cdeba0");
extern SMostByteRange sByteRange52 __asm__("d_09cdeb90");
extern SMostByteRange sByteRange53 __asm__("d_09cdeb80");
extern SMostByteRange sByteRange54 __asm__("d_09cdeb70");
extern SMostByteRange sByteRange55 __asm__("d_09cdeb60");
extern SMostByteRange sByteRange56 __asm__("d_09cdeb50");
extern SMostByteRange sByteRange57 __asm__("d_09cdeb40");

void initializeTunerRanges(int initialize, int priority) __asm__("FUN_084f437c");

void initializeTunerRanges(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange1, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange2, 0, 4);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange3, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange4, 0, 6);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sWordRange1, 0, 7);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange5, 0, 5);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange6, 0, 31);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange7, 0, 35);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange8, 0, 4);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange9, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange10, 0, 5);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange11, 0, 31);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange12, 0, 11);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange13, 0, 11);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange14, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange15, 0, 5);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange16, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange17, 0, 5);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange18, 0, 31);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange19, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange20, 0, 128);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange21, 0, 205);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange22, 0, 15);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange23, 0, 88);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange24, 0, 205);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sWordRange2, 0, 9);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange25, 0, 8);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange26, 0, 7);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange27, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange28, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange29, 1, 8);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange30, 0, 7);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange31, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange32, 0, 5);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange33, 0, 31);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange34, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange35, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange36, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange37, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange38, 0, 7);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange39, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange40, 0, 3);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange41, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange42, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange43, 0, 5);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange44, 0, 4);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange45, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange46, 0, 9);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sWordRange3, 0, 9);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange47, 0, 5);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange48, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange49, 0, 7);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange50, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange51, 0, 35);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange52, 0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange53, 0, 5);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange54, 0, 31);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange55, 0, 2);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange56, 0, 0);
    if (int now = priority == 0xffff && initialize == 1)
        initRange(&sByteRange57, 0, 7);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange57);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange56);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange55);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange54);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange53);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange52);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange51);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange50);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange49);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange48);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange47);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sWordRange3);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange46);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange45);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange44);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange43);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange42);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange41);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange40);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange39);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange38);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange37);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange36);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange35);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange34);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange33);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange32);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange31);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange30);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange29);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange28);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange27);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange26);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange25);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sWordRange2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange24);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange23);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange22);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange21);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange20);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange19);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange18);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange17);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange16);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange15);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange14);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange13);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange12);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange11);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange10);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange9);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange8);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange7);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange6);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange5);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sWordRange1);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange4);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange3);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRange(&sByteRange1);
}
