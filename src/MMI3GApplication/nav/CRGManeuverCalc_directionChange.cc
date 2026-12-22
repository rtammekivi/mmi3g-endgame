/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: abs=0x0804cdac */
#include "CRGManeuverCalc.h"

extern "C" int abs(int value);
void rgTrace(void *ctx, const char *format, ...) __asm__("FUN_08e832b0");
int getAngleDistance(int angle, int other) __asm__("FUN_08e80d30");
extern char g_guidanceTrace[] __asm__("d_09cb7b44");
extern const char s_intersectionZoom[] __asm__("s_0945bcbc");

void CRGManeuverCalc::setDirectionChange(const CRGJunction *junction, CRGManeuver *maneuver)
{
    int leftDistance = 0;
    int rightDistance = 0;
    int leftAngle = 0;
    int rightAngle = 0;
    short other = 0;

    setAction(maneuver, 2);
    maneuver->m_direction = junction->m_direction;
    if (junction->m_turnRoads) {
        for (int i = 0; i < junction->m_vectors; i++) {
            const int angle = maneuver->m_turns.at(i)->m_angle;
            int distance = getAngleDistance(angle, junction->m_signedAngle);
            if (maneuver->m_turns.at(i)->m_isRight) {
                if ((rightDistance == 0 || distance < rightDistance) != 0) {
                    rightDistance = distance;
                    rightAngle = angle;
                }
            } else if ((leftDistance == 0 || distance < leftDistance) != 0) {
                leftDistance = distance;
                leftAngle = angle;
            }
        }
        if (junction->m_direction == 1)
            other = abs(rightAngle);
        else
            other = abs(leftAngle);
    }
    switch (junction->m_turnRoads) {
    case 0:
        if (junction->m_angle > 134) {
            if (junction->m_isWide)
                maneuver->m_sharpness = 2;
        } else if (junction->m_angle <= 59 && !junction->m_isStraight)
            maneuver->m_sharpness = 1;
        else if (junction->m_angle <= 34)
            maneuver->m_sharpness = 1;
        break;
    case 1:
        if (junction->m_turnIndex) {
            if ((junction->m_isWide || junction->m_isNarrow) && junction->m_angle > 100)
                maneuver->m_sharpness = 2;
        } else {
            if ((unsigned short)(junction->m_angle - 80) <= 20 && (unsigned short)(other - 50) > 80)
                break;
            if (junction->m_angle > 100)
                break;
            if (other > 130) {
                if (junction->m_angle <= 59)
                    maneuver->m_sharpness = 1;
                if (other > junction->m_angle * 2 + 15)
                    break;
            }
            maneuver->m_sharpness = 1;
        }
        break;
    case 2:
        if (junction->m_turnIndex == 0)
            maneuver->m_sharpness = 1;
        else if (junction->m_turnIndex == 1)
            maneuver->m_sharpness = 3;
        else if (junction->m_turnIndex == 2)
            maneuver->m_sharpness = 2;
        break;
    default:
        if (junction->m_turnIndex == 0)
            maneuver->m_sharpness = 1;
        else if (junction->m_turnIndex == junction->m_turnRoads)
            maneuver->m_sharpness = 2;
        else {
            maneuver->m_sharpness = 4;
            maneuver->m_turnNumber = junction->m_turnRoads - junction->m_turnIndex + 1;
        }
    }
    if ((m_hasZoom || m_zoomLinks) && junction->m_exits > 1 && junction->m_turnRoads) {
        maneuver->m_way.m_hasIntersectionZoom = true;
        rgTrace(g_guidanceTrace, s_intersectionZoom);
    }
}
