/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CGPathStepperSpline9moveLabelERK9CGPathBoxiP11CGPathPointPth=0x08d01318 _ZN19CGPathStepperSpline7advanceE12CGFixedValue=0x08d00d14 _ZNK19CGPathStepperSpline6scaledEii=0x08d00e18 _Z15angleDifferenceiiPi=0x08d042ec */
#include "CGPathStepperSpline.h"

extern const char s_0982e534[] __asm__("s_0982e534");
extern int isStepperStuck __asm__("d_09a5ae9c");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
unsigned short angleOf(int x, int y) __asm__("FUN_08cf965c");

#define MAGNITUDE(value) ((value) < 0 ? -(value) : (value))

int CGPathStepperSpline::moveLabel(const CGPathBox &label, int distance, CGPathPoint *point, unsigned short *const angle, unsigned char)
{
    CGFixedValue size[2] = { CGFixedValue(static_cast<unsigned short>(label.m_width)), CGFixedValue(static_cast<unsigned short>(label.m_height)) };
    int wasTurned = m_position.m_turn;
    int reach = distance;
    CGFixedValue step = scaled(m_position.m_index, distance);
    m_position.m_turn = 0;
    CGSplinePosition start = m_position;
    CGSplinePosition nearest = m_position;
    CGFixedValue lower(0);
    CGFixedValue upper(step);
    CGPathPoint origin(m_position.x(), m_position.y());
    CGFixedValue originX = m_position.m_point[0];
    CGFixedValue originY = m_position.m_point[1];
    int width = size[0].rounded();
    width = MAGNITUDE(width);
    int height = size[1].rounded();
    height = MAGNITUDE(height);
    int squaredDistance = distance * distance;
    int isBisecting = 0;
    int isOutside = 0;
    int longest = height >= width ? height : width;
    CGSplinePosition inside;
    int isInside = 0;
    int count = 0;
    int isSearching;
    do {
        count++;
        if (count > 500) {
            isStepperStuck = 1;
            hbAssertFailed(833, s_0982e534);
            break;
        }
        advance(step);
        update();
        int deltaX = m_position.x() - origin.m_x;
        deltaX = MAGNITUDE(deltaX);
        int deltaY = m_position.y() - origin.m_y;
        deltaY = MAGNITUDE(deltaY);
        int longer = deltaY >= deltaX ? deltaY : deltaX;
        int square = deltaX * deltaX + deltaY * deltaY;
        int isTooFar = (square > squaredDistance) | (longer > longest);
        if (isTooFar) {
            isBisecting = 1;
            upper = step;
            step = (upper + lower) / CGFixedValue(2);
            int isNear = (width >= deltaX) & (height >= deltaY);
            if (isNear)
                nearest = m_position;
            m_position = start;
            isOutside = 1;
        } else if (square < squaredDistance) {
            if (isOutside) {
                if (isInside && inside.x() == m_position.x() && inside.y() == m_position.y())
                    break;
            }
            if (deltaX | deltaY) {
                inside = m_position;
                isInside = 1;
            }
            m_position = start;
            lower = step;
            if (!isBisecting) {
                if (!(deltaX | deltaY))
                    reach *= 2;
                else
                    reach++;
                step = scaled(m_position.m_index, reach);
            } else {
                if (upper == lower)
                    break;
                step = (upper + lower) / CGFixedValue(2);
            }
            upper = step;
        } else {
            nearest = m_position;
            isInside = 0;
            break;
        }
        if (reach > 250)
            break;
    } while ((isSearching = upper - lower > CGFixedValue(1) || !isInside));
    if (isInside) {
        m_position = inside;
        m_position.m_turn = 1;
    } else {
        m_position = nearest;
    }
    *point = origin;
    *angle = angleOf((m_position.m_point[0] - originX).fraction(), (originY - m_position.m_point[1]).fraction());
    if (m_correction)
        *angle = m_correction->correct(*angle);
    int difference;
    int isReflex = angleDifference(m_position.m_angle, *angle, &difference);
    m_position.m_angle = *angle;
    while (m_position.m_angle > 359)
        m_position.m_angle -= 360;
    if (difference) {
        if (!isReflex)
            return 1;
        return wasTurned ? 3 : 2;
    }
    return wasTurned ? 5 : 0;
}
