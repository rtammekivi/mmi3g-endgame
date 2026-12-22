/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CGPathStepperSplineD1Ev=0x08cffa58 _ZN19CGPathStepperSplineD0Ev=0x08cffa94 _ZN17CGPathStepperBaseD2Ev=0x08d03d40 _ZTV19CGPathStepperSpline=0x0982e4ec _ZdlPv=0x0807e414 atexit=0x0804bfac __fpscr_values=0x09a61230 __tcf_0=0x08cff570 _ZZ7pointAtRK17CGPathStepperBaseiE4none=0x09d0c850 _ZGVZ7pointAtRK17CGPathStepperBaseiE4none=0x09a61784 _ZN19CGPathStepperSpline5startEPK11CGPathPointiR12CGPathBufferRK12CGFixedValueP21CGPathAngleCorrectioni=0x08d00188 */
#include "CGPathStepperSpline.h"

unsigned short angleOf(int x, int y) __asm__("FUN_08cf965c");
float sineOf(short angle) __asm__("FUN_08cf94bc");
float cosineOf(short angle) __asm__("FUN_08cf950c");

static inline const CGPathPoint &pointAt(const CGPathStepperBase &path, int index)
{
    static CGPathPoint none;
    if (path.points() && index < path.pointCount()) {
        if (path.isForward())
            return path.points()[index];
        return path.points()[path.pointCount() - index - 1];
    }
    return none;
}

static inline int pointX(const CGPathStepperBase &path, int index)
{
    return pointAt(path, index).m_x;
}

static inline int pointY(const CGPathStepperBase &path, int index)
{
    return pointAt(path, index).m_y;
}

static inline int magnitude(int value)
{
    return value < 0 ? -value : value;
}

CGPathStepperSpline::~CGPathStepperSpline()
{
    m_weights = 0;
}

void CGPathStepperSpline::setControlPoints(const CGPathPoint *points, int count, CGPathBuffer &buffer,
                                           const CGFixedValue &offset, CGPathAngleCorrection *correction, int isForward)
{
    if (points) {
        int index = isForward ? 0 : count - 1;
        int step = isForward ? 1 : -1;
        int amount = 0;
        CGPathPoint previous(0, 0);
        int isMore;
        while ((isMore = amount < MaximumPoints && index >= 0) && index < count) {
            const CGPathPoint &point = points[index];
            int x = point.m_x;
            if (x < CoordinateLimit) if (x > -CoordinateLimit) {
                int y = point.m_y;
                if (y < CoordinateLimit) if (y > -CoordinateLimit) {
                    if (amount == 0) {
                        amount = 1;
                        previous.m_x = x;
                        previous.m_y = y;
                        m_controlPoints[0] = previous;
                    } else {
                        int dx = magnitude(x - previous.m_x);
                        int dy = magnitude(y - previous.m_y);
                        if (dx >= m_minDistance || dy >= m_minDistance) {
                            if (int isFar = dx < -MaxDistance || dx > MaxDistance || dy > MaxDistance)
                                break;
                            if (dy < -MaxDistance)
                                break;
                            previous.m_x = x;
                            previous.m_y = y;
                            m_controlPoints[amount].m_x = x;
                            m_controlPoints[amount].m_y = y;
                            amount++;
                        }
                    }
                }
            }
            index += step;
        }
        if (amount > 1)
            setPath(m_controlPoints, amount, buffer, offset, correction, 1);
        else
            setPath(0, 0, buffer, offset, correction, isForward);
    } else {
        setPath(0, count, buffer, offset, correction, isForward);
    }
}

void CGPathStepperSpline::evaluate(int offset, int index, CGFixedValue &x, CGFixedValue &y) const
{
    if (index > m_pointCount) {
        x = CGFixedValue(pointAt(*this, m_pointCount - 1).m_x) + CGFixedValue(offset) * m_endSlopeX;
        y = CGFixedValue(pointAt(*this, m_pointCount - 1).m_y) + CGFixedValue(offset) * m_endSlopeY;
    } else if (index < 0) {
        x = CGFixedValue(pointAt(*this, 0).m_x) + CGFixedValue(offset) * m_startSlopeX;
        y = CGFixedValue(pointAt(*this, 0).m_y) + CGFixedValue(offset) * m_startSlopeY;
    } else {
        CGFixedValue sumX;
        CGFixedValue sumY;
        for (int i = index - 2, j = 0; j <= 3; i++, j++) {
            CGFixedValue weight(m_weights[j][offset]);
            if (i >= 0) {
                if (i >= m_pointCount) {
                    sumX += weight * CGFixedValue(pointAt(*this, m_pointCount - 1).m_x);
                    sumY += weight * CGFixedValue(pointAt(*this, m_pointCount - 1).m_y);
                } else {
                    sumX += weight * CGFixedValue(pointAt(*this, i).m_x);
                    sumY += weight * CGFixedValue(pointAt(*this, i).m_y);
                }
            } else {
                sumX += weight * CGFixedValue(pointAt(*this, 0).m_x);
                sumY += weight * CGFixedValue(pointAt(*this, 0).m_y);
            }
        }
        x = sumX;
        y = sumY;
    }
}

