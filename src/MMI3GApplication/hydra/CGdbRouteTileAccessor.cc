/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN13CTileAccessorC2Ev=0x093c2ef8 _ZTV21CGdbRouteTileAccessor=0x099f3cd8 _ZN21CGdbRouteTileAccessorC1EPKvPK16CGdbTileElementsPK21CGdbRouteTileElementsPK16SGdbRouteContent=0x0924d734 abs=0x0804cdac */
#include "CGdbRouteTileAccessor.h"

int absolute(int value) __asm__("abs");

extern const CGnTraceContext traceForm __asm__("d_099f4208");
extern const CGnTraceContext traceAttributes __asm__("d_099f4214");
extern const CGnTraceContext traceBoundings __asm__("d_099f4220");
extern const CGnTraceContext traceNumberOfPoints __asm__("d_099f422c");
extern const char s_elementInRange[] __asm__("s_099f3e90");
extern const char s_elementOutOfRange[] __asm__("s_099f3eb4");
extern const char s_success[] __asm__("s_099f3f48");
extern const char s_noPoint[] __asm__("s_099f3f50");
extern const char s_false[] __asm__("s_099f3f80");
extern const char s_unknownLine[] __asm__("s_099f3f88");

CGdbRouteTileAccessor::CGdbRouteTileAccessor(const void *tile, const CGdbTileElements *elements,
                                             const CGdbRouteTileElements *routeTile, const SGdbRouteContent *const route)
    : m_tile(tile), m_elements(elements), m_routeTile(routeTile), m_route(route),
      m_numberOfElements(routeTile->m_numberOfLines)
{
}

int CGdbRouteTileAccessor::readForm(unsigned elementIndex) const
{
    CGnTraceScope trace(&traceForm);
    if (elementIndex >= m_numberOfElements)
        GN_ASSERT(&traceForm, GnError, 174, s_elementInRange, (s_elementOutOfRange, elementIndex, m_numberOfElements));
    return 2;
}

inline unsigned hasFlag(unsigned value, unsigned flag)
{
    return value & flag;
}

void CGdbRouteTileAccessor::readBasicAttributes(unsigned elementIndex, STileBasicAttributes &attributes) const
{
    CGnTraceScope trace(&traceAttributes);
    if (elementIndex >= m_numberOfElements)
        GN_ASSERT(&traceAttributes, GnError, 194, s_elementInRange,
                  (s_elementOutOfRange, elementIndex, m_numberOfElements));
    attributes.m_codes[STileBasicAttributes::CodeType] = 2;
    attributes.m_29 = -1;
    attributes.setForm(2);
    attributes.m_19 = 0;
    attributes.m_20 = 0;
    attributes.m_8 = 0;
    attributes.m_12 = 0;
    attributes.m_22 = 0;
    attributes.m_23 = 0;
    attributes.m_26 = 0;
    attributes.m_25 = 0;
    attributes.m_24 = 0;
    attributes.m_28 = 0;
    attributes.m_30 = 0;
    const SGdbRouteLine *line = m_routeTile->getLine(elementIndex);
    if (line->hasElement()) {
        const SGdbTileElement *element = m_elements->getElement(line->m_element);
        unsigned value = element->getWayAttributes();
        attributes.m_codes[STileBasicAttributes::CodeClass] = static_cast<unsigned char>(value << 2);
        attributes.m_codes[STileBasicAttributes::CodeLevel] = value >> 20 & 7;
        attributes.m_codes[STileBasicAttributes::CodeKind] = line->m_kind;
        attributes.m_25 = value >> 24 & 1;
        attributes.m_20 = element->m_order;
        attributes.m_30 = attributes.m_25;
        attributes.m_16 = absolute(line->m_to - line->m_from) + 1;
        if (hasFlag(value, 0x4000))
            attributes.m_27 = 3;
        if (hasFlag(value, 0x2000))
            attributes.m_26 = 4;
        else if (hasFlag(value, 0x800))
            attributes.m_26 = 3;
        else if (hasFlag(value, 0x1000))
            attributes.m_26 = 2;
        else
            attributes.m_26 = 1;
        if (hasFlag(value, 0x40000000))
            attributes.m_28 = 2;
        else if (hasFlag(value, 0x18000))
            attributes.m_28 = 1;
        else
            attributes.m_28 = 0;
    } else {
        attributes.m_codes[STileBasicAttributes::CodeClass] = 32;
        attributes.m_codes[STileBasicAttributes::CodeLevel] = 8;
        attributes.m_codes[STileBasicAttributes::CodeKind] = line->m_kind;
        if (line->hasVectors())
            attributes.m_16 = line->m_last + 1;
        else
            attributes.m_16 = line->m_to;
    }
}

