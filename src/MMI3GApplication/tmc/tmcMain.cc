/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "tmcDriver.h"
#include "tmcSystem.h"
#include "tmcTrace.h"

extern const char textWaitingForPower[] __asm__("s_0942f4b4");
extern const char textPowerUp[] __asm__("s_0942f4cc");
extern const char textStarted[] __asm__("s_0942f4e0");
extern const char textProcess[] __asm__("s_0942f4ec");
extern const char textModulesFailed[] __asm__("s_0942f508");
extern const char textDbmNotReady[] __asm__("s_0942f524");
extern const char textNoCheckCounter[] __asm__("s_0942f534");
extern const char textDriversFailed[] __asm__("s_0942f564");
extern const char textNoDriver[] __asm__("s_0942f584");
extern const char textRestarted[] __asm__("s_0942f5ac");
extern const char commandDump[] __asm__("s_0942f5bc");
extern const char textDumpAccepted[] __asm__("s_0942f5c4");
extern const char textDumpDenied[] __asm__("s_0942f5dc");
extern const char commandFreeAll[] __asm__("s_0942f5f0");
extern const char textUnknownCommand[] __asm__("s_0942f5f4");
extern const char textFreeAccepted[] __asm__("s_0942f604");
extern const char textFreeDenied[] __asm__("s_0942f620");

extern volatile signed char tmcReady __asm__("d_09a32bec");
extern int tmcProcess __asm__("d_09a32be8");
extern short tmcPriority __asm__("d_09c909a0");
extern int tmcTimer __asm__("d_09c909a4");

int tmcIsReady() __asm__("FUN_0826123c");
int tmcPowerFails() __asm__("FUN_082612b0");
int tmcCheckPower() __asm__("FUN_082612c8");
int tmcWait(int milliseconds) __asm__("FUN_0826139c");
const char *tmcHandleCommand(const char *command) __asm__("FUN_08261710");

void tmcSaveMessages() __asm__("FUN_08258ca0");
void tmcScoutPowerDown() __asm__("FUN_0824b0a0");
void tmcScoutPowerUp() __asm__("FUN_0824b0c4");
void tmcRoutePowerDown() __asm__("FUN_08263f84");
void tmcRoutePowerUp() __asm__("FUN_08263f9c");
void tmcClockPowerDown() __asm__("FUN_08261e94");
void tmcDbmPowerDown() __asm__("FUN_0825013c");
void tmcDbmPowerUp() __asm__("FUN_0825015c");
void navWatchdog(int module) __asm__("FUN_08ec969c");
int navCompareText(const char *a, const char *b) __asm__("FUN_08e85694");
int tmcRequestDump() __asm__("FUN_08264acc");
int tmcRequestFreeAll() __asm__("FUN_0824fc38");
void initTimer(int *timer) __asm__("FUN_08e85a30");
int taskPriority(int task) __asm__("FUN_08e854cc");
const char *tmcVersion() __asm__("FUN_082617cc");
const char *tmcDate() __asm__("FUN_082617e0");
int tmcInitData(int restarted) __asm__("FUN_08261cd4");
int tmcInitModules(int restarted) __asm__("FUN_08261d54");
int xacCheckMark() __asm__("FUN_08235cbc");
void tmcStarted() __asm__("FUN_08261790");
unsigned tmcDataWork(unsigned events, int isDue) __asm__("FUN_08255454");
unsigned tmcMessagesWork(unsigned events) __asm__("FUN_08258ef0");
unsigned tmcScoutWork(unsigned events) __asm__("FUN_0824c54c");
unsigned tmcRouteWork(unsigned events) __asm__("FUN_082633d4");
void tmcFlushPosition() __asm__("FUN_08267fd4");
int tmcFlushData() __asm__("FUN_082618f4");
void tmcFlushRoute() __asm__("FUN_08264adc");
void yieldTask() __asm__("FUN_08e87c24");
void tmcMain() __asm__("FUN_082613e8");

int tmcIsReady()
{
    return tmcReady;
}

