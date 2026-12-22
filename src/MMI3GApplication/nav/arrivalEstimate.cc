/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

class CRouteWay {
public:
    char m_0[888];
};

struct SManeuver {
    char m_0[644];
    int m_phase;
    int m_648[3];
    short m_id;
    char m_662[814];
    int m_firstDistance;
    int m_lastDistance;
    int m_nextDistance;
    int m_1488;
    int m_earlyDistance;
    char m_1496[1900];
    int m_exitDistance;
};

struct SPriority;

extern SManeuver *maneuvers[] __asm__("d_09cc74e0");
extern int currentDistance __asm__("d_09cafe54");
extern short lastManeuver __asm__("d_09a32e8a");
extern int lastPhase __asm__("d_09a32e8c");
extern int lastArrival __asm__("d_09a32e90");
extern const char s_arrival[] __asm__("s_094646b4");

int isActive(const SManeuver *maneuver) __asm__("FUN_0821e930");
void readWay(CRouteWay *way) __asm__("FUN_08ecdb84");
int checkWay(CRouteWay *way) __asm__("FUN_08ecce40");
int arrivalTime(const CRouteWay *way) __asm__("FUN_08ecf7fc");
int cutWay(CRouteWay *way, int distance) __asm__("FUN_08ecfb84");
SPriority *priorityOf(SManeuver *maneuver) __asm__("FUN_0828c430");
SPriority *spokenPriority(SManeuver *maneuver) __asm__("FUN_082ad9dc");
int isPriority(const SPriority *priority, int value) __asm__("FUN_0828b5a4");
int timeToNextAnnouncement() __asm__("FUN_082b5a98");

static inline int isDone(SManeuver *maneuver, int step)
{
    return isPriority(priorityOf(maneuver), step) || isPriority(spokenPriority(maneuver), step);
}

static inline int phaseAfter(int phase, int *isNext)
{
    *isNext = 0;
    switch (phase) {
    case 1:
        return 2;
    case 2:
        return 3;
    case 3:
        return 4;
    case 4:
        return 5;
    case 5:
        *isNext = 1;
        return 1;
    }
    return 0;
}

int timeToNextAnnouncement()
{
    int index = 1;
    SManeuver *maneuver = maneuvers[index];
    if (!isActive(maneuver))
        return -1;
    CRouteWay way;
    readWay(&way);
    if (checkWay(&way) < 0)
        return -2;
    int arrival = arrivalTime(&way);
    if (lastPhase != maneuver->m_phase || lastManeuver != maneuver->m_id) {
        int phase = maneuver->m_phase;
        int start = -1;
        int next;
        do {
            next = -1;
            switch (phase) {
            case 0:
            case 6:
                return -3;
            case 1:
                if (!isDone(maneuver, 1) && start > maneuver->m_firstDistance)
                    next = start;
                break;
            case 2:
                if (!isDone(maneuver, 2))
                    next = maneuver->m_earlyDistance;
                break;
            case 3:
                if (!isDone(maneuver, 4))
                    next = maneuver->m_nextDistance;
                break;
            case 4:
                if (!isDone(maneuver, 8))
                    next = maneuver->m_lastDistance;
                break;
            }
            if (next < 0 || next > currentDistance) {
                int isNext;
                phase = phaseAfter(phase, &isNext);
                if (!phase)
                    break;
                if (isNext) {
                    index++;
                    start = maneuver->m_exitDistance;
                    maneuver = maneuvers[index];
                }
                next = -1;
            }
        } while (next < 0 && isActive(maneuver));
        if (next < 0)
            return -3;
        cutWay(&way, currentDistance - next);
        lastArrival = arrivalTime(&way);
        rgTrace(&traceInfo, s_arrival, currentDistance, next, maneuver->m_phase, arrival, lastArrival);
        lastPhase = maneuver->m_phase;
        lastManeuver = maneuver->m_id;
    }
    return arrival - lastArrival;
}
