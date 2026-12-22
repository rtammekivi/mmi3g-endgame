/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
struct SManeuverState {
    char m_0[1504];
    int m_action;
    int m_1508;
    int m_side;
    char m_1516[1732];
    int m_element;
};

struct SGuidanceTimes {
    int m_0[7];
    int m_heading;
};

struct CRGRouteList;

extern SGuidanceTimes guidanceTimes __asm__("d_09cb7c9c");

int isSignpostAnnounced(const SManeuverState *state) __asm__("FUN_082a41c0");
CRGRouteList *routeList() __asm__("FUN_0829908c");
int isTurnOff(CRGRouteList *list, int index) __asm__("FUN_0829853c");
int isPassable(CRGRouteList *list, int index) __asm__("FUN_082985bc");
int distanceBetween(const SManeuverState *first, const SManeuverState *second) __asm__("FUN_0828be7c");
void readDoubleTurn(const SManeuverState *first, const SManeuverState *second, int *announcement) __asm__("FUN_082a4d78");

short normalHeading(short heading) __asm__("FUN_082c2ff8");
void speakAll(int announcement, int second, int third, int fourth, int fifth) __asm__("FUN_082a60a8");
void speakDirection() __asm__("FUN_082b08cc");

void readDoubleTurn(const SManeuverState *first, const SManeuverState *second, int *announcement)
{
    if (second && isSignpostAnnounced(second) && first->m_action == 2 && second->m_action == 2) {
        int limit;
        if (isTurnOff(routeList(), first->m_element) || isPassable(routeList(), first->m_element))
            limit = 430;
        else
            limit = 100;
        if (distanceBetween(first, second) <= limit) {
            switch (first->m_side) {
            case 1:
                if (second->m_side == 2)
                    *announcement = 34;
                break;
            case 2:
                if (second->m_side == 1)
                    *announcement = 35;
                break;
            }
        }
    }
}

void speakDirection()
{
    int heading = guidanceTimes.m_heading;
    while (heading > 180)
        heading -= 360;
    if (heading < 0)
        heading = -heading;
    if (heading <= 15) {
        speakAll(27, 0, 0, 0, (short)guidanceTimes.m_heading);
        return;
    } else {
        int north = normalHeading(-guidanceTimes.m_heading);
        int hour = (north + 15) / 30 + 4;
        if (hour > 15)
            hour -= 12;
        if (hour == 4)
            speakAll(27, 0, 0, 0, (short)north);
        else
            speakAll(26, 0, hour, 0, (short)north);
    }
}