int tmcCheckPower()
{
    int up = 0;
    if (tmcPowerFails()) {
        tmcReady = 0;
        tmcDriversPowerDown();
        tmcSaveMessages();
        tmcScoutPowerDown();
        tmcRoutePowerDown();
        tmcClockPowerDown();
        tmcDbmPowerDown();
        int count = -1;
        navWatchdog(8);
        do {
            count = (count + 1) & 7;
            if (!count)
                navTrace(&tmcInfo, textWaitingForPower);
            navSleep(100);
        } while (tmcPowerFails());
        navTrace(&tmcInfo, textPowerUp);
        up = 1;
        tmcDbmPowerUp();
        tmcScoutPowerUp();
        tmcRoutePowerUp();
    }
    return up;
}

int tmcWait(int milliseconds)
{
    int start = navTime();
    do {
        navSleep(10);
        if (tmcCheckPower())
            return 1;
    } while (navTime() - start < milliseconds);
    return 0;
}

static inline int hasBoth(bool a, bool b)
{
    return a & b;
}

static inline int hasAny(bool a, bool b)
{
    return a | b;
}

void tmcMain()
{
    int isRestarted = 0;
    const char *state = textStarted;
    for (;; isRestarted = 1, state = textRestarted) {
        unsigned rounds = 0;
        tmcReady = 0;
        tmcProcess = navProcessId();
        tmcInitTrace(isRestarted);
        if (!isRestarted)
            initTimer(&tmcTimer);
        tmcPriority = taskPriority(12);
        navTrace(&tmcInfo, textProcess, state, tmcVersion(), tmcDate());
        int hasFailed = 0;
        while (tmcInitData(isRestarted) < 0) {
            navTrace(&tmcInfo, textModulesFailed);
            if (tmcWait(250)) {
                hasFailed = 1;
                break;
            }
        }
        if (hasFailed)
            continue;
        int tries;
        for (tries = 1;; tries++) {
            if ((unsigned)(xacCheckMark() + 1) > 1)
                break;
            if (tmcWait(25)) {
                hasFailed = 1;
                break;
            }
            if (!(tries & 15))
                navTrace(&tmcWarning, textDbmNotReady);
        }
        if (hasFailed)
            continue;
        for (tries = 1;; tries++) {
            if (tmcDbmCheckCounter() >= 0)
                break;
            if (tmcWait(25)) {
                hasFailed = 1;
                break;
            }
            if (!(tries & 15))
                navTrace(&tmcInfo, textNoCheckCounter);
        }
        if (hasFailed)
            continue;
        if (tmcInitModules(isRestarted) < 0) {
            navTrace(&tmcError, textModulesFailed);
            continue;
        }
        int drivers = tmcInitDrivers(isRestarted);
        if (drivers < 0) {
            navTrace(&tmcError, textDriversFailed);
            continue;
        }
        tmcReady = 1;
        tmcStarted();
        if (!drivers) {
            navTrace(&tmcNotice, textNoDriver);
            while (!tmcWait(150))
                ;
            continue;
        }
        unsigned work = tmcDataWork(32, 1);
        int lastTime = navTime();
        int idle = 0;
        for (;;) {
            tmcPriority = taskPriority(12);
            if (tmcCheckPower())
                break;
            unsigned events = work;
            work = tmcDriversWork(events);
            work |= tmcMessagesWork(events | work);
            work |= tmcScoutWork(events | work);
            work |= tmcRouteWork(events | work);
            int isDue = (events >> 5) & 1;
            if (isDue || !(events & 0x2aaaa)) {
                int now = navTime();
                if (hasBoth(!isDue, idle > 10)) {
                    isDue = now - lastTime > 30000;
                    if (isDue)
                        events |= 32;
                }
                work |= tmcDataWork(events | work, isDue);
                if (isDue)
                    lastTime = navTime();
            }
            int isIdle = !(work & 0x2aaaa);
            rounds++;
            if (hasAny(isIdle > 0, rounds > 15)) {
                rounds = 0;
                tmcFlushPosition();
                tmcFlushData();
                tmcFlushRoute();
            }
            if (isIdle <= 0) {
                idle = 0;
                yieldTask();
            } else if (work) {
                idle = 0;
                tmcWaitEvent(10);
                continue;
            } else {
                idle++;
                tmcWaitEvent(25);
            }
        }
    }
}

const char *tmcHandleCommand(const char *command)
{
    if (!command)
        return 0;
    command += 3;
    if (!navCompareText(command, commandDump))
        return tmcRequestDump() ? textDumpAccepted : textDumpDenied;
    if (navCompareText(command, commandFreeAll))
        return textUnknownCommand;
    return tmcRequestFreeAll() ? textFreeAccepted : textFreeDenied;
}
