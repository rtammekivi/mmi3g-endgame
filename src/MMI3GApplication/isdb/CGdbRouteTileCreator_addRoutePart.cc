/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 */
#include "CGdbRouteTileCreator.h"
#include "CGdbRouteMatcher.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceAddRoutePart __asm__("d_098215c8");
extern const char s_firstRawRouteIndex[] __asm__("s_09821198");
extern const char s_indexNotInitialised[] __asm__("s_098211bc");
extern const char s_invalidBagElementIndex[] __asm__("s_098211e0");
extern const char s_bagElementIndex[] __asm__("s_098211fc");
extern const char s_lineExpected[] __asm__("s_09821240");
extern const char s_formIsLine[] __asm__("s_09821274");
extern const char s_invalidStartingPoint[] __asm__("s_098212d4");
extern const char s_nodeStartNodeEnd[] __asm__("s_098212ec");
extern const char s_addedPointNotAdded[] __asm__("s_09821310");
extern const char s_pointIndex[] __asm__("s_09821328");
extern const char s_errorAddingPoint[] __asm__("s_09821350");
extern const char s_invalidCoordinates[] __asm__("s_09821364");
extern const char s_firstPoint[] __asm__("s_0982137c");
extern const char s_lastPoint[] __asm__("s_09821394");
extern const char s_noExtraVectorAtStart[] __asm__("s_098213ac");
extern const char s_hasExtraVectorAtStart[] __asm__("s_098213d0");
extern const char s_invalidRawRouteIndex[] __asm__("s_098213ec");
extern const char s_indexOrder[] __asm__("s_09821404");
extern const char s_indexEndOrder[] __asm__("s_09821440");

static inline unsigned short getNumberOfElements(const CGdbElementBagPointer &bag)
{
    return ((CGdbElementBag *)bag.m_object)->m_elements.getNumberOfElements();
}

static inline const TGdbTileElement &getElement(const CGdbElementBagPointer &bag, int index)
{
    return *(const TGdbTileElement *)((CGdbElementBag *)bag.m_object)->m_elements.getElement(index);
}

