/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

struct SSolution {
    int m_vid;
    char m_4;
    char m_kind;
    char m_6[30];
};

extern int optimizerPhase __asm__("d_09cafd3c");
extern char sureMode __asm__("d_09cafec9");
extern short solutionCount __asm__("d_09cafed4");
extern short sureCount __asm__("d_09cafedc");
extern SSolution solutions[] __asm__("d_09caff1c");

extern const char s_state[] __asm__("s_0945dca8");
extern const char s_mode[] __asm__("s_0945dcc4");
extern const char s_bestOnly[] __asm__("s_0945dce8");
extern const char s_notOnlyBest[] __asm__("s_0945dd10");
extern const char s_comment[] __asm__("s_0945dd48");

int checkSolution(const SSolution *solutions, short count, int vid, int offset, short *comment) __asm__("FUN_082d328c");
int isgoodso(int vid, int isReversed, int offset, int isBestOnly) __asm__("FUN_0829c830");

static inline int areBoth(int first, int second)
{
    return first & second;
}

int isgoodso(int vid, int isReversed, int offset, int isBestOnly)
{
    int unsureCount = 0;
    int isSure = 0;
    short comment;
    if (optimizerPhase != 4) {
        rgTrace(&traceDebug, s_state, optimizerPhase);
        return 0;
    }
    if (sureMode == 6)
        isSure = 1;
    if (!isBestOnly) {
        if (sureMode == 7)
            isSure = 1;
        if (vid && sureMode == 8)
            isSure = 1;
    }
    if (!isSure) {
        rgTrace(&traceDebug, s_mode, sureMode, vid);
        return 0;
    }
    if (!isBestOnly) {
        for (short i = 0; i < solutionCount; i++)
            if (solutions[i].m_kind == 3)
                unsureCount++;
    }
    if (isBestOnly && sureCount != 1) {
        rgTrace(&traceDebug, s_bestOnly, sureCount);
        return 0;
    }
    if (!isBestOnly && areBoth(sureCount <= 0, unsureCount != 1)) {
        rgTrace(&traceDebug, s_notOnlyBest, sureCount, unsureCount);
        return 0;
    }
    int error = checkSolution(solutions, sureCount, vid | (isReversed == 1), offset, &comment);
    if (error) {
        rgTrace(&traceDebug, s_comment, error, comment);
        return 0;
    }
    return 1;
}
