/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV19CGPathStepperLinear=0x0982e54c __fpscr_values=0x09a61230 _Z15angleDifferenceiiPi=0x08d042ec _ZN17CGPathStepperBaseC2Ev=0x08d03d18 _ZN19CGPathStepperLinear12moveSidewaysEii=0x08d03a58 _ZN19CGPathStepperLinear12setDirectionEii=0x08d01a20 _ZN19CGPathStepperLinear4moveEi=0x08d03844 _ZN19CGPathStepperLinear4nextEv=0x08d01a70 _ZN19CGPathStepperLinear4saveEv=0x08d03af4 _ZN19CGPathStepperLinear4turnEjitPti=0x08d01f6c _ZN19CGPathStepperLinear5startEPK11CGPathPointiR12CGPathBufferRK12CGFixedValueP21CGPathAngleCorrectioni=0x08d01bb4 _ZN19CGPathStepperLinear6turnToEPti=0x08d01e6c _ZN19CGPathStepperLinear7restoreEv=0x08d03b5a _ZN19CGPathStepperLinear8previousEv=0x08d01c04 _ZN19CGPathStepperLinearC1Ev=0x08d0198c _ZNK17CGPathStepperBase6isTurnEii=0x08d01f20 _ZNK19CGPathStepperLinear13sectionLengthEi=0x08d038d4 _ZNK19CGPathStepperLinear1xEv=0x08d03c1c _ZNK19CGPathStepperLinear1yEv=0x08d03c74 _ZNK19CGPathStepperLinear6lengthEv=0x08d03a14 _ZN19CGPathStepperLinear4stepERK12CGFloatValue=0x08d01d4c */
#include "CGPathStepperLinear.h"

extern const char s_0982e594[] __asm__("s_0982e594");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
unsigned short angleOf(int x, int y) __asm__("FUN_08cf965c");
float sineOf(short angle) __asm__("FUN_08cf94bc");
float cosineOf(short angle) __asm__("FUN_08cf950c");

#define MAGNITUDE(value) ((value) < 0 ? -(value) : (value))

CGPathStepperLinear::CGPathStepperLinear()
{
    m_position.m_steps = 0;
    m_savedPosition = m_position;
}

void CGPathStepperLinear::setDirection(int deltaX, int deltaY)
{
    m_position.m_direction = deltaX > 0 ? 0 : 2;
    if (deltaX > 0) {
        if (deltaY > 0) {
            if (deltaY > deltaX)
                m_position.m_direction = 3;
        } else if (-deltaY > deltaX) {
            m_position.m_direction = 1;
        }
    } else {
        if (deltaY > 0) {
            if (deltaY > -deltaX)
                m_position.m_direction = 3;
        } else if (deltaY < deltaX) {
            m_position.m_direction = 1;
        }
    }
}

int CGPathStepperLinear::next()
{
    if (m_pointCount <= 1)
        hbAssertFailed(165, s_0982e594);
    do {
        const CGPathPoint *from = point(m_position.m_index);
        const CGPathPoint *to = point(m_position.m_index + 1);
        if (int isMissing = !from || !to)
            break;
        m_position.m_point.m_x = CGFloatValue(from->m_x), m_position.m_point.m_y = CGFloatValue(from->m_y);
        int deltaX = to->m_x - from->m_x;
        int deltaY = to->m_y - from->m_y;
        if (!(deltaX | deltaY)) {
            if (m_position.m_index >= m_pointCount - 2)
                break;
        } else {
            m_position.m_deltaX = deltaX;
            m_position.m_deltaY = deltaY;
            break;
        }
        m_position.m_index++;
    } while (m_position.m_index < m_pointCount);
    m_position.m_angle = angleOf(m_position.m_deltaX, -m_position.m_deltaY);
    m_position.m_correctedAngle = m_position.m_angle;
    if (m_correction)
        m_position.m_correctedAngle = m_correction->correct(m_position.m_angle);
    setDirection(m_position.m_deltaX, m_position.m_deltaY);
    return m_position.m_deltaX || m_position.m_deltaY;
}

int CGPathStepperLinear::start(const CGPathPoint *points, int count, CGPathBuffer &buffer, const CGFixedValue &offset,
                               CGPathAngleCorrection *correction, int isForward)
{
    setPath(points, count, buffer, offset, correction, isForward);
    m_position.m_isFirst = 1;
    m_position.m_turn = 0;
    m_position.m_index = 0;
    m_position.m_deltaX = 0;
    m_position.m_deltaY = 0;
    m_position.m_steps = 0;
    m_correction = correction;
    return next();
}

int CGPathStepperLinear::previous()
{
    if (m_pointCount <= 1)
        hbAssertFailed(116, s_0982e594);
    if (m_position.m_index > m_pointCount - 2)
        hbAssertFailed(117, s_0982e594);
    do {
        const CGPathPoint *from = point(m_position.m_index);
        const CGPathPoint *to = point(m_position.m_index + 1);
        if (int isMissing = !from || !to)
            break;
        m_position.m_point.m_x = CGFloatValue(to->m_x), m_position.m_point.m_y = CGFloatValue(to->m_y);
        int deltaX = to->m_x - from->m_x;
        int deltaY = to->m_y - from->m_y;
        if (deltaX | deltaY || m_position.m_index <= 0) {
            m_position.m_deltaX = deltaX;
            m_position.m_deltaY = deltaY;
            break;
        }
        m_position.m_index--;
    } while (m_position.m_index >= 0);
    m_position.m_angle = angleOf(m_position.m_deltaX, -m_position.m_deltaY);
    m_position.m_correctedAngle = m_position.m_angle;
    if (m_correction)
        m_position.m_correctedAngle = m_correction->correct(m_position.m_angle);
    setDirection(m_position.m_deltaX, m_position.m_deltaY);
    return m_position.m_deltaX || m_position.m_deltaY;
}

