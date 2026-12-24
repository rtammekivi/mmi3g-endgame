/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcpy=0x08049910 */
#include "CGDrawJob.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceCalcRouteRange __asm__("d_09d8a904");
extern const char s_end[] __asm__("s_09a0fdc4");
extern const char s_notPassed[] __asm__("s_09a0fe14");
extern const char s_partiallyPassed[] __asm__("s_09a0fe40");
extern const char s_hasCar[] __asm__("s_09a0fe70");
extern const char s_passed[] __asm__("s_09a0fe98");
extern const char s_previous[] __asm__("s_09a0fec0");
extern const char s_start[] __asm__("s_09a0ff00");
extern const char s_notPassedBefore[] __asm__("s_09a0ff54");
extern const char s_partiallyPassedBefore[] __asm__("s_09a0ff84");
extern const char s_passedBefore[] __asm__("s_09a0ffbc");

int CGDrawJob::calcRouteRangeToUpdate(const CGDrawTilePointer &tile, int &firstElement, int &firstPoint,
                                      CGDrawShapePoint &first, int &lastElement, int &lastPoint,
                                      CGDrawShapePoint &last) const
{
    CHBTrace trace(&traceCalcRouteRange);
    if (!tile->m_data->hasRoute())
        return 0;
    CGDrawShapePoint end;
    unsigned short endElement = 0;
    unsigned short endBefore = 0;
    unsigned short endBehind = 0;
    int relation = findCarPoint(tile, endElement, endBefore, endBehind, end);
    trace.info(s_end, end.m_position.m_x, end.m_position.m_y, endElement, endBefore, endBehind);
    switch (relation) {
    case -1:
        trace.info(s_notPassed);
        return 0;
    case 0:
        if (endBefore == endBehind) {
            trace.info(s_partiallyPassed);
            endElement--;
            endBefore = tile->m_data->pointCount(endElement) - 1;
            if (tile->readPoint(endElement, endBefore, end) != 1)
                return 0;
            endBehind = endBefore;
        } else {
            trace.info(s_hasCar);
        }
        break;
    case 1:
        trace.info(s_passed);
        endElement = tile->m_data->lastElement(2);
        endBefore = tile->m_data->pointCount(endElement) - 1;
        if (tile->readPoint(endElement, endBefore, end) != 1)
            return 0;
        endElement++;
        break;
    default:
        return 0;
    }
    CGDrawRouteId id;
    unsigned short startElement = 0;
    unsigned short startBefore = 0;
    unsigned short startBehind = 0;
    CGDrawShapePoint start;
    int updates;
    int index;
    int isNew = !m_owner->m_route->previousPosition(id, updates, index, start) || !(tile->routeId() == id) ||
                updates != tile->routeUpdates();
    relation = -1;
    if (!isNew) {
        trace.info(s_previous, start.m_position.m_x, start.m_position.m_y, index);
        relation = tile->locate(index, start, startElement, startBefore, startBehind);
        trace.info(s_start, start.m_position.m_x, start.m_position.m_y, startElement, startBefore, startBehind);
    }
    switch (relation) {
    case -1:
        trace.info(s_notPassedBefore);
        startElement = tile->m_data->firstElement(2);
        if (tile->readPoint(startElement, 0, start) != 1)
            return 0;
        startBefore = 0;
        break;
    case 0:
        trace.info(s_partiallyPassedBefore);
        if (startBefore == startBehind) {
            if (endBefore == endBehind)
                return 0;
            unsigned short element = startElement;
            if (tile->readPoint(element, 0, start) != 1)
                return 0;
            startBefore = 0;
        }
        break;
    case 1:
        trace.info(s_passedBefore);
        return 0;
    default:
        return 0;
    }
    firstElement = startElement;
    firstPoint = startBefore;
    first = start;
    lastElement = endElement;
    lastPoint = endBefore;
    last = end;
    return 1;
}
