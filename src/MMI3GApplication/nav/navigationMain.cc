/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CGuidanceLockC1EP14SGuidanceState=0x082c1e9e _ZN13CGuidanceLockD1Ev=0x082c1eae */
#include "guidanceLock.h"
#include "rgTrace.h"

class CLoopTimer {
public:
    CLoopTimer() {}

    int m_start;
};

struct SGuidanceState;
struct SGuidanceTask;
struct SGuidanceOptions;
struct SIpdState;
struct SEventLog;
struct SMainLoop;
struct SOptions;
struct SProfile;
struct SRouteBasket;
struct SVoice;
struct SWindow;

extern SGuidanceState guidanceState __asm__("d_09cb8888");
extern int systemSettings[] __asm__("d_098749e8");
extern int isTargetPending __asm__("d_09cb8edc");
extern short ignoredState __asm__("d_09cb8ee2");
extern signed char mustBeQuiet __asm__("d_09cb88b1");
extern int isMainLoopStopped __asm__("d_09cb8ed4");
extern char isSpeechForced __asm__("d_0987499e");
extern SEventLog *inputLog __asm__("d_09874e6c");

extern const char s_beforeMain[] __asm__("s_094665e0");
extern const char s_version[] __asm__("s_094665f4");
extern const char s_begin[] __asm__("s_09466608");
extern const char s_standby[] __asm__("s_0946661c");
extern const char s_main[] __asm__("s_09466624");
extern const char s_loop3[] __asm__("s_09466354");
extern const char s_repeatSeen[] __asm__("s_0946662c");
extern const char s_forced[] __asm__("s_09466200");
extern const char s_quiet[] __asm__("s_0946664c");
extern const char s_initFailed[] __asm__("s_09466670");
extern const char s_newInput[] __asm__("s_09466690");

void initTimers() __asm__("FUN_082acad0");
int taskPriority(int task) __asm__("FUN_08e854cc");
void setPriority(signed char priority) __asm__("FUN_082acbd8");
void showManeuverScreen() __asm__("FUN_082a5100");
void showLaneScreen() __asm__("FUN_082a4f2c");
void resetSpeech() __asm__("FUN_082a7b84");
void setGuidanceStatus(int status) __asm__("FUN_082a7aac");
void resetGuidance(CGuidanceLock *lock) __asm__("FUN_082c1f08");
SOptions *updateOptions() __asm__("FUN_0829a3ec");
void setAlternative(SOptions *options, int isAlternative) __asm__("FUN_082991b8");
void clearBaskets() __asm__("FUN_082accfc");
void initVersion() __asm__("FUN_082e6944");
SVoice &voice() __asm__("FUN_082c4948");
void initVoice(SVoice &voice) __asm__("FUN_082c6d84");
void restartVoice(SVoice &voice) __asm__("FUN_082c6d50");
int readJamBasket(SRouteBasket *basket) __asm__("FUN_082acd8c");
int readBasket(SRouteBasket *basket) __asm__("FUN_082acd20");
int initSpeechJobs() __asm__("FUN_082d2948");
SGuidanceOptions *currentOptions() __asm__("FUN_0829ab84");
SWindow &window() __asm__("FUN_082bc688");
void clearWindow(SWindow &window) __asm__("FUN_082bc748");
void openWindow(SWindow &window) __asm__("FUN_082bc720");
void showGuidanceWidgets(SMainLoop *loop) __asm__("FUN_082b81d8");
void zf_most_init(int restart) __asm__("FUN_082b530c");
int initSpeech(int force) __asm__("FUN_082a8908");
void resetWarnings() __asm__("FUN_082b2084");
const char *versionName() __asm__("FUN_082e69b8");
const char *versionDate() __asm__("FUN_082e69cc");
void setWorkState(int state) __asm__("FUN_082b93d4");
void setTarget(int target) __asm__("FUN_082cbeac");
void setOptimizerState(const char *cause, int state) __asm__("FUN_0829e0e0");
int resetRoute() __asm__("FUN_0829c5c8");
SGuidanceTask *guidanceTask() __asm__("FUN_082d19b8");
void stopTask(SGuidanceTask *task) __asm__("FUN_082d1a18");
int test_zf_new_input(SMainLoop *loop, int isForced) __asm__("FUN_082b8d4c");
int requestState() __asm__("FUN_082b81c0");
void releasePriority(const char *cause) __asm__("FUN_082acf88");
void resetTimes(const char *cause) __asm__("FUN_082b5f6c");
void closeLanes(const char *cause) __asm__("FUN_082b60a8");
void closeStreets(const char *cause) __asm__("FUN_082b6144");
void sendRouteSummary() __asm__("FUN_082b61b8");
void closeMost(const char *cause) __asm__("FUN_082b5294");
void *laneSender() __asm__("FUN_082d214c");
int sendLanes(void *sender, int isForced) __asm__("FUN_082d21dc");
int readVehicle() __asm__("FUN_0829b720");
int updatePosition(int mode) __asm__("FUN_0829ce54");
SIpdState *ipdState() __asm__("FUN_0829ad48");
void handleEvents(SIpdState *state) __asm__("FUN_0829ae90");
int updateSpeedLimit(int mode) __asm__("FUN_082b5690");
void updateQuiet(SMainLoop *loop) __asm__("FUN_082b94a8");
void resetSymbols(const char *cause) __asm__("FUN_082b5fb8");
void sendSymbols(const char *cause) __asm__("FUN_082b6008");
SProfile *currentProfile() __asm__("FUN_0829b208");
int loadProfile(SProfile *profile, int kind) __asm__("FUN_0829b1a8");
int isProfileValid(SProfile *profile) __asm__("FUN_0829b464");
void announceGuidance() __asm__("FUN_082a6d24");
void waitForPower(SMainLoop *loop) __asm__("FUN_082b9608");
void waitTicks(int ticks) __asm__("FUN_082ad030");
void logEvent(SEventLog *log, const char *text) __asm__("FUN_08e89ac0");
int prepareRestart(SMainLoop *loop, int isNew) __asm__("FUN_082b827c");
void mainloop(SMainLoop *loop) __asm__("FUN_082ba30c");
void runNavigation(SMainLoop *loop) __asm__("FUN_082ba4f8");

