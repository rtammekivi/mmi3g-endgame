/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CRGManeuverCalc.h"
#include "rgTrace.h"

int abs(int value) __asm__("FUN_0804cdac");

extern const char s_vectorAtZero[] __asm__("s_0945be24");

void CRGManeuverCalc::countExits(const CRGJunction *junction, CRGManeuver *maneuver)
{
    short i;
    short exits;
    short roads;
    short turnOffs;
    maneuver->m_state = 4;
    maneuver->m_direction = junction->m_isRight ? 2 : 1;
    maneuver->m_sharpness = 0;
    exits = 0;
    roads = 0;
    turnOffs = 0;
    for (i = 0; i < junction->m_vectors; i++) {
        const CRGJunctionVector &vector = m_vectors[i];
        if (vector.isRoad()) {
            if (vector.m_distance == m_exitDistance) {
                roads++;
                abs(vector.m_angle);
                if (junction->m_isRight) {
                    if (vector.isTurnOff())
                        turnOffs++;
                } else if (!vector.isTurnOff())
                    turnOffs++;
            } else if (!vector.isAgainstOneWay()) {
                bool isKnown = false;
                for (short j = 0; j < i; j++) {
                    const CRGJunctionVector &other = m_vectors[j];
                    if (!other.isAgainstOneWay() && vector.m_distance == other.m_distance) {
                        isKnown = true;
                        break;
                    }
                }
                if (isKnown)
                    continue;
                if (vector.m_distance == 0 && !vector.isEntry()) {
                    if (junction->m_isRight && vector.isTurnOff())
                        continue;
                    if (!junction->m_isRight && !vector.isTurnOff())
                        continue;
                }
                if (vector.m_distance < m_exitDistance) {
                    if (vector.m_distance == 0)
                        rgTrace(&traceInfo, s_vectorAtZero, vector.m_link);
                    else
                        exits++;
                }
            }
        }
    }
    switch (roads) {
    case 0:
        break;
    case 1:
        if (turnOffs != 0)
            maneuver->m_sharpness = 2;
        else
            maneuver->m_sharpness = 1;
        break;
    case 2:
        if (turnOffs == 0)
            maneuver->m_sharpness = 1;
        else if (turnOffs == 1)
            maneuver->m_sharpness = 3;
        else if (turnOffs == 2)
            maneuver->m_sharpness = 2;
        break;
    default:
        if (turnOffs == 0)
            maneuver->m_sharpness = 1;
        else if (turnOffs == roads)
            maneuver->m_sharpness = 2;
        else {
            maneuver->m_sharpness = 4;
            maneuver->m_turnNumber = roads - turnOffs + 1;
        }
        break;
    }
    maneuver->m_exit = exits;
}
