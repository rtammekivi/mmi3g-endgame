/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CGPathStepperSpline4moveEPi=0x08d00e6c _ZN19CGPathStepperSpline7advanceE12CGFixedValue=0x08d00d14 _ZNK19CGPathStepperSpline6scaledEii=0x08d00e18 */
#include "CGPathStepperSpline.h"

static inline int separation(int from, int to)
{
    int difference = from - to;
    return difference < 0 ? -difference : difference;
}

int CGPathStepperSpline::move(int *)
{
    CGFixedValue offset = m_position.m_offset;
    CGPathPoint origin(m_position.x(), m_position.y());
    int distance = 1;
    CGFixedValue length = scaled(m_position.m_index, distance);
    int step = length.rounded();
    int increment = step;
    if (step == 0)
        step = length.sign();
    int lower = 0;
    int highest = step;
    int isBisecting = 0;
    int upper = step;
    CGSplinePosition start = m_position;
    CGSplinePosition nearest = m_position;
    CGPathPoint delta;
    int extensions = 0;
    do {
        advance(CGFixedValue(step));
        update();
        delta.m_x = separation(origin.m_x, m_position.x());
        delta.m_y = separation(origin.m_y, m_position.y());
        if (delta.m_x > 1 || delta.m_y > 1) {
            isBisecting = 1;
            upper = step;
            step = (lower + step) / 2;
            nearest = m_position;
            m_position = start;
        } else if (delta.m_x == 0 && delta.m_y == 0) {
            if (lower == upper) {
                if (isBisecting)
                    break;
                lower = highest;
                upper = highest + increment;
                highest = upper;
                step = (lower + upper) / 2;
                extensions++;
                if (extensions > 3)
                    break;
            } else {
                lower = step;
                m_position = start;
                if (!isBisecting) {
                    distance++;
                    step = scaled(m_position.m_index, distance).rounded();
                } else {
                    step = (upper + step) / 2;
                }
                upper = step;
            }
        } else {
            nearest = m_position;
            break;
        }
    } while ((delta.m_x == 0 && delta.m_y == 0) || delta.m_x > 1 || delta.m_y > 1);
    if (upper - lower <= 1)
        m_position = nearest;
    return offset != m_position.m_offset;
}
