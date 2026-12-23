/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN7CHBListI17CGSceneryMapPointEC1Ei=0x08d36118 _ZN7CHBListI17CGSceneryMapPointE6insertEiiPKS0_=0x08d176d8 __divdi3_i4=0x0804ab70 _ZN7CHBListI12CScreenPointEixEi=0x08d136b0 _ZNK7CHBListI12CScreenPointEixEi=0x08d133ec */
#include "CGCollector.h"

int absolute(int value) __asm__("FUN_0804cdac");
extern const char s_CGArea_cpp[] __asm__("s_099f9030");

static inline int arePositive(long long first, long long second)
{
    return first > 0 && second > 0;
}

static inline int areNegative(long long first, long long second)
{
    return first < 0 && second < 0;
}

int CGArea::isIntersecting(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4) const
{
    long long first = static_cast<long long>(x4 - x3) * (y1 - y3) - static_cast<long long>(y4 - y3) * (x1 - x3);
    long long second = static_cast<long long>(x2 - x1) * (y1 - y3) - static_cast<long long>(y2 - y1) * (x1 - x3);
    long long divisor = static_cast<long long>(y4 - y3) * (x2 - x1) - static_cast<long long>(x4 - x3) * (y2 - y1);
    if (divisor != 0) {
        long long firstPosition = first / divisor;
        long long secondPosition = second / divisor;
        if (firstPosition == 0 && secondPosition == 0) {
            if ((arePositive(divisor, first) && second > 0) || (areNegative(divisor, first) && second < 0))
                return 1;
        }
    }
    return 0;
}

void CGArea::setScale(unsigned scale)
{
    if (scale == m_scale)
        return;
    if (m_scale == 0) {
        hbAssertFailed(117, s_CGArea_cpp);
        return;
    }
    int i = m_points.count();
    while (--i != -1) {
        long long dx = m_points[i].x() - m_center.x();
        long long dy = m_points[i].y() - m_center.y();
        long long x = 2 * (dx * scale);
        long long y = 2 * (dy * scale);
        x = x > 0 ? x + m_scale : x - m_scale;
        y = y > 0 ? y + m_scale : y - m_scale;
        dx = x / m_scale / 2;
        dy = y / m_scale / 2;
        m_points[i] = m_center + CScreenPoint(dx, dy);
    }
    m_scale = scale;
}

void CGArea::setScale(unsigned scale, CScreenPoint &center)
{
    if (scale == m_scale)
        return;
    if (m_scale == 0) {
        hbAssertFailed(147, s_CGArea_cpp);
        return;
    }
    CScreenPoint offset(0, 0);
    if (center.x() && center.y())
        offset = m_center - center;
    int i = m_points.count();
    while (--i != -1) {
        long long dx = m_points[i].x() - m_center.x() + offset.x();
        long long dy = m_points[i].y() - m_center.y() + offset.y();
        long long x = 2 * (dx * scale);
        long long y = 2 * (dy * scale);
        x = x > 0 ? x + m_scale : x - m_scale;
        y = y > 0 ? y + m_scale : y - m_scale;
        dx = x / m_scale / 2;
        dy = y / m_scale / 2;
        m_points[i] = m_center + CScreenPoint(dx, dy);
    }
    center = m_center;
    m_scale = scale;
}

int CGArea::isCongruent(const CGArea &other) const
{
    if (other.m_points.count() != m_points.count())
        return 0;
    int i = m_points.count();
    while (--i != -1) {
        if (absolute(m_points[i].x() - other.m_points[i].x()) > 2 || absolute(m_points[i].y() - other.m_points[i].y()) > 2)
            return 0;
    }
    return 1;
}

int CGArea::contains(int x, int y) const
{
    int isInside = 0;
    if (m_points.count() == 0)
        hbAssertFailed(180, s_CGArea_cpp);
    int i = m_points.count();
    int last = 0;
    while (--i != -1) {
        int fromX = m_points[i].x();
        int fromY = m_points[i].y();
        int toX = m_points[last].x();
        int toY = m_points[last].y();
        int isFromAbove = fromY >= y;
        int isToAbove = toY >= y;
        if (isFromAbove != isToAbove) {
            if (static_cast<long long>(toY - y) * (toX - fromX) <= static_cast<long long>(toY - fromY) * (toX - x)) {
                if (isToAbove)
                    isInside = !isInside;
            } else {
                if (!isToAbove)
                    isInside = !isInside;
            }
        }
        last = i;
    }
    return isInside;
}

CHBList<CGSceneryMapPoint> CGArea::points()
{
    CHBList<CGSceneryMapPoint> points(4);
    for (int i = 0; i < m_points.count(); i++) {
        CGSceneryMapPoint point(m_points[i].x(), m_points[i].y());
        points.insert(points.count(), 1, &point);
    }
    return points;
}
