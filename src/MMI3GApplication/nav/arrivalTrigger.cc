/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

struct SManeuverState {
    char m_0[644];
    int m_phase;
    int m_648[3];
    short m_id;
};

class CRouteWay {
public:
    char m_0[888];
};

extern int lastArrival __asm__("d_09a32ed0");
extern short lastManeuver __asm__("d_09a32ed4");
extern int maneuverArrival __asm__("d_09a32ed8");
extern const char *const phaseNames[] __asm__("d_09a32ee0");

extern const char s_trigger1[] __asm__("s_09466810");
extern const char s_trigger2[] __asm__("s_09466858");

int isActive(const SManeuverState *state) __asm__("FUN_0821e930");
void readWay(CRouteWay *way) __asm__("FUN_08ecdb84");
int checkWay(const CRouteWay *way) __asm__("FUN_08ecce40");
int arrivalTime(const CRouteWay *way) __asm__("FUN_08ecf7fc");
int triggerPort(int id) __asm__("FUN_08ea1dc4");
int sendTrigger(int port, const void *data, int size) __asm__("FUN_08ea2890");
void triggerArrival(void *unused, const SManeuverState *state) __asm__("FUN_082bb480");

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
