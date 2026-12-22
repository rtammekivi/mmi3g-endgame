/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct STraceInfo;

void initTraceInfo(STraceInfo *trace, const char *name) __asm__("FUN_080795a8");
void destroyTraceInfo(STraceInfo *object) __asm__("FUN_08079644");

extern STraceInfo trace1 __asm__("d_09cfea78");
extern const char s_096762ec[] __asm__("s_096762ec");
extern STraceInfo trace2 __asm__("d_09cfea6c");
extern const char s_09676338[] __asm__("s_09676338");
extern STraceInfo trace3 __asm__("d_09cfea60");
extern const char s_09676394[] __asm__("s_09676394");
extern STraceInfo trace4 __asm__("d_09cfea54");
extern const char s_096763f4[] __asm__("s_096763f4");
extern STraceInfo trace5 __asm__("d_09cfea48");
extern const char s_09676458[] __asm__("s_09676458");
extern STraceInfo trace6 __asm__("d_09cfea3c");
extern const char s_096764b4[] __asm__("s_096764b4");
extern STraceInfo trace7 __asm__("d_09cfea30");
extern const char s_09676510[] __asm__("s_09676510");
extern STraceInfo trace8 __asm__("d_09cfea24");
extern const char s_09676570[] __asm__("s_09676570");
extern STraceInfo trace9 __asm__("d_09cfea18");
extern const char s_096765cc[] __asm__("s_096765cc");
extern STraceInfo trace10 __asm__("d_09cfea0c");
extern const char s_09676624[] __asm__("s_09676624");
extern STraceInfo trace11 __asm__("d_09cfea00");
extern const char s_0967667c[] __asm__("s_0967667c");
extern STraceInfo trace12 __asm__("d_09cfe9f4");
extern const char s_096766d0[] __asm__("s_096766d0");
extern STraceInfo trace13 __asm__("d_09cfe9e8");
extern const char s_09676728[] __asm__("s_09676728");
extern STraceInfo trace14 __asm__("d_09cfe9dc");
extern const char s_0967677c[] __asm__("s_0967677c");
extern STraceInfo trace15 __asm__("d_09cfe9d0");
extern const char s_096767d4[] __asm__("s_096767d4");
extern STraceInfo trace16 __asm__("d_09cfe9c4");
extern const char s_0967682c[] __asm__("s_0967682c");
extern STraceInfo trace17 __asm__("d_09cfe9b8");
extern const char s_0967687c[] __asm__("s_0967687c");
extern STraceInfo trace18 __asm__("d_09cfe9ac");
extern const char s_096768dc[] __asm__("s_096768dc");
extern STraceInfo trace19 __asm__("d_09cfe9a0");
extern const char s_0967693c[] __asm__("s_0967693c");
extern STraceInfo trace20 __asm__("d_09cfe994");
extern const char s_09676998[] __asm__("s_09676998");
extern STraceInfo trace21 __asm__("d_09cfe988");
extern const char s_096769f8[] __asm__("s_096769f8");
extern STraceInfo trace22 __asm__("d_09cfe97c");
extern const char s_09676a50[] __asm__("s_09676a50");

void initializeLightCDEFTraces(int initialize, int priority) __asm__("FUN_0886853c");

void initializeLightCDEFTraces(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace1, s_096762ec);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace2, s_09676338);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace3, s_09676394);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace4, s_096763f4);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace5, s_09676458);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace6, s_096764b4);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace7, s_09676510);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace8, s_09676570);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace9, s_096765cc);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace10, s_09676624);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace11, s_0967667c);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace12, s_096766d0);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace13, s_09676728);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace14, s_0967677c);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace15, s_096767d4);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace16, s_0967682c);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace17, s_0967687c);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace18, s_096768dc);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace19, s_0967693c);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace20, s_09676998);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace21, s_096769f8);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace22, s_09676a50);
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
