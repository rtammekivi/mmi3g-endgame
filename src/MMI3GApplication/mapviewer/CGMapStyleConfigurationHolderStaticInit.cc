/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#define MAPNAME_FILE "s_09a00dc4"
#include "CGMapNameLine.h"

struct CHBMutex;
struct CHBTraceInfo;

inline void *operator new(unsigned, void *place) throw() { return place; }

enum { LetterCount = 100 };

struct SGMapNameLetters {
    SGMapNameLetters() {}

    SGMapNameLetter m_letters[LetterCount];
};

extern SGMapNameLetters nameLetters __asm__("d_09d83cf8");
extern CHBMutex pixelBufferMutex __asm__("d_09d85468");
extern CHBTraceInfo traceReleasePixelBuffer __asm__("d_09d85470");
extern CHBTraceInfo traceGetPixelBuffer __asm__("d_09d8547c");
extern const char sGetPixelBuffer[] __asm__("s_099faf18");
extern const char sReleasePixelBuffer[] __asm__("s_099faf60");

void initializeTraceInfo(CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void initializeMutex(CHBMutex *mutex, int isRecursive, int isShared) __asm__("FUN_080847d8");
void destroyMutex(CHBMutex *mutex) __asm__("FUN_080847ec");
void destroyTraceInfo(CHBTraceInfo *info) __asm__("FUN_08079644");

void initializeMapStyleConfigurationHolder(int initialize, int priority) __asm__("FUN_0926ba98");

void initializeMapStyleConfigurationHolder(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        initializeTraceInfo(&traceGetPixelBuffer, sGetPixelBuffer);
    if (int now = priority == 0xffff && initialize == 1)
        initializeTraceInfo(&traceReleasePixelBuffer, sReleasePixelBuffer);
    if (int now = priority == 0xffff && initialize == 1)
        initializeMutex(&pixelBufferMutex, 1, 0);
    if (int now = priority == 0xffff && initialize == 1)
        new (&nameLetters) SGMapNameLetters;
    if (int now = priority == 0xffff && initialize == 0)
        for (SGMapNameLetter *letter = nameLetters.m_letters + LetterCount;;) {
            if (letter == nameLetters.m_letters)
                break;
            letter--;
            letter->~SGMapNameLetter();
        }
    if (int now = priority == 0xffff && initialize == 0)
        destroyMutex(&pixelBufferMutex);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&traceReleasePixelBuffer);
    if (int now = priority == 0xffff && initialize == 0)
        destroyTraceInfo(&traceGetPixelBuffer);
}
