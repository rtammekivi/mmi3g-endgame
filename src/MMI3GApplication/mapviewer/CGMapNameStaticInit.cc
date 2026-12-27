/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#define MAPNAME_FILE "s_09a00dc4"
#include "CGMapNameLine.h"

struct CHBTraceInfo;

inline void *operator new(unsigned, void *place) throw() { return place; }

enum { LetterCount = 200 };

struct SGMapNameLetters {
    SGMapNameLetters() {}

    SGMapNameLetter m_letters[LetterCount];
};

extern SGMapNameLetters lineLetters __asm__("d_09d85f8c");
extern CHBTraceInfo traceRemoveNames __asm__("d_09d88e6c");
extern CHBTraceInfo traceCalculateFaceAttributes __asm__("d_09d88e78");
extern const char sCalculateFaceAttributes[] __asm__("s_09a00f84");
extern const char sRemoveNames[] __asm__("s_09a00fc0");

void initializeTraceInfo(CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void destroyTraceInfo(CHBTraceInfo *info) __asm__("FUN_08079644");

void initializeMapNames(int initialize, int priority) __asm__("FUN_092a0284");

void initializeMapNames(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        new (&lineLetters) SGMapNameLetters;
    if (int now = priority == 0xffff && initialize == 1)
        initializeTraceInfo(&traceCalculateFaceAttributes, sCalculateFaceAttributes);
    if (int now = priority == 0xffff && initialize == 1)
        initializeTraceInfo(&traceRemoveNames, sRemoveNames);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&traceRemoveNames);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&traceCalculateFaceAttributes);
    if (int now = priority == 0xffff && initialize == 0)
        for (SGMapNameLetter *letter = lineLetters.m_letters + LetterCount;;) {
            if (letter == lineLetters.m_letters)
                break;
            letter--;
            letter->~SGMapNameLetter();
        }
}
