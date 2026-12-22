/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct STraceInfo;

void initTraceInfo(STraceInfo *trace, const char *name) __asm__("FUN_080795a8");
void destroyTraceInfo(STraceInfo *object) __asm__("FUN_08079644");

extern STraceInfo trace1 __asm__("d_09cddc68");
extern const char s_0952d590[] __asm__("s_0952d590");
extern STraceInfo trace2 __asm__("d_09cddc5c");
extern const char s_0952d5d4[] __asm__("s_0952d5d4");
extern STraceInfo trace3 __asm__("d_09cddc50");
extern const char s_0952d620[] __asm__("s_0952d620");
extern STraceInfo trace4 __asm__("d_09cddc44");
extern const char s_0952d66c[] __asm__("s_0952d66c");
extern STraceInfo trace5 __asm__("d_09cddc38");
extern const char s_0952d6c0[] __asm__("s_0952d6c0");
extern STraceInfo trace6 __asm__("d_09cddc2c");
extern const char s_0952d70c[] __asm__("s_0952d70c");
extern STraceInfo trace7 __asm__("d_09cddc20");
extern const char s_0952d760[] __asm__("s_0952d760");
extern STraceInfo trace8 __asm__("d_09cddc14");
extern const char s_0952d7ac[] __asm__("s_0952d7ac");
extern STraceInfo trace9 __asm__("d_09cddc08");
extern const char s_0952d800[] __asm__("s_0952d800");
extern STraceInfo trace10 __asm__("d_09cddbfc");
extern const char s_0952d840[] __asm__("s_0952d840");
extern STraceInfo trace11 __asm__("d_09cddbf0");
extern const char s_0952d884[] __asm__("s_0952d884");
extern STraceInfo trace12 __asm__("d_09cddbe4");
extern const char s_0952d8c4[] __asm__("s_0952d8c4");
extern STraceInfo trace13 __asm__("d_09cddbd8");
extern const char s_0952d90c[] __asm__("s_0952d90c");
extern STraceInfo trace14 __asm__("d_09cddbcc");
extern const char s_0952d948[] __asm__("s_0952d948");
extern STraceInfo trace15 __asm__("d_09cddbc0");
extern const char s_0952d98c[] __asm__("s_0952d98c");
extern STraceInfo trace16 __asm__("d_09cddbb4");
extern const char s_0952d9cc[] __asm__("s_0952d9cc");
extern STraceInfo trace17 __asm__("d_09cddba8");
extern const char s_0952da10[] __asm__("s_0952da10");
extern STraceInfo trace18 __asm__("d_09cddb9c");
extern const char s_0952da4c[] __asm__("s_0952da4c");
extern STraceInfo trace19 __asm__("d_09cddb90");
extern const char s_0952da90[] __asm__("s_0952da90");
extern STraceInfo trace20 __asm__("d_09cddb84");
extern const char s_0952dad4[] __asm__("s_0952dad4");
extern STraceInfo trace21 __asm__("d_09cddb78");
extern const char s_0952db20[] __asm__("s_0952db20");
extern STraceInfo trace22 __asm__("d_09cddb6c");
extern const char s_0952db60[] __asm__("s_0952db60");
extern STraceInfo trace23 __asm__("d_09cddb60");
extern const char s_0952dba8[] __asm__("s_0952dba8");
extern STraceInfo trace24 __asm__("d_09cddb54");
extern const char s_0952dbe8[] __asm__("s_0952dbe8");
extern STraceInfo trace25 __asm__("d_09cddb48");
extern const char s_0952dc30[] __asm__("s_0952dc30");
extern STraceInfo trace26 __asm__("d_09cddb3c");
extern const char s_0952dc74[] __asm__("s_0952dc74");
extern STraceInfo trace27 __asm__("d_09cddb30");
extern const char s_0952dcc0[] __asm__("s_0952dcc0");
extern STraceInfo trace28 __asm__("d_09cddb24");
extern const char s_0952dd10[] __asm__("s_0952dd10");
extern STraceInfo trace29 __asm__("d_09cddb18");
extern const char s_0952dd5c[] __asm__("s_0952dd5c");

void initializeSMSApiTraces(int initialize, int priority) __asm__("FUN_084a4a64");

void initializeSMSApiTraces(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace1, s_0952d590);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace2, s_0952d5d4);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace3, s_0952d620);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace4, s_0952d66c);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace5, s_0952d6c0);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace6, s_0952d70c);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace7, s_0952d760);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace8, s_0952d7ac);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace9, s_0952d800);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace10, s_0952d840);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace11, s_0952d884);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace12, s_0952d8c4);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace13, s_0952d90c);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace14, s_0952d948);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace15, s_0952d98c);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace16, s_0952d9cc);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace17, s_0952da10);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace18, s_0952da4c);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace19, s_0952da90);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace20, s_0952dad4);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace21, s_0952db20);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace22, s_0952db60);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace23, s_0952dba8);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace24, s_0952dbe8);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace25, s_0952dc30);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace26, s_0952dc74);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace27, s_0952dcc0);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace28, s_0952dd10);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace29, s_0952dd5c);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace29);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace28);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace27);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace26);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace25);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace24);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace23);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace22);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace21);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace20);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace19);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace18);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace17);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace16);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace15);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace14);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace13);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace12);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace11);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace10);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace9);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace8);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace7);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace6);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace5);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace4);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace3);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&trace1);
}
