/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

extern int currentDistance __asm__("d_09cafe54");
extern int offroadDistance __asm__("d_09cb8884");
extern signed char turnAroundWidth __asm__("d_09cb88ae");
extern char isTurnAroundWidened __asm__("d_098749b5");
extern const char s_airDistance[] __asm__("s_0945fd30");
extern const char s_coexistence[] __asm__("s_0945fd54");
extern const char s_onlyFirstLayer[] __asm__("s_0945fd78");
extern const char s_widened[] __asm__("s_0945fd94");

int layerFlags(void *layer) __asm__("FUN_08ecd79c");
void *layerData(int layer) __asm__("FUN_08ecfe04");
int currentSpeed() __asm__("FUN_0829d4d4");
void predictDistance(unsigned int scout, unsigned int *seconds, unsigned int *distance) __asm__("FUN_082a1a10");

void predictDistance(const unsigned int scout, unsigned int *seconds, unsigned int *const distance)
{
    *seconds = 3;
    int routeDistance = currentDistance;
    *distance = routeDistance;
    if (!routeDistance) {
        rgTrace(&traceInfo, s_airDistance, offroadDistance);
        *distance = offroadDistance * 3 / 2;
    }
    if (scout > 2)
        *seconds = 5;
    if (*distance > 10000)
        *seconds += 1;
    if (*distance > 30000)
        *seconds += 1;
    if (scout <= 2) {
        *seconds += *distance / 300000;
        rgTrace(&traceInfo, s_coexistence);
    } else if (*distance > 100000 && !((layerFlags(layerData(3)) >> 1) & 1)) {
        rgTrace(&traceInfo, s_onlyFirstLayer);
        if (scout > 3)
            *seconds += *distance / 100000;
        else
            *seconds += *distance / 200000;
    } else {
        *seconds += *distance / 50000;
    }
    if (currentSpeed() > 40)
        *seconds += 1;
    if (currentSpeed() > 70)
        *seconds += 2;
    if (*seconds > 20)
        *seconds = 20;
    if (scout > 1 && *seconds <= 4)
        *seconds = 5;
    *seconds += 2;
    if (turnAroundWidth > 0 && isTurnAroundWidened) {
        *seconds += 10;
        if (turnAroundWidth > 1)
            *seconds += 20;
        rgTrace(&traceInfo, s_widened, turnAroundWidth, *seconds);
    }
    *distance = *seconds * currentSpeed() * 1000 / 3600;
}
