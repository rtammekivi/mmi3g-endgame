/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
struct SOptions {
    int m_0[2];
    int m_isActive;
};

struct SPositionState {
    int m_0[9];
    int m_mode;
};

struct SMainLoop {
    int m_0[3];
    int m_startTime;
};

struct SScoutState;

extern int shortRun __asm__("d_09a32eb8");
extern int isMainLoopStopped __asm__("d_09cb8ed4");
extern char isTunnel __asm__("d_09cb88b4");
extern char isFerry __asm__("d_09cb88b3");
extern char isOffroad __asm__("d_09cb88b2");
extern SPositionState positionState __asm__("d_09cb87c0");
extern int isTargetPending __asm__("d_09cb8edc");
extern char isStarting __asm__("d_09cb8701");
extern signed char startLoops __asm__("d_09cb8700");
extern SScoutState scoutState __asm__("d_09cb88a4");
extern int scoutStart __asm__("d_09a32ec4");
extern const char s_end[] __asm__("s_094660ac");

int timeStamp() __asm__("FUN_08e882c4");
SOptions *updateOptions() __asm__("FUN_0829a3ec");
int currentTimestamp() __asm__("FUN_082b18d8");
int isDynapsActive() __asm__("FUN_082b1da0");
int optimizerState() __asm__("FUN_0829d5f4");
int isPriorityRaised() __asm__("FUN_082ace98");
void updateTarget() __asm__("FUN_082d31e0");
void waitFor(int delay, SScoutState *state) __asm__("FUN_08e85a60");
int zfsc_scout_running() __asm__("FUN_082a2f58");
void raisePriority(const char *cause) __asm__("FUN_082aceb0");
void restorePriority(const char *cause) __asm__("FUN_082acef0");
int isTargetChanged() __asm__("FUN_082b8c88");
int endMainLoop(SMainLoop *loop, int *count) __asm__("FUN_082b9074");

int endMainLoop(SMainLoop *loop, int *count)
{
    if (!shortRun)
        loop->m_startTime = timeStamp();
    if (!isMainLoopStopped) {
        int delay = 0;
        if (updateOptions()->m_isActive) {
            if (isTunnel || isFerry || isOffroad)
                delay = 50;
            else if (currentTimestamp() && isDynapsActive() && optimizerState() > 5)
                delay = 40;
            else if (isPriorityRaised())
                delay = 20;
            else if (positionState.m_mode == 2)
                delay = 25;
            if (isTargetPending)
                updateTarget();
        } else {
            delay = 50;
            if (isStarting || startLoops) {
                if (startLoops > 0)
                    startLoops--;
                else
                    startLoops = 0;
            }
        }
        shortRun = 0;
        if (delay <= 9)
            delay = 10;
        waitFor(delay, &scoutState);
    }
    int isRunning = zfsc_scout_running() != 0;
    int isRaised = isPriorityRaised() != 0;
    if (isRunning) {
        scoutStart = timeStamp();
        if (!isRaised)
            raisePriority(s_end);
    } else if (isRaised) {
        if (timeStamp() - scoutStart > 250) {
            restorePriority(s_end);
            scoutStart = 0;
        }
    } else {
        scoutStart = 0;
    }
    if (!isTargetChanged())
        ++*count;
    return 1;
}
