/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZdlPv=0x0807e414 __fpscr_values=0x09a61230 _ZTV21CGMapAxisParallelRect=0x09833974 _ZTV16CGMapRotatedRect=0x098339bc _ZN13CGMapRectBaseC2Ev=0x08d36008 _ZN13CGMapRectBaseD2Ev=0x08d36020 _ZN21CGMapAxisParallelRectC1ERK14CGMapRectPointS2_=0x08d372cc _ZN21CGMapAxisParallelRectC1Ev=0x08d36ed8 _ZN16CGMapRotatedRectC1Ev=0x08d37360 _ZN16CGMapRotatedRectD1Ev=0x08d36058 _ZN16CGMapRotatedRectD0Ev=0x08d360b4 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGMapRect.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char mapViewFile[] __asm__("s_09833bcc");
extern const char rotatedRectText[] __asm__("s_0983445c");
extern const char cornersFormat[] __asm__("s_09834474");
extern const char axisParallelRectText[] __asm__("s_098344a0");
extern const char originFormat[] __asm__("s_098344c0");
extern const char endFormat[] __asm__("s_098344d8");

CGMapAxisParallelRect &CGMapAxisParallelRect::normalize()
{
    int shiftX = 0;
    int shiftY = 0;
    if (m_size.x() < 0) {
        m_size.setX(-m_size.x());
        shiftX = m_size.x();
    }
    if (m_size.y() < 0) {
        m_size.setY(-m_size.y());
        shiftY = m_size.y();
    }
    m_origin -= CGMapRectPoint(shiftX, shiftY);
    return *this;
}

CGMapAxisParallelRect CGMapAxisParallelRect::square(int size, const CGMapRectPoint &center) const
{
    CGMapRectPoint extent(size, size);
    int half = size / 2;
    CGMapRectPoint origin(center.m_x - half, center.m_y - half);
    return CGMapAxisParallelRect(origin, extent);
}

int CGMapAxisParallelRect::contains(const CGMapRectPoint &point) const
{
    CGMapRectPoint last = end();
    if (point.x() <= last.x() && point.x() >= m_origin.x() && point.y() <= last.y() && point.y() >= m_origin.y())
        return 1;
    return 0;
}

CGMapRectPoint CGMapAxisParallelRect::corner(unsigned index) const
{
    switch (index) {
    case 0:
        return m_origin;
    case 1:
        return CGMapRectPoint(m_origin.x(), m_origin.y() + m_size.y());
    case 2:
        return CGMapRectPoint(m_origin.x() + m_size.x(), m_origin.y() + m_size.y());
    case 3:
        return CGMapRectPoint(m_origin.x() + m_size.x(), m_origin.y());
    default:
        hbAssertFailed(431, mapViewFile);
        return CGMapRectPoint(0, 0);
    }
}

CGMapRectPoint CGMapAxisParallelRect::center() const
{
    CGMapRectPoint half(m_size.m_x / 2, m_size.m_y / 2);
    return CGMapRectPoint(m_origin.m_x + half.m_x, m_origin.m_y + half.m_y);
}

CGMapRectPoint CGMapRotatedRect::center() const
{
    return m_inner.middle();
}

void CGMapAxisParallelRect::appendTo(CHBString &text) const
{
    CHBString point;
    text += axisParallelRectText;
    point.format(originFormat, (double)m_origin.x(), (double)m_origin.y());
    text += point;
    point.format(endFormat, (double)end().x(), (double)end().y());
    text += point;
}

CGMapRotatedRect::CGMapRotatedRect() : m_inner(CGMapRectPoint(), CGMapRectPoint()), m_outer(CGMapRectPoint(), CGMapRectPoint())
{
    clear();
}

CGMapRotatedRect::~CGMapRotatedRect()
{
}

CGMapRotatedRect &CGMapRotatedRect::operator=(const CGMapRotatedRect &other)
{
    if (this != &other) {
        for (unsigned i = 0; i < 4; i++)
            m_corners[i] = other.m_corners[i];
        m_inner = other.m_inner;
        m_outer = other.m_outer;
    }
    return *this;
}

CGMapRectPoint CGMapRotatedRect::corner(int index) const
{
    return m_corners[index];
}

void CGMapRotatedRect::appendTo(CHBString &text) const
{
    text += rotatedRectText;
    CHBString corners;
    corners.format(cornersFormat, (double)m_corners[0].x(), (double)m_corners[0].y(), (double)m_corners[1].x(), (double)m_corners[1].y(), (double)m_corners[2].x(), (double)m_corners[2].y(), (double)m_corners[3].x(), (double)m_corners[3].y());
    text += corners;
}

float mapSqrtf(float value) __asm__("FUN_09370a5c");

void CGMapRotatedRect::updateBounds()
{
    m_outer.setOrigin(m_corners[0].x(), m_corners[3].y());
    m_outer.setSize(CGMapRectPoint(m_corners[2].x() - m_corners[0].x(), m_corners[1].y() - m_corners[3].y()));
    m_outer.normalize();

    CGMapRectPoint center;
    CGMapRectPoint diagonal;
    int sumX = m_corners[1].x() + m_corners[3].x();
    int sumY = m_corners[1].y() + m_corners[3].y();
    center.setX(sumX / 2);
    center.setY(sumY / 2);
    diagonal.setX(m_corners[1].x() - m_corners[3].x());
    diagonal.setY(m_corners[1].y() - m_corners[3].y());
    float halfX = diagonal.x() / 2;
    float halfY = diagonal.y() / 2;
    int radius = (int)mapSqrtf(halfX * halfX + halfY * halfY);
    m_inner.setOrigin(center.x() - radius, center.y() - radius);
    m_inner.setSize(CGMapRectPoint(2 * radius, 2 * radius));
    m_inner.normalize();
}
