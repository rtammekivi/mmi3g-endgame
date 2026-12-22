/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
class CHBString {
public:
    CHBString(const char *text);
    ~CHBString();

private:
    char *m_text;
};

struct STraceInfo;

struct SKombiLanguage {
    CHBString m_locale;
    int m_language;
    int m_kombiLanguage;
    int m_voice;
};

void initTraceInfo(STraceInfo *trace, const char *name) __asm__("FUN_080795a8");
void destroyTraceInfo(STraceInfo *trace) __asm__("FUN_08079644");
void initLanguage(SKombiLanguage *entry, const CHBString &locale, int language, int kombiLanguage, int voice)
    __asm__("FUN_08864cd8");

extern SKombiLanguage languages[18] __asm__("d_09cfe6e8");
extern STraceInfo trace1 __asm__("d_09cfe8bc");
extern STraceInfo trace2 __asm__("d_09cfe8b0");
extern STraceInfo trace3 __asm__("d_09cfe8a4");
extern STraceInfo trace4 __asm__("d_09cfe898");
extern STraceInfo trace5 __asm__("d_09cfe88c");
extern STraceInfo trace6 __asm__("d_09cfe880");
extern STraceInfo trace7 __asm__("d_09cfe874");
extern STraceInfo trace8 __asm__("d_09cfe868");
extern STraceInfo trace9 __asm__("d_09cfe85c");
extern STraceInfo trace10 __asm__("d_09cfe850");
extern STraceInfo trace11 __asm__("d_09cfe844");
extern STraceInfo trace12 __asm__("d_09cfe838");
extern STraceInfo trace13 __asm__("d_09cfe82c");
extern STraceInfo trace14 __asm__("d_09cfe820");
extern STraceInfo trace15 __asm__("d_09cfe814");
extern STraceInfo trace16 __asm__("d_09cfe808");
extern const char s_096751d8[] __asm__("s_096751d8");
extern const char s_09675230[] __asm__("s_09675230");
extern const char s_09675288[] __asm__("s_09675288");
extern const char s_096752e4[] __asm__("s_096752e4");
extern const char s_09675338[] __asm__("s_09675338");
extern const char s_09675388[] __asm__("s_09675388");
extern const char s_096753d8[] __asm__("s_096753d8");
extern const char s_09675428[] __asm__("s_09675428");
extern const char s_09675488[] __asm__("s_09675488");
extern const char s_096754dc[] __asm__("s_096754dc");
extern const char s_09675530[] __asm__("s_09675530");
extern const char s_09675584[] __asm__("s_09675584");
extern const char s_096755dc[] __asm__("s_096755dc");
extern const char s_09675638[] __asm__("s_09675638");
extern const char s_09675690[] __asm__("s_09675690");
extern const char s_096756e0[] __asm__("s_096756e0");
extern const char s_09675734[] __asm__("s_09675734");
extern const char s_0967573c[] __asm__("s_0967573c");
extern const char s_09675744[] __asm__("s_09675744");
extern const char s_0967574c[] __asm__("s_0967574c");
extern const char s_09675754[] __asm__("s_09675754");
extern const char s_0967575c[] __asm__("s_0967575c");
extern const char s_09675764[] __asm__("s_09675764");
extern const char s_0967576c[] __asm__("s_0967576c");
extern const char s_09675774[] __asm__("s_09675774");
extern const char s_0967577c[] __asm__("s_0967577c");
extern const char s_09675784[] __asm__("s_09675784");
extern const char s_0967578c[] __asm__("s_0967578c");
extern const char s_09675794[] __asm__("s_09675794");
extern const char s_0967579c[] __asm__("s_0967579c");
extern const char s_096757a4[] __asm__("s_096757a4");
extern const char s_096757ac[] __asm__("s_096757ac");
extern const char s_096757b4[] __asm__("s_096757b4");
extern const char s_096757bc[] __asm__("s_096757bc");

void initializeKombiBaseHandler(int initialize, int priority) __asm__("FUN_08865c80");

void initializeKombiBaseHandler(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace1, s_096751d8);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace2, s_09675230);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace3, s_09675288);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace4, s_096752e4);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace5, s_09675338);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace6, s_09675388);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace7, s_096753d8);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace8, s_09675428);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace9, s_09675488);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace10, s_096754dc);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace11, s_09675530);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace12, s_09675584);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace13, s_096755dc);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace14, s_09675638);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace15, s_09675690);
    if (int now = priority == 0xffff && initialize == 1)
        initTraceInfo(&trace16, s_096756e0);
    if (int now = priority == 0xffff && initialize == 1) {
        initLanguage(&languages[0], s_09675734, 0, 0, 0);
        initLanguage(&languages[1], s_0967573c, 1, 1, 1);
        initLanguage(&languages[2], s_09675744, 3, 3, 3);
        initLanguage(&languages[3], s_0967574c, 5, 5, 5);
        initLanguage(&languages[4], s_09675754, 4, 4, 4);
        initLanguage(&languages[5], s_0967575c, 6, 6, 6);
        initLanguage(&languages[6], s_09675764, 14, 13, 14);
        initLanguage(&languages[7], s_0967576c, 8, 16, 8);
        initLanguage(&languages[8], s_09675774, 1, 1, 1);
        initLanguage(&languages[9], s_0967577c, 2, 2, 2);
        initLanguage(&languages[10], s_09675784, 3, 3, 3);
        initLanguage(&languages[11], s_0967578c, 5, 5, 5);
        initLanguage(&languages[12], s_09675794, 16, 15, 16);
        initLanguage(&languages[13], s_0967579c, 1, 1, 1);
        initLanguage(&languages[14], s_096757a4, 15, 14, 15);
        initLanguage(&languages[15], s_096757ac, 1, 1, 1);
        initLanguage(&languages[16], s_096757b4, 15, 14, 15);
        initLanguage(&languages[17], s_096757bc, 1, 1, 1);
    }
    if (int now = priority == 0xffff && initialize == 0) {
        SKombiLanguage *entry = languages + 18;
        for (;;) {
            if (entry == languages)
                break;
            entry--;
            entry->~SKombiLanguage();
        }
    }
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
