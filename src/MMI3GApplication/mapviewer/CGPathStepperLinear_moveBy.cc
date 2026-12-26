/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN19CGPathStepperLinear4nextEv=0x08d01a70 _ZN19CGPathStepperLinear8previousEv=0x08d01c04 _ZNK17CGPathStepperBase6isTurnEii=0x08d01f20 */
#include "CGPathStepperLinear.h"

extern const char s_0982e594[] __asm__("s_0982e594");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
float sineOf(short angle) __asm__("FUN_08cf94bc");
float cosineOf(short angle) __asm__("FUN_08cf950c");

void CGPathStepperLinear::moveBy(const CGFloatValue &deltaX, const CGFloatValue &deltaY, int isAngleKept)
{
    if (m_pointCount <= 1)
        hbAssertFailed(765, s_0982e594);
    CGFloatValue x(deltaX);
    CGFloatValue y(deltaY);
    int startAngle = m_position.m_correctedAngle;
    unsigned short &correctedAngle = m_position.m_correctedAngle;
    CGFloatValue excess(0.0f);
    while ((x != CGFloatValue(0) || y != CGFloatValue(0)) != 0) {
        const CGPathPoint *from = point(m_position.m_index);
        const CGPathPoint *to = point(m_position.m_index + 1);
        switch (m_position.m_direction) {
        case 0:
            excess = CGFloatValue(0.0f);
            if (x < CGFloatValue(0.0f)) {
                if (from && m_position.m_index > 0)
                    excess = CGFloatValue(from->m_x) - (m_position.m_point.m_x + x);
            } else {
                if (to && m_position.m_index < m_pointCount - 2)
                    excess = (m_position.m_point.m_x + x) - CGFloatValue(to->m_x);
            }
            if (excess > CGFloatValue(0.0f)) {
                CGFloatValue slope(cosineOf(m_position.m_angle));
                if (x < CGFloatValue(0.0f)) {
                    if (slope != CGFloatValue(0.0f))
                        excess = -(excess / slope);
                    else
                        excess = -excess;
                    m_position.m_index--;
                    previous();
                } else {
                    if (slope != CGFloatValue(0.0f))
                        excess = excess / slope;
                    m_position.m_index++;
                    next();
                }
                x = excess * CGFloatValue(cosineOf(m_position.m_angle));
                y = -(excess * CGFloatValue(sineOf(m_position.m_angle)));
            } else {
                m_position.m_point.m_x = m_position.m_point.m_x + x;
                const CGPathPoint *origin = point(m_position.m_index);
                if (origin) {
                    CGFloatValue product = CGFloatValue(m_position.m_deltaY) * (m_position.m_point.m_x - CGFloatValue(origin->m_x));
                    m_position.m_point.m_y = CGFloatValue(origin->m_y) + product / CGFloatValue(m_position.m_deltaX);
                }
                x = y = CGFloatValue(0.0f);
            }
            break;
        case 1:
            excess = CGFloatValue(0.0f);
            if (y > CGFloatValue(0.0f)) {
                if (from && m_position.m_index > 0)
                    excess = (m_position.m_point.m_y + y) - CGFloatValue(from->m_y);
            } else {
                if (to && m_position.m_index < m_pointCount - 2)
                    excess = CGFloatValue(to->m_y) - (m_position.m_point.m_y + y);
            }
            if (excess > CGFloatValue(0.0f)) {
                CGFloatValue slope(sineOf(m_position.m_angle));
                if (y > CGFloatValue(0.0f)) {
                    if (slope != CGFloatValue(0.0f))
                        excess = -(excess / slope);
                    else
                        excess = -excess;
                    m_position.m_index--;
                    previous();
                } else {
                    if (slope != CGFloatValue(0.0f))
                        excess = excess / slope;
                    m_position.m_index++;
                    next();
                }
                x = excess * CGFloatValue(cosineOf(m_position.m_angle));
                y = -(excess * CGFloatValue(sineOf(m_position.m_angle)));
            } else {
                m_position.m_point.m_y = m_position.m_point.m_y + y;
                const CGPathPoint *origin = point(m_position.m_index);
                if (origin) {
                    CGFloatValue product = CGFloatValue(m_position.m_deltaX) * (m_position.m_point.m_y - CGFloatValue(origin->m_y));
                    m_position.m_point.m_x = CGFloatValue(origin->m_x) + product / CGFloatValue(m_position.m_deltaY);
                }
                x = y = CGFloatValue(0.0f);
            }
            break;
        case 2:
            excess = CGFloatValue(0.0f);
            if (x > CGFloatValue(0.0f)) {
                if (from && m_position.m_index > 0)
                    excess = (m_position.m_point.m_x + x) - CGFloatValue(from->m_x);
            } else {
                if (to && m_position.m_index < m_pointCount - 2)
                    excess = CGFloatValue(to->m_x) - (m_position.m_point.m_x + x);
            }
            if (excess > CGFloatValue(0.0f)) {
                CGFloatValue slope(cosineOf(m_position.m_angle));
                if (x > CGFloatValue(0.0f)) {
                    if (slope != CGFloatValue(0.0f))
                        excess = excess / slope;
                    m_position.m_index--;
                    previous();
                } else {
                    if (slope != CGFloatValue(0.0f))
                        excess = -(excess / slope);
                    else
                        excess = -excess;
                    m_position.m_index++;
                    next();
                }
                x = excess * CGFloatValue(cosineOf(m_position.m_angle));
                y = -(excess * CGFloatValue(sineOf(m_position.m_angle)));
            } else {
                m_position.m_point.m_x = m_position.m_point.m_x + x;
                const CGPathPoint *origin = point(m_position.m_index);
                if (origin) {
                    CGFloatValue product = CGFloatValue(m_position.m_deltaY) * (m_position.m_point.m_x - CGFloatValue(origin->m_x));
                    m_position.m_point.m_y = CGFloatValue(origin->m_y) + product / CGFloatValue(m_position.m_deltaX);
                }
                x = y = CGFloatValue(0.0f);
            }
            break;
        case 3:
            excess = CGFloatValue(0.0f);
            if (y < CGFloatValue(0.0f)) {
                if (from && m_position.m_index > 0)
                    excess = CGFloatValue(from->m_y) - (m_position.m_point.m_y + y);
            } else {
                if (to && m_position.m_index < m_pointCount - 2)
                    excess = (m_position.m_point.m_y + y) - CGFloatValue(to->m_y);
            }
            if (excess > CGFloatValue(0.0f)) {
                CGFloatValue slope(sineOf(m_position.m_angle));
                if (y < CGFloatValue(0.0f)) {
                    if (slope != CGFloatValue(0.0f))
                        excess = excess / slope;
                    m_position.m_index--;
                    previous();
                } else {
                    if (slope != CGFloatValue(0.0f))
                        excess = -(excess / slope);
                    else
                        excess = -excess;
                    m_position.m_index++;
                    next();
                }
                x = excess * CGFloatValue(cosineOf(m_position.m_angle));
                y = -(excess * CGFloatValue(sineOf(m_position.m_angle)));
            } else {
                m_position.m_point.m_y = m_position.m_point.m_y + y;
                const CGPathPoint *origin = point(m_position.m_index);
                if (origin) {
                    CGFloatValue product = CGFloatValue(m_position.m_deltaX) * (m_position.m_point.m_y - CGFloatValue(origin->m_y));
                    m_position.m_point.m_x = CGFloatValue(origin->m_x) + product / CGFloatValue(m_position.m_deltaY);
                }
                x = y = CGFloatValue(0.0f);
            }
            break;
        }
    }
    if (isAngleKept && !isTurn(startAngle, correctedAngle))
        correctedAngle = startAngle;
}
