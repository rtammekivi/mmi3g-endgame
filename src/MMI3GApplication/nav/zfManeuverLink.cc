/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc */
#include "navManeuvers.h"

extern "C" void *memset(void *to, int value, unsigned int size);
struct SGuidance {
    int m_0;
    int m_state;
};

extern SGuidance s_guidance __asm__("d_09cb8888");

void *routeState() __asm__("FUN_0829ab84");
int routeMode(void *state, int kind) __asm__("FUN_0829ac84");
int isManeuverHidden(SManeuver *maneuver) __asm__("FUN_0828b50c");
int areFollowsCounted() __asm__("FUN_082b9460");

void linkManeuver(void *self, int index) __asm__("FUN_082c5104");

static inline int isSameAction(const SManeuver *left, const SManeuver *right)
{
    return left->m_action == right->m_action && left->m_turnKind == right->m_turnKind && left->m_5ec == right->m_5ec;
}
void linkManeuver(void *self, int index)
{
    if (!isManeuverActive(s_maneuvers[index]) || s_maneuvers[index]->m_isLinked == -1)
        return;
    memset(&s_maneuvers[index]->m_isLinked, 0, 4);
    if ((s_maneuvers[index]->m_isLongAhead && routeMode(routeState(), 3)) || s_maneuvers[index]->m_isFarAhead) {
        if (!isManeuverHidden(s_maneuvers[index - 1]) && s_maneuvers[index - 1]->m_action != 19) {
            switch (s_maneuvers[index]->m_action) {
            case 2:
                s_maneuvers[index]->m_isLinked = 2;
                s_maneuvers[index]->m_isSameTurn = isSameAction(s_maneuvers[index - 1], s_maneuvers[index]);
                if (s_maneuvers[index - 1]->m_endLength - s_maneuvers[index]->m_startLength <= 79)
                    s_maneuvers[index]->m_isClose = 1;
                if (s_maneuvers[index]->m_isSameTurn && areFollowsCounted() && s_maneuvers[index - 1]->m_followCount != s_maneuvers[index]->m_followCount && s_maneuvers[index]->m_followCount > 1)
                    s_maneuvers[index]->m_isSameTurn = 0;
                break;
            case 5:
            case 7:
            case 11:
            case 12:
            case 13:
            case 16:
            case 17:
            case 18:
            case 19:
                s_maneuvers[index]->m_isLinked = 2;
                if (s_maneuvers[index - 1]->m_endLength - s_maneuvers[index]->m_startLength <= 79)
                    s_maneuvers[index]->m_isClose = 1;
                s_maneuvers[index]->m_isSameTurn = s_maneuvers[index - 1]->m_action == s_maneuvers[index]->m_action && s_maneuvers[index - 1]->m_turnKind == s_maneuvers[index]->m_turnKind && s_maneuvers[index - 1]->m_5ec == s_maneuvers[index]->m_5ec;
                if (s_maneuvers[index]->m_isSameTurn && s_maneuvers[index - 1]->m_followCount != s_maneuvers[index]->m_followCount)
                    s_maneuvers[index]->m_isSameTurn = 0;
                break;
            case 6:
            case 8:
            case 14:
            case 15:
            case 20:
            case 21:
                s_maneuvers[index]->m_isLinked = 2;
                break;
            case 23:
                if (s_guidance.m_state == -3 || s_guidance.m_state == -2)
                    s_maneuvers[index]->m_isLinked = 2;
                break;
            }
        }
    }
}