void CGdbRouteTileCreator::addRoutePart(const CGdbRoutePartDescription &rpd, const CGdbElementBagPointer &bagPtr)
{
    CGnTraceScope trace(&traceAddRoutePart);
    if (!(rpd.m_firstRawRouteIndex != 0xffff))
        GN_ASSERT(&traceAddRoutePart, GnError, 429, s_firstRawRouteIndex, (s_indexNotInitialised));
    TGdbRouteTileLine rcline;
    rcline.m_firstRawRouteIndex = rpd.m_firstRawRouteIndex;
    rcline.m_numberOfRawRouteVectors = rpd.m_numberOfRawRouteVectors;
    rcline.m_firstExtraPointIndex = 0;
    rcline.m_firstNode = 0;
    rcline.m_lastNode = 0;
    rcline.m_extraPoints = 0;
    rcline.m_attribute = rpd.m_40;
    if (rpd.m_bagElement) {
        if (rpd.m_bag == bagPtr) {
            rcline.m_bagElementIndex = rpd.m_bagElement->m_index;
            if (!(rpd.m_bagElement->m_index < getNumberOfElements(rpd.m_bag)))
                GN_ASSERT(&traceAddRoutePart, GnError, 447, s_bagElementIndex, (s_invalidBagElementIndex));
            if (!(getElement(bagPtr, rpd.m_bagElement->m_index).m_form == 1))
                GN_ASSERT(&traceAddRoutePart, GnError, 448, s_formIsLine, (s_lineExpected));
            if (!(rpd.m_nodeStart <= rpd.m_nodeEnd))
                GN_ASSERT(&traceAddRoutePart, GnError, 449, s_nodeStartNodeEnd, (s_invalidStartingPoint));
            if (rpd.m_direction == CGdbRoutePartDescription::DirectionForward) {
                rcline.m_firstNode = rpd.m_nodeStart;
                rcline.m_lastNode = rpd.m_nodeEnd;
                if (rpd.m_x1 || rpd.m_y1) {
                    rcline.m_extraPoints |= TGdbRouteTileLine::StartPoint;
                    rcline.m_firstExtraPointIndex = addPoint(rpd.m_x1, rpd.m_y1, 1);
                    if (rpd.m_x2 || rpd.m_y2) {
                        rcline.m_extraPoints |= TGdbRouteTileLine::EndPoint;
                        unsigned pi2 = addPoint(rpd.m_x2, rpd.m_y2, 0);
                        if (!(pi2 == rcline.m_firstExtraPointIndex + 1))
                            GN_ASSERT(&traceAddRoutePart, GnError, 464, s_pointIndex, (s_addedPointNotAdded));
                    }
                } else if (rpd.m_x2 || rpd.m_y2) {
                    rcline.m_extraPoints |= TGdbRouteTileLine::EndPoint;
                    rcline.m_firstExtraPointIndex = addPoint(rpd.m_x2, rpd.m_y2, 1);
                }
            } else {
                rcline.m_firstNode = rpd.m_nodeEnd;
                rcline.m_lastNode = rpd.m_nodeStart;
                if (rpd.m_x2 || rpd.m_y2) {
                    rcline.m_extraPoints |= TGdbRouteTileLine::StartPoint;
                    rcline.m_firstExtraPointIndex = addPoint(rpd.m_x2, rpd.m_y2, 1);
                    if (rpd.m_x1 || rpd.m_y1) {
                        rcline.m_extraPoints |= TGdbRouteTileLine::EndPoint;
                        unsigned pi2 = addPoint(rpd.m_x1, rpd.m_y1, 0);
                        if (!(pi2 == rcline.m_firstExtraPointIndex + 1))
                            GN_ASSERT(&traceAddRoutePart, GnError, 487, s_pointIndex, (s_errorAddingPoint));
                    }
                } else if (rpd.m_x1 || rpd.m_y1) {
                    rcline.m_extraPoints |= TGdbRouteTileLine::EndPoint;
                    rcline.m_firstExtraPointIndex = addPoint(rpd.m_x1, rpd.m_y1, 1);
                }
            }
        } else {
            return;
        }
    } else if (rcline.m_numberOfRawRouteVectors == 0) {
        CGnTraceNull debug;
        rcline.m_bagElementIndex = TGdbRouteTileLine::ExtraPoints;
        if (!(rpd.m_x1 || rpd.m_y1))
            GN_ASSERT(&traceAddRoutePart, GnError, 509, s_firstPoint, (s_invalidCoordinates));
        rcline.m_firstExtraPointIndex = addPoint(rpd.m_x1, rpd.m_y1, 1);
        if (!(rpd.m_x2 || rpd.m_y2))
            GN_ASSERT(&traceAddRoutePart, GnError, 511, s_lastPoint, (s_invalidCoordinates));
        if (addPoint(rpd.m_x2, rpd.m_y2, 1) == rcline.m_firstExtraPointIndex)
            rcline.m_lastNode = 1;
        else
            rcline.m_lastNode = 2;
    } else if (rpd.m_isStartClipped || rpd.m_isEndClipped) {
        rcline.m_bagElementIndex = TGdbRouteTileLine::ExtraPoints;
        if (!(rpd.m_x1 || rpd.m_y1))
            GN_ASSERT(&traceAddRoutePart, GnError, 523, s_firstPoint, (s_invalidCoordinates));
        rcline.m_firstExtraPointIndex = addPoint(rpd.m_x1, rpd.m_y1, 1);
        if (!(rpd.m_x2 || rpd.m_y2))
            GN_ASSERT(&traceAddRoutePart, GnError, 525, s_lastPoint, (s_invalidCoordinates));
        if (addPoint(rpd.m_x2, rpd.m_y2, 1) == rcline.m_firstExtraPointIndex)
            rcline.m_lastNode = 1;
        else
            rcline.m_lastNode = 2;
    } else {
        rcline.m_bagElementIndex = TGdbRouteTileLine::RawRoute;
    }
    addRawRouteRange(rcline.m_firstRawRouteIndex, rcline.m_firstRawRouteIndex + rcline.m_numberOfRawRouteVectors);
    if (m_lines && m_lineAmount) {
        CGnTraceNull debug;
        TGdbRouteTileLine &prev = m_lines[m_lineAmount - 1];
        if (rcline.m_firstRawRouteIndex == 0 && rcline.m_numberOfRawRouteVectors == 0 &&
            rcline.m_bagElementIndex == TGdbRouteTileLine::ExtraPoints) {
            if (m_hasExtraVectorAtStart)
                GN_ASSERT(&traceAddRoutePart, GnError, 566, s_hasExtraVectorAtStart, (s_noExtraVectorAtStart));
            m_extraLine = rcline;
            m_hasExtraVectorAtStart = 1;
            return;
        }
        if (!(prev.m_firstRawRouteIndex <= rcline.m_firstRawRouteIndex))
            GN_ASSERT(&traceAddRoutePart, GnError, 573, s_indexOrder, (s_invalidRawRouteIndex));
        if (!(prev.m_firstRawRouteIndex + prev.m_numberOfRawRouteVectors <=
              rcline.m_firstRawRouteIndex + rcline.m_numberOfRawRouteVectors))
            GN_ASSERT(&traceAddRoutePart, GnError, 574, s_indexEndOrder, (s_invalidRawRouteIndex));
        if (rcline.isRawRoute() && prev.isRawRoute() && rcline.isStartOpen() && prev.isEndOpen() &&
            rcline.m_firstRawRouteIndex == prev.m_firstRawRouteIndex + prev.m_numberOfRawRouteVectors &&
            rcline.m_numberOfRawRouteVectors + prev.m_numberOfRawRouteVectors <= MaximumVectorAmount) {
            prev.m_numberOfRawRouteVectors =
                rcline.m_firstRawRouteIndex + rcline.m_numberOfRawRouteVectors - prev.m_firstRawRouteIndex;
            prev.m_extraPoints |= rcline.m_extraPoints;
            return;
        }
    }
    addLine(rcline);
}