static inline int isIgnored()
{
    int state = requestState();
    return ignoredState == state;
}

void runNavigation(SMainLoop *loop)
{
    char name[4];
    initTimers();
    setPriority(taskPriority(2));
    showManeuverScreen();
    if (systemSettings[4] != 1)
        showLaneScreen();
    resetSpeech();
    setGuidanceStatus(0);
    {
        CGuidanceLock lock(&guidanceState);
        resetGuidance(&lock);
    }
    setAlternative(updateOptions(), 0);
    isTargetPending = 0;
    clearBaskets();
    initVersion();
    initVoice(voice());
    readJamBasket(0);
    readBasket(0);
    rgTrace(&traceDebug, s_beforeMain);
    initSpeechJobs();
    currentOptions();
    window();
    clearWindow(window());
    showGuidanceWidgets(loop);
    zf_most_init(0);
    initSpeech(1);
    for (;;) {
        setPriority(taskPriority(2));
        resetWarnings();
        const char *name = versionName();
        const char *date = versionDate();
        rgTrace(&traceState, s_version, name, date);
        rgTrace(&traceDebug, s_begin);
        setWorkState(0);
        setTarget(-1);
        setOptimizerState(s_standby, 0);
        restartVoice(voice());
        resetRoute();
        resetSpeech();
        setGuidanceStatus(1);
        openWindow(window());
        clearWindow(window());
        stopTask(guidanceTask());
        if (test_zf_new_input(loop, 0) <= 1 || isIgnored()) {
            unsigned short count = 0;
            releasePriority(s_main);
            resetSpeech();
            setGuidanceStatus(1);
            resetTimes(s_main);
            closeLanes(s_main);
            closeStreets(s_main);
            sendRouteSummary();
            closeMost(s_main);
            sendLanes(laneSender(), 1);
            while (test_zf_new_input(loop, 2) <= 1) {
                int phase = count & 7;
                if (!phase) {
                    readVehicle();
                    updatePosition(1);
                    handleEvents(ipdState());
                    updateSpeedLimit(1);
                    updateQuiet(loop);
                    if (mustBeQuiet)
                        resetSymbols(s_loop3);
                    else
                        sendSymbols(s_loop3);
                    if (isMainLoopStopped) {
                        rgTrace(&traceInfo, s_repeatSeen);
                        loadProfile(currentProfile(), -2);
                        if (isProfileValid(currentProfile())) {
                            signed char wasQuiet = mustBeQuiet;
                            int isAllowed;
                            if (!wasQuiet) {
                                isAllowed = 1;
                            } else if (isSpeechForced) {
                                rgTrace(&traceInfo, s_forced);
                                mustBeQuiet = 0;
                                isAllowed = 1;
                            } else {
                                rgTrace(&traceInfo, s_quiet);
                                isAllowed = 0;
                            }
                            if (isAllowed) {
                                if (initSpeech(1))
                                    announceGuidance();
                                else
                                    rgTrace(&traceError, s_initFailed);
                            }
                            mustBeQuiet = wasQuiet;
                        }
                        isMainLoopStopped = 0;
                    }
                }
                waitForPower(loop);
                waitTicks(5);
                count++;
            }
            resetSpeech();
            setGuidanceStatus(0);
        }
        logEvent(inputLog, s_newInput);
        ignoredState = requestState();
        updateQuiet(loop);
        if (prepareRestart(loop, mustBeQuiet == 0) >= 0)
            mainloop(loop);
    }
}
