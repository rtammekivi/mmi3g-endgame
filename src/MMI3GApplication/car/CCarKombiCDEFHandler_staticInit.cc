/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct STraceInfo;

void initTraceInfo(STraceInfo *trace, const char *name) __asm__("FUN_080795a8");
void destroyTraceInfo(STraceInfo *object) __asm__("FUN_08079644");

extern STraceInfo trace1 __asm__("d_09cfe590");
extern const char s_09672fd4[] __asm__("s_09672fd4");
extern STraceInfo trace2 __asm__("d_09cfe584");
extern const char s_09673020[] __asm__("s_09673020");
extern STraceInfo trace3 __asm__("d_09cfe578");
extern const char s_09673074[] __asm__("s_09673074");
extern STraceInfo trace4 __asm__("d_09cfe56c");
extern const char s_096730c4[] __asm__("s_096730c4");
extern STraceInfo trace5 __asm__("d_09cfe560");
extern const char s_09673114[] __asm__("s_09673114");
extern STraceInfo trace6 __asm__("d_09cfe554");
extern const char s_09673168[] __asm__("s_09673168");
extern STraceInfo trace7 __asm__("d_09cfe548");
extern const char s_096731bc[] __asm__("s_096731bc");
extern STraceInfo trace8 __asm__("d_09cfe53c");
extern const char s_09673214[] __asm__("s_09673214");
extern STraceInfo trace9 __asm__("d_09cfe530");
extern const char s_09673270[] __asm__("s_09673270");
extern STraceInfo trace10 __asm__("d_09cfe524");
extern const char s_096732c8[] __asm__("s_096732c8");
extern STraceInfo trace11 __asm__("d_09cfe518");
extern const char s_09673318[] __asm__("s_09673318");
extern STraceInfo trace12 __asm__("d_09cfe50c");
extern const char s_0967336c[] __asm__("s_0967336c");
extern STraceInfo trace13 __asm__("d_09cfe500");
extern const char s_096733c0[] __asm__("s_096733c0");
extern STraceInfo trace14 __asm__("d_09cfe4f4");
extern const char s_09673418[] __asm__("s_09673418");
extern STraceInfo trace15 __asm__("d_09cfe4e8");
extern const char s_0967346c[] __asm__("s_0967346c");
extern STraceInfo trace16 __asm__("d_09cfe4dc");
extern const char s_096734c4[] __asm__("s_096734c4");
extern STraceInfo trace17 __asm__("d_09cfe4d0");
extern const char s_0967351c[] __asm__("s_0967351c");
extern STraceInfo trace18 __asm__("d_09cfe4c4");
extern const char s_09673570[] __asm__("s_09673570");
extern STraceInfo trace19 __asm__("d_09cfe4b8");
extern const char s_096735c4[] __asm__("s_096735c4");
extern STraceInfo trace20 __asm__("d_09cfe4ac");
extern const char s_09673614[] __asm__("s_09673614");
extern STraceInfo trace21 __asm__("d_09cfe4a0");
extern const char s_09673674[] __asm__("s_09673674");
extern STraceInfo trace22 __asm__("d_09cfe494");
extern const char s_096736d4[] __asm__("s_096736d4");
extern STraceInfo trace23 __asm__("d_09cfe488");
extern const char s_09673738[] __asm__("s_09673738");
extern STraceInfo trace24 __asm__("d_09cfe47c");
extern const char s_0967379c[] __asm__("s_0967379c");
extern STraceInfo trace25 __asm__("d_09cfe470");
extern const char s_096737f0[] __asm__("s_096737f0");
extern STraceInfo trace26 __asm__("d_09cfe464");
extern const char s_09673844[] __asm__("s_09673844");
extern STraceInfo trace27 __asm__("d_09cfe458");
extern const char s_0967389c[] __asm__("s_0967389c");
extern STraceInfo trace28 __asm__("d_09cfe44c");
extern const char s_096738f4[] __asm__("s_096738f4");

void initializeKombiCDEFTraces(int initialize, int priority) __asm__("FUN_0886059c");

void initializeKombiCDEFTraces(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace1, s_09672fd4);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace2, s_09673020);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace3, s_09673074);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace4, s_096730c4);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace5, s_09673114);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace6, s_09673168);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace7, s_096731bc);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace8, s_09673214);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace9, s_09673270);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace10, s_096732c8);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace11, s_09673318);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace12, s_0967336c);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace13, s_096733c0);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace14, s_09673418);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace15, s_0967346c);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace16, s_096734c4);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace17, s_0967351c);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace18, s_09673570);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace19, s_096735c4);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace20, s_09673614);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace21, s_09673674);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace22, s_096736d4);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace23, s_09673738);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace24, s_0967379c);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace25, s_096737f0);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace26, s_09673844);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace27, s_0967389c);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace28, s_096738f4);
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
