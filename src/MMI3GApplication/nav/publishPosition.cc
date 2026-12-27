/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CRouteWayC1Ei=0x082cc280 */
#include "rgTrace.h"

int optimizerState() __asm__("FUN_0829d5f4");

class CGuidanceWay {
public:
    CGuidanceWay()
    {
        if (optimizerState() > 5)
            openCurrent();
        else
            init();
    }
    ~CGuidanceWay() { close(); }

    void init() __asm__("FUN_08eccc1c");
    void close() __asm__("FUN_08eccc4c");
    void openCurrent() __asm__("FUN_08ecdb84");
    void open(int kind, int length) __asm__("FUN_08eccf10");
    void saveCurrent() __asm__("FUN_08ecdb10");
    int check() __asm__("FUN_08ecce40");
    int remaining() __asm__("FUN_08ecd3c8");
    void setRemaining(int distance) __asm__("FUN_08ecced0");

private:
    int m_0[222];
};

struct SWayInfo {
    int m_0[4];
    int m_state;
};

class CRouteWay {
public:
    CRouteWay(int way);

    SWayInfo *info() __asm__("FUN_082cc410");
    void store(int way) __asm__("FUN_082cc2c0");

    int m_0[8];
};

struct SRouteWork;

enum {
    MODE_WAITING = 7,
    MODE_CALCULATED = 12,
    PHASE_OFFROAD = 3
};

extern int guidancePhase __asm__("d_09cb8888");
extern int destination __asm__("d_09cb888c");
extern int savedDistance __asm__("d_09cb8884");
extern int currentElement __asm__("d_09cafe60");
extern signed char scoutOkCount __asm__("d_09cb88ad");
extern SRouteWork routeWork __asm__("d_09cb0424");
extern const char s_mainLoop[] __asm__("s_09462a68");
extern const char s_positionFailed[] __asm__("s_09462a7c");

void publishWay(CGuidanceWay *way, SWayInfo *info) __asm__("FUN_081fcd64");
void publishDestination(int *destination) __asm__("FUN_081fcda0");
int writeWayPosition(CGuidanceWay *way) __asm__("FUN_082b04d0");
int updateWayPositions(CGuidanceWay *way) __asm__("FUN_082b032c");
int isWorkPending(SRouteWork *work) __asm__("FUN_082a17f8");
void setNrmReason(const char *reason) __asm__("FUN_082a2368");
void clearNrm(const char *reason) __asm__("FUN_082a1e48");
int offroadLength() __asm__("FUN_082b3f5c");
void resetWay(CGuidanceWay *way) __asm__("FUN_082b0624");
void publishGuidanceWay(CGuidanceWay *way, int hasDestination) __asm__("FUN_082b044c");
void publishPosition() __asm__("FUN_082b063c");

void publishGuidanceWay(CGuidanceWay *way, int hasDestination)
{
    way->saveCurrent();
    if (way) {
        CRouteWay current(3);
        if (current.info()->m_state) {
            publishWay(way, current.info());
            current.info()->m_state = 0;
            current.store(3);
        }
        if (hasDestination)
            publishDestination(&destination);
    }
}

void publishPosition()
{
    CGuidanceWay way;
    int result;
    if (optimizerState() == MODE_CALCULATED) {
        writeWayPosition(&way);
        publishGuidanceWay(&way, updateWayPositions(&way));
        if (currentElement > 2) {
            if (scoutOkCount)
                scoutOkCount = 0;
            if (!isWorkPending(&routeWork))
                setNrmReason(s_mainLoop);
            clearNrm(s_mainLoop);
        }
    } else if (guidancePhase == PHASE_OFFROAD && savedDistance >= 0) {
        way.open(0, savedDistance);
        resetWay(&way);
    } else if (optimizerState() == MODE_WAITING) {
        way.openCurrent();
        result = way.check();
        if (result < 0)
            rgTrace(&traceInfo, s_positionFailed, result);
        int remaining = way.remaining();
        writeWayPosition(&way);
        result = updateWayPositions(&way);
        way.setRemaining(remaining);
        publishGuidanceWay(&way, result);
    } else if (!optimizerState()) {
        resetWay(0);
    } else if (offroadLength() > 60) {
        resetWay(0);
    } else if (optimizerState() > 9) {
        if (way.check() < 0) {
            writeWayPosition(&way);
            publishGuidanceWay(&way, updateWayPositions(&way));
        }
    }
}
