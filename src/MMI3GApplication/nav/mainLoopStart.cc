/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

struct SGuidanceTask;
struct SMainLoop;

extern const char s_loop1[] __asm__("s_09466574");
extern const char s_loop2[] __asm__("s_09466274");
extern const char s_loop4[] __asm__("s_094665d4");
extern const char s_restart[] __asm__("s_09466580");
extern const char s_breakScout[] __asm__("s_094665a4");
extern const char s_initFailed[] __asm__("s_094665b0");

void savePriority(const char *cause) __asm__("FUN_082acf48");
void restorePriority(const char *cause) __asm__("FUN_082acef0");
void releasePriority(const char *cause) __asm__("FUN_082acf88");
void resetMost(const char *cause) __asm__("FUN_082b52ac");
void resetStreets(const char *cause) __asm__("FUN_082b60f8");
void resetSymbols(const char *cause) __asm__("FUN_082b5fb8");
void resetLanes(const char *cause) __asm__("FUN_082b6058");
void resetTimes(const char *cause) __asm__("FUN_082b5f6c");
void closeLanes(const char *cause) __asm__("FUN_082b60a8");
void closeStreets(const char *cause) __asm__("FUN_082b6144");
SGuidanceTask *guidanceTask() __asm__("FUN_082d19b8");
void startTask(SGuidanceTask *task) __asm__("FUN_082d1a64");
int runMainLoop(SMainLoop *loop, int isRestarted) __asm__("FUN_082b96c4");
void resetSpeech() __asm__("FUN_082a7b84");
void setGuidanceStatus(int status) __asm__("FUN_082a7aac");
void zf_wait_for_timeout_or_zielbasket(int timeout) __asm__("FUN_082b8ccc");
void prepareRestart(SMainLoop *loop, int isNew) __asm__("FUN_082b827c");
void stopScout(int mode) __asm__("FUN_082a2c7c");
void resetScout(const char *caller) __asm__("FUN_082a2c64");
void stopDatabase() __asm__("FUN_082b6ce0");
int initSpeech(int force) __asm__("FUN_082a8908");
void setTaskState(int state) __asm__("FUN_08ea9ba8");
void startSpeech() __asm__("FUN_082a4740");
void deleteRoute() __asm__("FUN_0829c328");
void phaseChanged() __asm__("FUN_082b61b8");
void mainloop(SMainLoop *loop) __asm__("FUN_082ba30c");

static inline int areBoth(int first, int second)
{
    return first & second;
}

static inline int isEither(int first, int second)
{
    return first | second;
}

void mainloop(SMainLoop *loop)
{
    int isRestarted = 0;
    int result;
    savePriority(s_loop1);
    restorePriority(s_loop1);
    resetMost(s_loop1);
    resetStreets(s_loop1);
    resetSymbols(s_loop1);
    resetLanes(s_loop1);
    resetTimes(s_loop1);
    startTask(guidanceTask());
    do {
        do {
            result = runMainLoop(loop, isRestarted);
        } while (!result);
        resetSpeech();
        if (result == -18) {
            setGuidanceStatus(4);
            zf_wait_for_timeout_or_zielbasket(6000);
        } else {
            setGuidanceStatus(0);
        }
        int isLost = result == -17;
        int isNew = result == -24;
        if (isEither(isLost, isNew)) {
            rgTrace(&traceWarning, s_restart);
            if (isNew > 0) {
                prepareRestart(loop, 1);
                isRestarted = 1;
            } else {
                prepareRestart(loop, 0);
                isRestarted = 1;
            }
        }
        restorePriority(s_loop2);
        rgTrace(&traceDebug, s_breakScout);
        stopScout(0);
        resetScout(s_loop2);
        stopDatabase();
        if (!initSpeech(0)) {
            rgTrace(&traceSpeech, s_initFailed);
            return;
        }
    } while (!areBoth(result != -17, result != -24));
    releasePriority(s_loop1);
    setTaskState(1);
    startSpeech();
    if (result == -10)
        deleteRoute();
    resetTimes(s_loop4);
    closeLanes(s_loop1);
    closeStreets(s_loop1);
    phaseChanged();
}
