/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc __movstrSI12_i4=0x0804d180 _ZN9CNavPointC1ERK9SNavPoint=0x082c30bc */
#include "segmentPosition.h"
#include "rgTrace.h"

extern "C" void *memset(void *s, int c, unsigned int n);

struct SEventLog;

struct SScoutBreak {
    short m_number;
    int m_4;
    int m_8;
    int m_12[3];
    void (*m_callback)();
    int *m_state;
    int m_32[5];
};

struct SCurrentPosition {
    SNavPoint m_point;
};

extern SScoutBreak scoutBreak __asm__("d_09cb0598");
extern short requestNumber __asm__("d_09a32e2c");
extern int scoutState __asm__("d_09cb88a4");
extern SEventLog *scoutLog __asm__("d_09874e64");
extern int activeScout __asm__("d_09cb05d4");
extern int lastBlockTwid __asm__("d_09a32e38");
extern int lastBlockList __asm__("d_09a32e34");
extern int lastBlockTime __asm__("d_09a32e3c");
extern int guidancePhase __asm__("d_09cb8888");
extern int targetTwid __asm__("d_09cb0594");
extern CNavPoint target __asm__("d_09cb057c");
extern unsigned short targetHeading __asm__("d_09cb0586");
extern SNavPoint currentPoint __asm__("d_09cafd28");
extern unsigned short currentHeading __asm__("d_09cafd32");

extern const char s_none[] __asm__("s_094601b4");
extern const char s_breakScout[] __asm__("s_09460774");
extern const char s_breakDone[] __asm__("s_0946078c");
extern const char s_waitShort[] __asm__("s_094607a8");
extern const char s_waitIdle[] __asm__("s_094607bc");
extern const char s_breakCaller[] __asm__("s_094607d8");
extern const char s_noRequest[] __asm__("s_09460898");
extern const char s_isRunning[] __asm__("s_094608bc");
extern const char s_isLess[] __asm__("s_094608e4");
extern const char s_blockRejected[] __asm__("s_0945ff24");
extern const char s_block[] __asm__("s_0945ff60");
extern const char s_blockError[] __asm__("s_0945ff80");
extern const char s_noTwid[] __asm__("s_09460100");
extern const char s_noTwidInfo[] __asm__("s_09460114");
extern const char s_unknownPhase[] __asm__("s_09460144");
extern const char s_direction[] __asm__("s_09460164");

void scoutBroken() __asm__("FUN_08e85b10");
void logEvent(SEventLog *log, const char *text) __asm__("FUN_08e89ac0");
int postScout(SScoutBreak *request) __asm__("FUN_08f338b0");
void waitTicks(int ticks) __asm__("FUN_082ad030");
int waitForScout(int timeout) __asm__("FUN_082a1ed0");
void resetScout(const char *caller) __asm__("FUN_082a2c64");
int zfsc_scout_isrequest(int scout) __asm__("FUN_082a2ea0");
int zfsc_scout_running() __asm__("FUN_082a2f58");
const char *scoutName(int scout) __asm__("FUN_082a2bb0");
void setScout(const char *cause, int scout) __asm__("FUN_082a2bf4");
int currentTime() __asm__("FUN_082ad058");
const char *listName(int list) __asm__("FUN_08ed1f7c");
int addToList(int list, int twid) __asm__("FUN_08ed1efc");
void *currentTarget() __asm__("FUN_082cbf8c");
int readTarget(void *source, CNavPoint *point) __asm__("FUN_082cc0e8");
int readTwidPosition(int twid, SSegmentPosition *position) __asm__("FUN_0829bdb0");
CNavPoint middle(const SNavPoint *start, const SNavPoint *end) __asm__("FUN_082c3184");
int isNoPoint(const SNavPoint *point) __asm__("FUN_082990e0");
int hasPoint(const SNavPoint *position) __asm__("FUN_0827c2f0");
void measure(const SNavPoint *target, const SNavPoint *point, int *distance, short *heading) __asm__("FUN_082c31c8");

int blockTwid(int list, int twid, int force) __asm__("FUN_082a1f38");
void readTargetDirection(const SNavPoint *point, short *heading, int *distance) __asm__("FUN_082a21fc");
void stopScout(int mode) __asm__("FUN_082a2c7c");
int requestScout(const char *caller, int scout) __asm__("FUN_082a2f98");

int blockTwid(int list, int twid, int force)
{
    int isRepeated = 0;
    if (!force && twid == lastBlockTwid && list == lastBlockList && currentTime() - lastBlockTime <= 499) {
        isRepeated = 1;
        rgTrace(&traceDebug, s_blockRejected, listName(list), twid & 0xffff7ffe, twid & 1);
    }
    lastBlockList = list;
    lastBlockTwid = twid;
    lastBlockTime = currentTime();
    if (isRepeated)
        return -1;
    rgTrace(&traceDebug, s_block, listName(list), twid & 0xffff7ffe, twid & 1);
    int result = addToList(list, twid);
    if (result < 0)
        rgTrace(&traceWarning, s_blockError, result, listName(list));
    return result;
}

void readTargetDirection(const SNavPoint *point, short *heading, int *distance)
{
    *distance = -3;
    switch (guidancePhase) {
    case 1:
    case 2:
    case 3:
        if (readTarget(currentTarget(), &target) != 1) {
            SSegmentPosition position;
            if (!readTwidPosition(targetTwid, &position)) {
                target = CNavPoint(position.m_start);
                target = middle(&target, &position.m_part.m_end);
            } else if (!targetTwid) {
                rgTrace(&traceDebug, s_noTwid);
            } else {
                rgTrace(&traceError, s_noTwidInfo, targetTwid);
            }
        }
        break;
    case 4:
        break;
    default:
        rgTrace(&traceSpeech, s_unknownPhase, guidancePhase);
        break;
    }
    if (isNoPoint(&target)) {
        *distance = -1;
        return;
    }
    if (hasPoint(point)) {
        *distance = -2;
        return;
    }
    measure(&target, point, distance, heading);
    rgTrace(&traceDebug, s_direction, currentPoint.m_x, currentPoint.m_y, currentHeading, target.m_x, target.m_y,
            targetHeading);
}

void stopScout(int mode)
{
    memset(&scoutBreak, 0, sizeof(scoutBreak));
    scoutBreak.m_8 = 0;
    scoutBreak.m_4 = 0;
    scoutBreak.m_number = ++requestNumber;
    scoutBreak.m_callback = scoutBroken;
    scoutBreak.m_state = &scoutState;
    logEvent(scoutLog, s_breakScout);
    postScout(&scoutBreak);
    switch (mode) {
    default:
        rgTrace(&traceInfo, s_breakDone, s_none);
        break;
    case 1:
        rgTrace(&traceInfo, s_breakDone, s_waitShort);
        waitTicks(50);
        break;
    case 2:
        rgTrace(&traceInfo, s_breakDone, s_waitIdle);
        if (waitForScout(200))
            resetScout(s_breakCaller);
        break;
    }
}

int requestScout(const char *caller, int scout)
{
    if (!zfsc_scout_isrequest(scout)) {
        rgTrace(&traceWarning, s_noRequest, caller ? caller : s_none, scoutName(scout));
        return 0;
    }
    if (zfsc_scout_running()) {
        rgTrace(&traceWarning, s_isRunning, caller ? caller : s_none, scoutName(scout), scoutName(activeScout));
        return 0;
    }
    int active = activeScout;
    if (scout < active) {
        rgTrace(&traceDebug, s_isLess, caller ? caller : s_none, scoutName(scout), scoutName(active));
        return 0;
    }
    setScout(caller, scout);
    return 1;
}
