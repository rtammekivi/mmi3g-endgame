/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

struct SPriority;

struct SAnnouncementDistances {
    int m_0[4];
    int m_nextDistance;
    int m_20;
    int m_earlyDistance;
};

struct SManeuverState {
    char m_0[644];
    int m_phase;
    int m_648[3];
    short m_id;
    char m_662[806];
    SAnnouncementDistances m_distances;
    char m_1496[1828];
    int m_exitDistance;
};

class CRouteWay {
public:
    char m_0[888];
};

struct SArrivalMessage {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28[63];
};

struct SNavSettings {
    int m_0[8];
    int m_mode;
};

extern int lastArrival __asm__("d_09a32ed0");
extern short lastManeuver __asm__("d_09a32ed4");
extern int maneuverArrival __asm__("d_09a32ed8");
extern int lastSum __asm__("d_09a32edc");
extern const char *const phaseNames[] __asm__("d_09a32ee0");
extern int currentDistance __asm__("d_09cafe54");
extern SNavSettings navSettings __asm__("d_09a5b274");

extern const char s_changed[] __asm__("s_09466700");
extern const char s_cutError[] __asm__("s_09466718");
extern const char s_sentOk[] __asm__("s_0946672c");
extern const char s_sentFail[] __asm__("s_09466748");
extern const char s_updated[] __asm__("s_0946676c");
extern const char s_trigger1[] __asm__("s_09466810");
extern const char s_trigger2[] __asm__("s_09466858");

int isActive(const SManeuverState *state) __asm__("FUN_0821e930");
int getSpeed(int *a, int *b) __asm__("FUN_08262b8c");
SPriority *priorityOf(const SManeuverState *state) __asm__("FUN_082ad9b8");
SPriority *spokenPriority(const SManeuverState *state) __asm__("FUN_082ad9ca");
int isPriority(const SPriority *priority, int value) __asm__("FUN_0828b5a4");
void readWay(CRouteWay *way) __asm__("FUN_08ecdb84");
int checkWay(const CRouteWay *way) __asm__("FUN_08ecce40");
int cutWay(CRouteWay *way, int distance) __asm__("FUN_08ecfb84");
int arrivalTime(const CRouteWay *way) __asm__("FUN_08ecf7fc");
void *maneuverTarget(const SManeuverState *state) __asm__("FUN_082a41f8");
int targetOffset(void *target) __asm__("FUN_0828c400");
int sendMessage(int *status, const SArrivalMessage *msg) __asm__("FUN_082d1f18");
int triggerPort(int id) __asm__("FUN_08ea1dc4");
int sendTrigger(int port, const void *data, int size) __asm__("FUN_08ea2890");
void sendArrival(void *unused, const SManeuverState *state, int force) __asm__("FUN_082bb208");
void triggerArrival(void *unused, const SManeuverState *state) __asm__("FUN_082bb480");

static inline int hasDist(int dist)
{
    if (dist)
        return 1;
    return 0;
}

static inline int isDone(const SManeuverState *state, int step)
{
    return isPriority(priorityOf(state), step) || isPriority(spokenPriority(state), step);
}

void sendArrival(void *unused, const SManeuverState *state, int force)
{
    CRouteWay way;
    SArrivalMessage msg;
    int a;
    int b;
    int status;
    int arrival = -1;
    int dist = 0;
    int remaining = 0;
    if (!isActive(state) || state->m_phase <= 1)
        return;
    if (getSpeed(&a, &b) && a + b != lastSum) {
        lastSum = a + b;
        rgTrace(&traceInfo, s_changed);
    } else if (!force && state->m_id == lastManeuver) {
        return;
    }
    {
        const SAnnouncementDistances &d1 = state->m_distances;
        if (d1.m_earlyDistance < currentDistance && !isDone(state, 2)) {
            dist = d1.m_earlyDistance;
        } else {
            const SAnnouncementDistances &d2 = state->m_distances;
            if (d2.m_nextDistance < currentDistance && !isDone(state, 4))
                dist = d2.m_nextDistance;
        }
    }
    if (dist) {
        readWay(&way);
        if (cutWay(&way, currentDistance - dist)) {
            rgTrace(&traceInfo, s_cutError);
        } else {
            arrival = arrivalTime(&way);
            remaining = dist - state->m_exitDistance;
            if (navSettings.m_mode != 1)
                remaining += targetOffset(maneuverTarget(state));
            msg.m_12 = arrival;
            msg.m_0 = 0;
            msg.m_4 = 234;
            msg.m_8 = 0;
            msg.m_16 = remaining;
            msg.m_20 = state->m_id;
            msg.m_24 = 0;
            if (sendMessage(&status, &msg))
                rgTrace(&traceDebug, s_sentOk, arrival, remaining, state->m_id);
            else
                rgTrace(&traceDebug, s_sentFail, arrival, remaining, state->m_id);
        }
    }
    lastManeuver = state->m_id;
    if (hasDist(dist)) {
        if (arrival != maneuverArrival) {
            rgTrace(&traceInfo, s_updated, arrival, remaining, dist, state->m_id);
            maneuverArrival = arrival;
        }
    }
}

void triggerArrival(void *unused, const SManeuverState *state)
{
    CRouteWay way;
    if (isActive(state) && state->m_phase > 1 && lastManeuver == state->m_id) {
        readWay(&way);
        if (!checkWay(&way)) {
            int arrival = arrivalTime(&way);
            int rest = arrival - maneuverArrival;
            if (rest <= 2500) {
                if (rest >= 0) {
                    lastArrival = rest;
                    sendTrigger(triggerPort(22), &rest, sizeof(rest));
                    rgTrace(&traceInfo, s_trigger1, rest, arrival, maneuverArrival, lastManeuver, phaseNames[state->m_phase]);
                } else if (lastArrival - rest > 5000) {
                    lastArrival = rest;
                    sendTrigger(triggerPort(22), &rest, sizeof(rest));
                    rgTrace(&traceInfo, s_trigger2, rest, arrival, maneuverArrival, lastManeuver, phaseNames[state->m_phase]);
                }
            }
        }
    }
}
