/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fcheck-new -fno-rtti -fno-strict-aliasing -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20SGMapNameAreaElementC1Ev=0x0929efe0 _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 _ZdlPv=0x0807e414 _Znwj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#define MAPNAME_FILE "s_09a00dc4"
#include "CGMapNameArea.h"

static inline SGMapNamePoint offsetPoint(const SGMapNamePoint &point, const SGMapNamePoint &offset)
{
    return SGMapNamePoint(point.m_x + offset.m_x, point.m_y + offset.m_y);
}

static inline SGMapNamePoint offsetPoint(const SGMapNamePoint &point, int x, int y)
{
    return SGMapNamePoint(point.m_x + x, point.m_y + y);
}

void CGMapNameArea::addElement(CGMapNameContext *view, const SGMapNamePoint &margin, const SGMapNamePoint *triangle)
{
    if (!triangle)
        return;
    int x = (triangle[0].m_x + triangle[1].m_x + triangle[2].m_x) / 3;
    int y = (triangle[0].m_y + triangle[1].m_y + triangle[2].m_y) / 3;
    const SGMapNamePoint &origin = m_bounds.m_origin;
    const SGMapNameSize &size = m_bounds.m_size;
    CGMapNameRect rect(offsetPoint(origin, x, y), size);
    if (rect.right() < 0 || rect.bottom() < 0)
        return;
    SGMapNamePoint limits;
    view->bufferSize(limits);
    if (rect.x() >= limits.x() || rect.y() >= limits.y())
        return;
    CGMapNameRect area(SGMapNamePoint(rect.x() - margin.m_x, rect.y() - margin.m_y),
                       SGMapNameSize(rect.width() + 2 * margin.m_x, rect.height() + 2 * margin.m_y));
    bool isFree = true;
    SGMapNameAreaElement *element = m_elements;
    if (element) {
        do {
            CGMapNameRect other(offsetPoint(element->m_position, m_bounds.m_origin), size);
            isFree = !other.overlaps(area);
            element = element->m_next;
            if (!element)
                break;
        } while (isFree);
    }
    if (!isFree)
        return;
    if (view->m_collision->check(rect.x(), rect.y(), rect.right(), rect.bottom(), (short)m_type, -1, -1, 0, 0, 0) != CGMapCollision::ResultOccupied) {
        if (SGMapNameAreaElement *added = new SGMapNameAreaElement) {
            added->m_position.set(x, y);
            added->m_tile.position().set(x, y);
            view->context3(added->m_tile.position());
            if (!m_elements)
                m_elements = added;
            else {
                element = m_elements;
                while (element->m_next)
                    element = element->m_next;
                element->m_next = added;
            }
        }
    }
}
