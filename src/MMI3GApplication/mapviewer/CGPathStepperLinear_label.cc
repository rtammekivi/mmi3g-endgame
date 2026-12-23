/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN19CGPathStepperLinear4stepERK12CGFloatValue=0x08d01d4c _ZN19CGPathStepperLinear4turnEjitPti=0x08d01f6c _ZN19CGPathStepperLinear6turnToEPti=0x08d01e6c */
#include "CGPathStepperLinear.h"

extern const char s_0982e594[] __asm__("s_0982e594");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
float sineOf(short angle) __asm__("FUN_08cf94bc");
float cosineOf(short angle) __asm__("FUN_08cf950c");
unsigned short getAngle(float x, float y) __asm__("FUN_08cf9714");

int CGPathStepperLinear::moveLabel(const CGPathBox &label, int distance, CGPathPoint *point, unsigned short *const angle,
                                   unsigned char flags)
{
    const CGPathPoint *next = this->point(m_position.m_index + 1);
    if (!next)
        return 6;
    int width = label.m_width;
    int height = label.m_height;
    if (label.m_isRotated) {
        float rotatedWidth = label.m_width * cosineOf(label.m_angle) - label.m_height * sineOf(label.m_angle);
        float rotatedHeight = -(label.m_width * sineOf(label.m_angle) + label.m_height * cosineOf(label.m_angle));
        width = (int)(rotatedWidth + (rotatedWidth > 0 ? 0.5 : -0.5));
        height = (int)(rotatedHeight + (rotatedWidth > 0 ? 0.5 : -0.5));
    }
    CGFloatValue sizeX(width);
    CGFloatValue sizeY(height);
    int result = m_position.m_steps ? 5 : 0;
    m_position.m_steps = 0;
    *point = CGPathPoint(m_position.m_point.m_x.truncated(), m_position.m_point.m_y.truncated());
    if (m_pointCount <= 1)
        hbAssertFailed(376, s_0982e594);
    CGFloatValue excess(0);
    switch (m_position.m_direction) {
    case 0:
        excess = m_position.m_index < m_pointCount - 2 ? (m_position.m_point.m_x + sizeX) - CGFloatValue(next->m_x) : CGFloatValue(0);
        if (excess > CGFloatValue(0.0f)) {
            int startAngle = m_position.m_angle;
            unsigned short startCorrectedAngle = m_position.m_correctedAngle;
            excess /= CGFloatValue(cosineOf(m_position.m_angle));
            CGFloatPoint start = m_position.m_point;
            CGFloatValue length = sizeX * sizeX + sizeY * sizeY;
            CGFloatValue lengthX = sizeX + (sizeX > CGFloatValue(0.0f) ? CGFloatValue(-1.0f) : CGFloatValue(1.0f));
            CGFloatValue lengthY = sizeY + (sizeY > CGFloatValue(0.0f) ? CGFloatValue(-1.0f) : CGFloatValue(1.0f));
            CGFloatValue squaredLength = lengthX * lengthX + lengthY * lengthY;
            m_position.m_steps = CGPathStepperLinear::step(squaredLength) < length;
            *angle = getAngle((m_position.m_point.m_x - start.m_x).value(), (start.m_y - m_position.m_point.m_y).value());
            return turn(flags, startAngle, startCorrectedAngle, angle, result != 0);
        } else {
            int previous = m_position.m_point.m_y.truncated();
            m_position.m_point.m_x = m_position.m_point.m_x + sizeX;
            const CGPathPoint *origin = this->point(m_position.m_index);
            if (origin) {
                CGFloatValue product = CGFloatValue(m_position.m_deltaY) * (m_position.m_point.m_x - CGFloatValue(origin->m_x));
                m_position.m_point.m_y = CGFloatValue(origin->m_y) + product / CGFloatValue(m_position.m_deltaX);
            }
            int moved = m_position.m_point.m_y.truncated() - previous;
            int limit = sizeY.truncated();
            int isAbove = moved > limit;
            int isBelow = moved < limit;
            m_position.m_steps = (sizeY > CGFloatValue(0) && isAbove) || (sizeY > CGFloatValue(0) && isBelow);
            distance++;
            int squaredDistance = distance * distance;
            int extent = sizeX.truncated();
            int isTooFar;
            if ((isTooFar = ((sizeY > CGFloatValue(0) && isAbove) || (sizeY > CGFloatValue(0) && isBelow))
                && squaredDistance < moved * moved + extent * extent)) {
                m_position.m_steps = 1;
                m_position.m_point.m_x -= CGFloatValue(1);
                const CGPathPoint *origin = this->point(m_position.m_index);
                if (origin) {
                    CGFloatValue product = CGFloatValue(m_position.m_deltaY) * (m_position.m_point.m_x - CGFloatValue(origin->m_x));
                    m_position.m_point.m_y = CGFloatValue(origin->m_y) + product / CGFloatValue(m_position.m_deltaX);
                }
            }
        }
        break;
    case 1:
        excess = m_position.m_index < m_pointCount - 2 ? CGFloatValue(next->m_y) - (m_position.m_point.m_y + sizeY) : CGFloatValue(0);
        if (excess > CGFloatValue(0.0f)) {
            int startAngle = m_position.m_angle;
            unsigned short startCorrectedAngle = m_position.m_correctedAngle;
            excess /= CGFloatValue(sineOf(m_position.m_angle));
            CGFloatPoint start = m_position.m_point;
            CGFloatValue length = sizeX * sizeX + sizeY * sizeY;
            CGFloatValue lengthX = sizeX + (sizeX > CGFloatValue(0.0f) ? CGFloatValue(-1.0f) : CGFloatValue(1.0f));
            CGFloatValue lengthY = sizeY + (sizeY > CGFloatValue(0.0f) ? CGFloatValue(-1.0f) : CGFloatValue(1.0f));
            CGFloatValue squaredLength = lengthX * lengthX + lengthY * lengthY;
            m_position.m_steps = CGPathStepperLinear::step(squaredLength) < CGFloatValue(length);
            *angle = getAngle((m_position.m_point.m_x - start.m_x).value(), (start.m_y - m_position.m_point.m_y).value());
            return turn(flags, startAngle, startCorrectedAngle, angle, result != 0);
        } else {
            int previous = m_position.m_point.m_x.truncated();
            m_position.m_point.m_y = m_position.m_point.m_y + sizeY;
            const CGPathPoint *origin = this->point(m_position.m_index);
            if (origin) {
                CGFloatValue product = CGFloatValue(m_position.m_deltaX) * (m_position.m_point.m_y - CGFloatValue(origin->m_y));
                m_position.m_point.m_x = CGFloatValue(origin->m_x) + product / CGFloatValue(m_position.m_deltaY);
            }
            int moved = m_position.m_point.m_x.truncated() - previous;
            int limit = sizeX.truncated();
            int isAbove = moved > limit;
            int isBelow = moved < limit;
            m_position.m_steps = (sizeX > CGFloatValue(0) && isAbove) || (sizeX > CGFloatValue(0) && isBelow);
            distance++;
            int squaredDistance = distance * distance;
            int extent = sizeY.truncated();
            int isTooFar;
            if ((isTooFar = ((sizeX > CGFloatValue(0) && isAbove) || (sizeX > CGFloatValue(0) && isBelow))
                && squaredDistance < moved * moved + extent * extent)) {
                m_position.m_steps = 1;
                m_position.m_point.m_y += CGFloatValue(1);
                const CGPathPoint *origin = this->point(m_position.m_index);
                if (origin) {
                    CGFloatValue product = CGFloatValue(m_position.m_deltaX) * (m_position.m_point.m_y - CGFloatValue(origin->m_y));
                    m_position.m_point.m_x = CGFloatValue(origin->m_x) + product / CGFloatValue(m_position.m_deltaY);
                }
            }
        }
        break;
    case 2:
        excess = m_position.m_index < m_pointCount - 2 ? CGFloatValue(next->m_x) - (m_position.m_point.m_x + sizeX) : CGFloatValue(0);
        if (excess > CGFloatValue(0.0f)) {
            int startAngle = m_position.m_angle;
            unsigned short startCorrectedAngle = m_position.m_correctedAngle;
            excess /= -CGFloatValue(cosineOf(m_position.m_angle));
            CGFloatPoint start = m_position.m_point;
            CGFloatValue length = sizeX * sizeX + sizeY * sizeY;
            CGFloatValue lengthX = sizeX + (sizeX > CGFloatValue(0.0f) ? CGFloatValue(-1.0f) : CGFloatValue(1.0f));
            CGFloatValue lengthY = sizeY + (sizeY > CGFloatValue(0.0f) ? CGFloatValue(-1.0f) : CGFloatValue(1.0f));
            CGFloatValue squaredLength = lengthX * lengthX + lengthY * lengthY;
            m_position.m_steps = CGPathStepperLinear::step(squaredLength) < CGFloatValue(length);
            *angle = getAngle((m_position.m_point.m_x - start.m_x).value(), (start.m_y - m_position.m_point.m_y).value());
            return turn(flags, startAngle, startCorrectedAngle, angle, result != 0);
        } else {
            int previous = m_position.m_point.m_y.truncated();
            m_position.m_point.m_x = m_position.m_point.m_x + sizeX;
            const CGPathPoint *origin = this->point(m_position.m_index);
            if (origin) {
                CGFloatValue product = CGFloatValue(m_position.m_deltaY) * (m_position.m_point.m_x - CGFloatValue(origin->m_x));
                m_position.m_point.m_y = CGFloatValue(origin->m_y) + product / CGFloatValue(m_position.m_deltaX);
            }
            int moved = m_position.m_point.m_y.truncated() - previous;
            int limit = sizeY.truncated();
            int isAbove = moved > limit;
            int isBelow = moved < limit;
            m_position.m_steps = (sizeY > CGFloatValue(0) && isAbove) || (sizeY > CGFloatValue(0) && isBelow);
            distance++;
            int squaredDistance = distance * distance;
            int extent = sizeX.truncated();
            int isTooFar;
            if ((isTooFar = ((sizeY > CGFloatValue(0) && isAbove) || (sizeY > CGFloatValue(0) && isBelow))
                && squaredDistance < moved * moved + extent * extent)) {
                m_position.m_steps = 1;
                m_position.m_point.m_x += CGFloatValue(1);
                const CGPathPoint *origin = this->point(m_position.m_index);
                if (origin) {
                    CGFloatValue product = CGFloatValue(m_position.m_deltaY) * (m_position.m_point.m_x - CGFloatValue(origin->m_x));
                    m_position.m_point.m_y = CGFloatValue(origin->m_y) + product / CGFloatValue(m_position.m_deltaX);
                }
            }
        }
        break;
    case 3:
        excess = m_position.m_index < m_pointCount - 2 ? (m_position.m_point.m_y + sizeY) - CGFloatValue(next->m_y) : CGFloatValue(0);
        if (excess > CGFloatValue(0.0f)) {
            int startAngle = m_position.m_angle;
            unsigned short startCorrectedAngle = m_position.m_correctedAngle;
            excess /= -CGFloatValue(sineOf(m_position.m_angle));
            CGFloatPoint start = m_position.m_point;
            CGFloatValue length = sizeX * sizeX + sizeY * sizeY;
            CGFloatValue lengthX = sizeX + (sizeX > CGFloatValue(0.0f) ? CGFloatValue(-1.0f) : CGFloatValue(1.0f));
            CGFloatValue lengthY = sizeY + (sizeY > CGFloatValue(0.0f) ? CGFloatValue(-1.0f) : CGFloatValue(1.0f));
            CGFloatValue squaredLength = lengthX * lengthX + lengthY * lengthY;
            m_position.m_steps = CGPathStepperLinear::step(squaredLength) < CGFloatValue(length);
            *angle = getAngle((m_position.m_point.m_x - start.m_x).value(), (start.m_y - m_position.m_point.m_y).value());
            return turn(flags, startAngle, startCorrectedAngle, angle, result != 0);
        } else {
            int previous = m_position.m_point.m_x.truncated();
            m_position.m_point.m_y = m_position.m_point.m_y + sizeY;
            const CGPathPoint *origin = this->point(m_position.m_index);
            if (origin) {
                CGFloatValue product = CGFloatValue(m_position.m_deltaX) * (m_position.m_point.m_y - CGFloatValue(origin->m_y));
                m_position.m_point.m_x = CGFloatValue(origin->m_x) + product / CGFloatValue(m_position.m_deltaY);
            }
            int moved = m_position.m_point.m_x.truncated() - previous;
            int limit = sizeX.truncated();
            int isAbove = moved > limit;
            int isBelow = moved < limit;
            m_position.m_steps = (sizeX > CGFloatValue(0) && isAbove) || (sizeX > CGFloatValue(0) && isBelow);
            distance++;
            int squaredDistance = distance * distance;
            int extent = sizeY.truncated();
            int isTooFar;
            if ((isTooFar = ((sizeX > CGFloatValue(0) && isAbove) || (sizeX > CGFloatValue(0) && isBelow))
                && squaredDistance < moved * moved + extent * extent)) {
                m_position.m_steps = 1;
                m_position.m_point.m_y -= CGFloatValue(1);
                const CGPathPoint *origin = this->point(m_position.m_index);
                if (origin) {
                    CGFloatValue product = CGFloatValue(m_position.m_deltaX) * (m_position.m_point.m_y - CGFloatValue(origin->m_y));
                    m_position.m_point.m_x = CGFloatValue(origin->m_x) + product / CGFloatValue(m_position.m_deltaY);
                }
            }
        }
        break;
    }
    turnTo(&m_position.m_correctedAngle, flags >> 1 & 1);
    return result;
}
