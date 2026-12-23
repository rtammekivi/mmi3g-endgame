/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
#include "CGnTrace.h"
#include "CTileElementAccessor.h"

extern const CGnTraceContext traceGetBasicAttributes __asm__("d_099f62bc");
extern const CGnTraceContext traceGetBoundings __asm__("d_099f62c8");
extern const CGnTraceContext traceGetNumberOfPoints __asm__("d_099f62d4");
extern const CGnTraceContext traceGetPoints __asm__("d_099f62e0");
extern const char s_isFirstElement[] __asm__("s_099f6214");
extern const char s_empty[] __asm__("d_099f6228");

void CTrailTileAccessor::getBasicAttributes(unsigned short elementIndex, TElementAttributes &attributes) const
{
    if (elementIndex == 0) {
        attributes.m_kind = TElementAttributes::Kind_Trail;
        attributes.m_category = 0;
        attributes.m_4 = 0;
        attributes.m_6 = 0;
        attributes.m_8 = 0;
        attributes.m_12 = 0;
        attributes.m_pointAmount = m_numberOfPoints;
        attributes.m_18 = 2;
        attributes.m_priority = 0;
        attributes.m_22 = 0;
        attributes.m_23 = 0;
        attributes.m_25 = 0;
        attributes.m_26 = 0;
        attributes.m_27 = 0;
        attributes.m_29 = 0;
        attributes.m_30 = 0;
    } else {
        GN_LIGHT_ASSERT(elementIndex == 0, &traceGetBasicAttributes, GnError, 181, s_isFirstElement, (s_empty));
    }
}

void CTrailTileAccessor::getBoundings(unsigned short elementIndex, TElementBounds &bounds) const
{
    GN_LIGHT_ASSERT(elementIndex == 0, &traceGetBoundings, GnError, 192, s_isFirstElement, (s_empty));
    bounds.m_left = m_content->m_left;
    bounds.m_bottom = m_content->m_bottom;
    bounds.m_right = m_content->m_right;
    bounds.m_top = m_content->m_top;
}

unsigned short CTrailTileAccessor::getNumberOfPoints(unsigned short elementIndex) const
{
    GN_LIGHT_ASSERT(elementIndex == 0, &traceGetNumberOfPoints, GnError, 207, s_isFirstElement, (s_empty));
    return m_numberOfPoints;
}

unsigned short CTrailTileAccessor::getPoints(unsigned short elementIndex, unsigned short firstPoint, unsigned short pointAmount, CElementPointReceiver &receiver) const
{
    GN_LIGHT_ASSERT(elementIndex == 0, &traceGetPoints, GnError, 229, s_isFirstElement, (s_empty));
    unsigned short amount = 0;
    if (m_points) {
        for (unsigned short i = firstPoint; i < numberOfPoints(); i++) {
            if (receiver.addPoint(i, m_points[static_cast<int>(i)].m_x, m_points[static_cast<int>(i)].m_y, 0))
                amount++;
        }
    }
    return amount;
}
