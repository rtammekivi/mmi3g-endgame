/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN19CGPathStepperSplineD1Ev=0x08cffa58 _ZN19CGPathStepperSplineD0Ev=0x08cffa94 _ZN13CGPathStepperD2Ev=0x08d03d40 _ZTV19CGPathStepperSpline=0x0982e4ec _ZdlPv=0x0807e414 atexit=0x0804bfac _ZZ8getPointPK13CGPathStepperiE4none=0x09d0c850 _ZGVZ8getPointPK13CGPathStepperiE4none=0x09a61784 __tcf_0=0x08cff570 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGPathStepperSpline.h"

CGPathStepperSpline::~CGPathStepperSpline()
{
    m_weights = 0;
}

inline int absolute(int value)
{
    return value < 0 ? -value : value;
}

void CGPathStepperSpline::setCurve(const CScreenPoint *points, int count, int width, int first, int last, int isForward)
{
    if (points) {
        int index = isForward ? 0 : count - 1;
        int step = isForward ? 1 : -1;
        int amount = 0;
        CScreenPoint previous(0, 0);
        int isMore;
        while ((isMore = amount < MaxPointAmount && index >= 0) && index < count) {
            const CScreenPoint &point = points[index];
            int x = point.m_x;
            if (x < CoordinateLimit) if (x > -CoordinateLimit) {
                int y = point.m_y;
                if (y < CoordinateLimit) if (y > -CoordinateLimit) {
                    if (amount == 0) {
                        amount = 1;
                        previous.m_x = x;
                        previous.m_y = y;
                        m_curve[0] = previous;
                    } else {
                        int dx = absolute(x - previous.m_x);
                        int dy = absolute(y - previous.m_y);
                        if (dx >= m_minDistance || dy >= m_minDistance) {
                            if (int isFar = dx < -MaxDistance || dx > MaxDistance || dy > MaxDistance)
                                break;
                            if (dy < -MaxDistance)
                                break;
                            previous.m_x = x;
                            previous.m_y = y;
                            m_curve[amount].m_x = x;
                            m_curve[amount].m_y = y;
                            amount++;
                        }
                    }
                }
            }
            index += step;
        }
        if (amount > 1)
            CGPathStepper::setPath(m_curve, amount, width, first, last, 1);
        else
            CGPathStepper::setPath(0, 0, width, first, last, isForward);
    } else {
        CGPathStepper::setPath(0, count, width, first, last, isForward);
    }
}

static inline const CScreenPoint &getPoint(const CGPathStepper *path, int index)
{
    static const CScreenPoint none(0, 0);
    if (path->points() && index < path->count())
        return path->isForward() ? path->points()[index] : path->points()[path->count() - index - 1];
    return none;
}

void CGPathStepperSpline::getPosition(int offset, int index, CGFixed &x, CGFixed &y) const
{
    if (index > m_count) {
        x = CGFixed(getPoint(this, m_count - 1).m_x) + CGFixed(offset) * m_endX;
        y = CGFixed(getPoint(this, m_count - 1).m_y) + CGFixed(offset) * m_endY;
    } else if (index < 0) {
        x = CGFixed(getPoint(this, 0).m_x) + CGFixed(offset) * m_startX;
        y = CGFixed(getPoint(this, 0).m_y) + CGFixed(offset) * m_startY;
    } else {
        CGFixed sumX;
        CGFixed sumY;
        for (int i = index - 2, j = 0; j <= 3; i++, j++) {
            CGFixed weight(m_weights[j][offset]);
            if (i >= 0) {
                if (i >= m_count) {
                    sumX += weight * CGFixed(getPoint(this, m_count - 1).m_x);
                    sumY += weight * CGFixed(getPoint(this, m_count - 1).m_y);
                } else {
                    sumX += weight * CGFixed(getPoint(this, i).m_x);
                    sumY += weight * CGFixed(getPoint(this, i).m_y);
                }
            } else {
                sumX += weight * CGFixed(getPoint(this, 0).m_x);
                sumY += weight * CGFixed(getPoint(this, 0).m_y);
            }
        }
        x = sumX;
        y = sumY;
    }
}
