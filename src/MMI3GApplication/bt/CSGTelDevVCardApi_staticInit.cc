/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct STraceInfo;

void initTraceInfo(STraceInfo *trace, const char *name) __asm__("FUN_080795a8");
void destroyTraceInfo(STraceInfo *object) __asm__("FUN_08079644");

extern STraceInfo trace1 __asm__("d_09cddb00");
extern const char s_0952c4f4[] __asm__("s_0952c4f4");
extern STraceInfo trace2 __asm__("d_09cddaf4");
extern const char s_0952c53c[] __asm__("s_0952c53c");
extern STraceInfo trace3 __asm__("d_09cddae8");
extern const char s_0952c588[] __asm__("s_0952c588");
extern STraceInfo trace4 __asm__("d_09cddadc");
extern const char s_0952c5d8[] __asm__("s_0952c5d8");
extern STraceInfo trace5 __asm__("d_09cddad0");
extern const char s_0952c62c[] __asm__("s_0952c62c");
extern STraceInfo trace6 __asm__("d_09cddac4");
extern const char s_0952c66c[] __asm__("s_0952c66c");
extern STraceInfo trace7 __asm__("d_09cddab8");
extern const char s_0952c6b0[] __asm__("s_0952c6b0");
extern STraceInfo trace8 __asm__("d_09cddaac");
extern const char s_0952c700[] __asm__("s_0952c700");
extern STraceInfo trace9 __asm__("d_09cddaa0");
extern const char s_0952c754[] __asm__("s_0952c754");

void initializeVCardApiTraces(int initialize, int priority) __asm__("FUN_084a0604");

void initializeVCardApiTraces(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace1, s_0952c4f4);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace2, s_0952c53c);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace3, s_0952c588);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace4, s_0952c5d8);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace5, s_0952c62c);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace6, s_0952c66c);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace7, s_0952c6b0);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace8, s_0952c700);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace9, s_0952c754);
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
