/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znaj=0x0807e760 _ZN14SGGRLineBoundsC1Ev=0x08d0b728 _ZNK7CHBListI12SGGRPositionEixEi=0x09256cc8 _ZN13CGGRPrimitiveC2EP18CGGRPrimitiveOwnerRK9SGGRColorRK14SGGRLineBounds=0x092f459c _ZN8CGGRLineC1EP13SGGRLinePointjP18CGGRPrimitiveOwnerRK9SGGRColorRK14SGGRLineBounds=0x092f3b70 _ZN8CGGRLineC1ERK7CHBListI12SGGRPositionEP18CGGRPrimitiveOwnerRK9SGGRColor=0x092f3ca8 _ZN11CGGRPolygonC1ERK7CHBListI12SGGRPositionEiP18CGGRPrimitiveOwnerRK9SGGRColor=0x092f4480 _ZN14SGGRShortPointC1Ev=0x092f3d80 */
#include "CGGRLine.h"

template <> const SGGRPosition &CHBList<SGGRPosition>::operator[](int i) const;

CGGRPrimitive::CGGRPrimitive(CGGRPrimitiveOwner *owner, const SGGRColor &color, const SGGRLineBounds &bounds)
    : m_owner(owner), m_next(0), m_nextInList(0), m_12(0), m_color(color), m_bounds(bounds)
{
    if (m_owner)
        m_owner->add(this);
}

CGGRLine::CGGRLine(SGGRLinePoint *points, unsigned count, CGGRPrimitiveOwner *owner, const SGGRColor &color, const SGGRLineBounds &bounds)
    : CGGRPrimitive(owner, color, bounds), m_points(points), m_count(count), m_isOwner(0), m_longest(0)
{
    updateLongest();
}

CGGRLine::CGGRLine(const CHBList<SGGRPosition> &points, CGGRPrimitiveOwner *owner, const SGGRColor &color)
    : CGGRPrimitive(owner, color, SGGRLineBounds()), m_count(points.count()), m_isOwner(1), m_longest(0.0f)
{
    m_points = new SGGRLinePoint[m_count];
    for (unsigned i = 0; i < m_count; i++)
        m_points[i].set(points[i]);
    updateBounds();
    updateLongest();
}

void CGGRLine::updateLongest()
{
    if (m_points) {
        for (unsigned i = 0; i < m_count - 1; i++) {
            SGGRPointDelta delta = m_points[i + 1] - m_points[i];
            CGGRValue length(delta.largest());
            if (length.value() > m_longest.value())
                m_longest = length;
        }
    }
}

void CGGRLine::updateVisibility(const SGGRDrawContext *context)
{
    if (context->m_scaledLevel && m_count > 2 && m_points) {
        SGGRLinePoint *previous = m_points;
        SGGRLinePoint *point = previous;
        point++;
        previous->m_isVisible = 0;
        unsigned remaining = m_count - 2;
        do {
            point->m_isVisible = 1;
            const SGGRPosition &to = point->position();
            const SGGRPosition &from = previous->position();
            SGGRPointDelta delta(to.m_x - from.m_x, to.m_y - from.m_y);
            if (context->m_176[0] > delta.m_x || context->m_176[0] > delta.m_y || !(context->m_scaledLevel >= delta.m_x)
                || !(context->m_scaledLevel >= delta.m_y)) {
                point->m_isVisible = 0;
                previous = point;
            }
            point++;
        } while (--remaining);
        point->m_isVisible = 0;
    }
}

void CGGRLine::updateBounds()
{
    if (m_points) {
        for (unsigned i = 0; i < m_count; i++)
            m_bounds.include(m_points[i].position());
    }
}

SGGRShortPoint::SGGRShortPoint() : m_flags(0)
{
}

CGGRPolygon::CGGRPolygon(const CHBList<SGGRPosition> &points, int type, CGGRPrimitiveOwner *owner, const SGGRColor &color)
    : CGGRPrimitive(owner, color, SGGRLineBounds()), m_count(points.count()), m_type(type), m_isOwner(1)
{
    m_points = new SGGRShortPoint[m_count];
    for (unsigned i = 0; i < m_count; i++)
        m_points[i].set(points[i]);
    updateBounds();
}

void CGGRPolygon::updateBounds()
{
    if (m_points) {
        for (unsigned i = 0; i < m_count; i++)
            m_bounds.include(m_points[i].position());
    }
}