CGFloatValue CGPathStepperLinear::step(const CGFloatValue &length)
{
    CGFloatPoint start = m_position.m_point;
    CGFloatValue squaredLength(0.0f);
    while (length > squaredLength) {
        move(0);
        CGFloatValue deltaX = start.m_x - m_position.m_point.m_x;
        CGFloatValue deltaY = start.m_y - m_position.m_point.m_y;
        deltaX = deltaX + (deltaX > CGFloatValue(0.0f) ? CGFloatValue(0.5f) : CGFloatValue(-0.5f));
        deltaY = deltaY + (deltaY > CGFloatValue(0.0f) ? CGFloatValue(0.5f) : CGFloatValue(-0.5f));
        squaredLength = deltaX * deltaX + deltaY * deltaY;
    }
    CGFloatValue deltaX = start.m_x - m_position.m_point.m_x;
    CGFloatValue deltaY = start.m_y - m_position.m_point.m_y;
    return deltaX * deltaX + deltaY * deltaY;
}

void CGPathStepperLinear::turnTo(unsigned short *angle, int isSmoothed)
{
    if (m_position.m_isFirst) {
        m_position.m_isFirst = 0;
    } else if (isSmoothed) {
        int difference;
        angleDifference(m_position.m_lastAngle, *angle, &difference);
        if (MAGNITUDE(difference) > MAGNITUDE(m_position.m_turn)) {
            int smoothed = *angle - difference;
            if (difference < 0)
                difference = -MAGNITUDE(m_position.m_turn);
            else
                difference = MAGNITUDE(m_position.m_turn);
            smoothed += difference;
            if (smoothed > 360)
                smoothed -= 360;
            else if (smoothed < 0)
                smoothed += 360;
            *angle = smoothed;
        }
    } else {
        angleDifference(m_position.m_lastAngle, *angle, &m_position.m_turn);
    }
    m_position.m_lastAngle = *angle;
}

int CGPathStepperBase::isTurn(int from, int to) const
{
    int difference;
    angleDifference(from, to, &difference);
    int isTurn;
    if (difference > 179) {
        isTurn = 0;
        if (360 - difference >= m_minimumTurn)
            isTurn = 1;
    } else {
        isTurn = 0;
        if (difference >= m_minimumTurn)
            isTurn = 1;
    }
    return isTurn;
}

int CGPathStepperLinear::turn(unsigned flags, int reference, unsigned short angle, unsigned short *result,
                              int isMirrored)
{
    int isSmoothed = flags >> 1 & 1;
    if (flags & 1) {
        if (isTurn(angle, m_position.m_angle))
            m_position.m_correctedAngle = m_position.m_angle;
        else
            *result = angle;
    } else {
        m_position.m_correctedAngle = m_position.m_angle;
    }
    if (m_correction)
        *result = m_correction->correct(*result);
    turnTo(result, isSmoothed);
    int difference;
    angleDifference(reference, *result, &difference);
    if (difference == 0)
        return 4;
    if (difference <= 180)
        return 1;
    return isMirrored ? 3 : 2;
}

int CGPathStepperLinear::move(int isAngleKept)
{
    switch (m_position.m_direction) {
    case 0:
        moveBy(CGFloatValue(1.0f), CGFloatValue(0.0f), isAngleKept);
        break;
    case 1:
        moveBy(CGFloatValue(0.0f), CGFloatValue(-1.0f), isAngleKept);
        break;
    case 2:
        moveBy(CGFloatValue(-1.0f), CGFloatValue(0.0f), isAngleKept);
        break;
    case 3:
        moveBy(CGFloatValue(0.0f), CGFloatValue(1.0f), isAngleKept);
        break;
    }
    return 1;
}

int CGPathStepperLinear::sectionLength(int index) const
{
    const CGPathPoint *from = point(index);
    const CGPathPoint *to = point(index + 1);
    if (int isMissing = !from || !to)
        return 0;
    int deltaX = to->m_x - from->m_x;
    int deltaY = to->m_y - from->m_y;
    if (!(deltaX | deltaY))
        return 0;
    short angle = angleOf(deltaX, -deltaY);
    if (MAGNITUDE(deltaY) > MAGNITUDE(deltaX)) {
        int length = (CGFloatValue(deltaY) / CGFloatValue(sineOf(angle))).truncated();
        return MAGNITUDE(length);
    }
    int length = (CGFloatValue(deltaX) / CGFloatValue(cosineOf(angle))).truncated();
    return MAGNITUDE(length);
}

int CGPathStepperLinear::length() const
{
    int length = 0;
    for (int i = 0; i < m_pointCount - 1; i++)
        length += sectionLength(i);
    return length;
}

void CGPathStepperLinear::moveSideways(int distance, int isAngleKept)
{
    CGFloatValue offset(distance);
    moveBy(offset * CGFloatValue(cosineOf(m_position.m_angle)), -(offset * CGFloatValue(sineOf(m_position.m_angle))), isAngleKept);
}

void CGPathStepperLinear::save()
{
    m_savedPosition = m_position;
}

void CGPathStepperLinear::restore()
{
    m_position = m_savedPosition;
}

int CGPathStepperLinear::x() const
{
    return m_position.m_point.m_x.rounded();
}

int CGPathStepperLinear::y() const
{
    return m_position.m_point.m_y.rounded();
}

int angleDifference(int from, int to, int *difference)
{
    int isReflex = 1;
    *difference = to - from;
    if (to - from <= 180) {
        if (to - from < 0)
            *difference = to - from + 360;
        isReflex = *difference > 180;
    }
    return isReflex;
}