void CGdbRouteTileAccessor::readBoundings(unsigned elementIndex, STileRect &rect) const
{
    CGnTraceScope trace(&traceBoundings);
    if (elementIndex < m_numberOfElements) {
        const SGdbRouteLine *line = m_routeTile->getLine(elementIndex);
        if (line->hasElement()) {
            const SGdbTileElement *element = m_elements->getElement(line->m_element);
            rect.m_left = element->left();
            rect.m_top = element->bottom();
            rect.m_right = element->right();
            rect.m_bottom = element->top();
        } else if (line->m_element == SGdbRouteLine::RouteVectors) {
            rect.m_left = rect.m_right = m_route->getVector(line->m_first).m_x;
            rect.m_top = rect.m_bottom = m_route->getVector(line->m_first).m_y;
            for (unsigned short i = 1; i <= line->m_last; i++) {
                const SGdbRouteVector &vector = m_route->getVector(line->m_first + i);
                int x = vector.m_x;
                int y = vector.m_y;
                if (rect.m_left > x)
                    rect.m_left = x;
                if (rect.m_right < x)
                    rect.m_right = x;
                if (rect.m_top > y)
                    rect.m_top = y;
                if (rect.m_bottom < y)
                    rect.m_bottom = y;
            }
        } else if (line->hasPoints() && line->m_to) {
            unsigned short first = line->m_firstPoint;
            int x;
            int y;
            int success = m_routeTile->getPoint(first, &x, &y);
            if (!success)
                GN_ASSERT(&traceBoundings, GnError, 301, s_success, (s_noPoint));
            rect.m_left = rect.m_right = x;
            rect.m_top = rect.m_bottom = y;
            for (unsigned short i = 1; i < line->m_to; i++) {
                success = m_routeTile->getPoint(first + i, &x, &y);
                if (!success)
                    GN_ASSERT(&traceBoundings, GnError, 308, s_success, (s_noPoint));
                if (rect.m_left > x)
                    rect.m_left = x;
                if (rect.m_right < x)
                    rect.m_right = x;
                if (rect.m_top > y)
                    rect.m_top = y;
                if (rect.m_bottom < y)
                    rect.m_bottom = y;
            }
        } else {
            GN_ASSERT(&traceBoundings, GnWarning, 323, s_false, (s_unknownLine));
            rect.clear();
        }
    } else {
        GN_ASSERT(&traceBoundings, GnError, 329, s_elementInRange,
                  (s_elementOutOfRange, elementIndex, m_numberOfElements));
        rect.clear();
    }
}

unsigned short CGdbRouteTileAccessor::readNumberOfPoints(unsigned elementIndex) const
{
    if (elementIndex < m_numberOfElements) {
        const SGdbRouteLine *line = m_routeTile->getLine(elementIndex);
        if (line->hasElement())
            return absolute(line->m_to - line->m_from) + 1;
        if (line->m_element == SGdbRouteLine::RouteVectors)
            return line->m_last + 1;
        return line->m_to;
    }
    GN_LIGHT_ASSERT(false, &traceNumberOfPoints, GnError, 354, s_elementInRange,
                    (s_elementOutOfRange, elementIndex, m_numberOfElements));
    return 0;
}

int CGdbRouteTileElements::hasGap(unsigned index) const
{
    if (m_linesOffset && index + 1 < m_numberOfLines) {
        const SGdbRouteLine *line = reinterpret_cast<const SGdbRouteLine *>(
            reinterpret_cast<const char *>(this) + m_linesOffset) + index;
        const SGdbRouteLine *next = line + 1;
        if (line->getEnd() < next->m_first)
            return 1;
        if (line->hasPoints() && next->hasPoints()) {
            int x1, y1, x2, y2;
            getPoint(line->m_firstPoint + line->m_to - 1, &x1, &y1);
            getPoint(next->m_firstPoint, &x2, &y2);
            if (x1 != x2 || y1 != y2)
                return 1;
        }
        return 0;
    }
    return 0;
}