int CGPathStepperSpline::start(const CGPathPoint *points, int count, CGPathBuffer &buffer, const CGFixedValue &offset,
                               CGPathAngleCorrection *correction, int isForward)
{
    if (int isInvalid = (points == 0) | (count <= 1))
        return 0;
    setControlPoints(points, count, buffer, offset, correction, isForward);
    if (m_pointCount <= 1)
        return 0;
    m_position.setPoint(pointAt(*this, 0));
    m_position.m_offset = CGFixedValue(0);
    m_position.m_index = 0;
    m_position.m_turn = 0;
    m_length = 0;
    CGFixedValue x;
    CGFixedValue y;
    evaluate(0, 0, x, y);
    int pixelX = x.rounded();
    int pixelY = y.rounded();
    if (m_pointCount > MaximumPoints)
        m_pointCount = MaximumPoints;
    for (int i = 0; i <= m_pointCount; i++) {
        int nextPixelX;
        int nextPixelY;
        CGFixedValue nextX;
        CGFixedValue nextY;
        evaluate(0, i + 1, nextX, nextY);
        nextPixelX = nextX.rounded();
        nextPixelY = nextY.rounded();
        m_sections[i].m_deltaX = nextPixelX - pixelX;
        m_sections[i].m_deltaY = nextPixelY - pixelY;
        if (m_sections[i].m_deltaX != 0 || m_sections[i].m_deltaY != 0) {
            m_sections[i].m_angle = angleOf(m_sections[i].m_deltaX, -m_sections[i].m_deltaY);
            CGFixedValue length = magnitude(m_sections[i].m_deltaY) > magnitude(m_sections[i].m_deltaX)
                                      ? CGFixedValue(m_sections[i].m_deltaY) / CGFixedValue(sineOf(m_sections[i].m_angle))
                                      : CGFixedValue(m_sections[i].m_deltaX) / CGFixedValue(cosineOf(m_sections[i].m_angle));
            m_sections[i].m_length = magnitude((length * (CGFixedValue(11) / CGFixedValue(10))).rounded());
            m_sections[i].m_factor = CGFixedValue(SectionResolution)
                                     / CGFixedValue(m_sections[i].m_length == 0 ? 1 : m_sections[i].m_length);
        } else {
            m_sections[i].m_angle = angleOf((nextX - x).direction(), (y - nextY).direction());
            m_sections[i].m_length = 0;
            m_sections[i].m_factor = CGFixedValue(SectionResolution);
        }
        m_length += m_sections[i].m_length;
        x = nextX;
        y = nextY;
        pixelX = nextPixelX;
        pixelY = nextPixelY;
    }
    int deltaX = pointX(*this, m_pointCount - 1) - pointX(*this, m_pointCount - 2);
    int deltaY = pointY(*this, m_pointCount - 1) - pointY(*this, m_pointCount - 2);
    if ((deltaX | deltaY) == 0) {
        m_endSlopeX = CGFixedValue(1);
        m_endSlopeY = CGFixedValue(0);
        m_endAngle = 0;
    } else {
        m_endAngle = angleOf(deltaX, -deltaY);
        if (magnitude(deltaX) > magnitude(deltaY)) {
            m_endSlopeX = CGFixedValue(deltaX > 0 ? 1 : -1);
            m_endSlopeY = CGFixedValue(deltaY) / CGFixedValue(magnitude(deltaX));
        } else {
            m_endSlopeY = CGFixedValue(deltaY > 0 ? 1 : -1);
            m_endSlopeX = CGFixedValue(deltaX) / CGFixedValue(magnitude(deltaY));
        }
    }
    deltaX = pointX(*this, 1) - pointX(*this, 0);
    deltaY = pointY(*this, 1) - pointY(*this, 0);
    if ((deltaX | deltaY) == 0) {
        m_startSlopeX = CGFixedValue(1);
        m_startSlopeY = CGFixedValue(0);
        m_startAngle = 0;
    } else {
        m_startAngle = angleOf(deltaX, -deltaY);
        if (magnitude(deltaX) > magnitude(deltaY)) {
            m_startSlopeX = CGFixedValue(deltaX > 0 ? 1 : -1);
            m_startSlopeY = CGFixedValue(deltaY) / CGFixedValue(magnitude(deltaX));
        } else {
            m_startSlopeY = CGFixedValue(deltaY > 0 ? 1 : -1);
            m_startSlopeX = CGFixedValue(deltaX) / CGFixedValue(magnitude(deltaY));
        }
    }
    m_position.m_angle = m_startAngle;
    while (m_position.m_angle > 359)
        m_position.m_angle -= 360;
    return 1;
}
