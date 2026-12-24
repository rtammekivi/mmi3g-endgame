/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CGDrawBaseC1Ev=0x09336a64 */
#include "CGDrawJob.h"
#include "CHBTrace.h"

enum { Trace_Info = 8, Trace_Notice = 0x20, Trace_Debug = 0x40 };

extern const CHBTraceInfo traceSetCarPos __asm__("d_09d8a910");
extern const char s_tile[] __asm__("s_09a10080");
extern const char s_base[] __asm__("s_09a100a4");
extern const char s_noPoint[] __asm__("s_09a100ec");
extern const char s_passedElement[] __asm__("s_09a1010c");
extern const char s_passedAll[] __asm__("s_09a10150");
extern const char s_car[] __asm__("s_09a10174");
extern const char s_relative[] __asm__("s_09a101a8");
extern const char s_fewPoints[] __asm__("s_09a101c4");
extern const char s_noFirstPoint[] __asm__("s_09a101ec");
extern const char s_lastGroup[] __asm__("s_09a1020c");

void CGDrawJob::generateSplitRoute(const CGDrawTilePointer &content, CGDrawObject *const object)
{
    CHBTrace trace(&traceSetCarPos);
    if (trace.isEnabled(Trace_Info) && trace.isEnabled(Trace_Debug))
        trace.debug(s_tile, content->isPending(), content->routeType(), content->id(), content->segment(),
                    content->isOutdated());
    int firstElement;
    int firstPoint;
    CGDrawShapePoint previous;
    int lastElement;
    int lastPoint;
    CGDrawShapePoint car;
    if (!calcRouteRangeToUpdate(content, firstElement, firstPoint, previous, lastElement, lastPoint, car))
        return;
    CGDrawBase base;
    if (!calcBaseShift(content, car.m_position, 14, &base))
        return;
    int group = content->m_data->firstElement(2);
    int element;
    int end = lastElement < firstElement ? lastElement : firstElement;
    for (element = group; element < end; element++)
        group += (unsigned short)content->m_data->pointCount(element) > 1;
    if (trace.isEnabled(Trace_Info) && trace.isEnabled(Trace_Debug))
        trace.debug(s_base, base.m_x, base.m_y, base.m_shift, firstElement, lastElement - 1);
    for (; element < lastElement; element++) {
        int last = (unsigned short)content->m_data->pointCount(element) - 1;
        if (last > 0) {
            CGDrawShapePoint point;
            if (content->readPoint(element, last, point) != 1) {
                if (trace.isEnabled(Trace_Notice))
                    trace.notice(s_noPoint, element, last);
                group++;
            } else {
                CGDrawPoint relative((point.x() - base.m_x) >> base.m_shift, (point.y() - base.m_y) >> base.m_shift);
                if (trace.isEnabled(Trace_Info) && trace.isEnabled(Trace_Debug))
                    trace.debug(s_passedElement, point.x(), point.y(), element, group, last, relative.x(), relative.y());
                m_owner->m_pool->movePoint(object, group++, relative, last);
            }
        }
    }
    if (element > content->m_data->lastElement(2)) {
        if (trace.isEnabled(Trace_Info))
            trace.info(s_passedAll);
        return;
    }
    int next = element + 1;
    if ((unsigned short)content->m_data->pointCount(element) > 1) {
        if (trace.isEnabled(Trace_Debug))
            trace.debug(s_car, car.m_position.m_x, car.m_position.m_y, content->id(), content->segment(), element, lastPoint);
        CGDrawPoint relative((car.x() - base.m_x) >> base.m_shift, (car.y() - base.m_y) >> base.m_shift);
        if (trace.isEnabled(Trace_Info) && trace.isEnabled(Trace_Debug))
            trace.debug(s_relative, group, relative.x(), relative.y());
        m_owner->m_pool->movePoint(object, group++, relative, lastPoint);
    } else if (trace.isEnabled(Trace_Notice)) {
        trace.notice(s_fewPoints, element, (unsigned short)content->m_data->pointCount(element));
    }
    for (element = next; element <= firstElement; element++) {
        if ((unsigned short)content->m_data->pointCount(element) > 1) {
            CGDrawShapePoint point;
            if (content->readPoint(element, 0, point) != 1) {
                if (trace.isEnabled(Trace_Notice))
                    trace.notice(s_noFirstPoint, element);
                group++;
            } else {
                CGDrawPoint relative((point.x() - base.m_x) >> base.m_shift, (point.y() - base.m_y) >> base.m_shift);
                m_owner->m_pool->movePoint(object, group++, relative, 0);
            }
        }
    }
    if (trace.isEnabled(Trace_Info) && trace.isEnabled(Trace_Debug))
        trace.debug(s_lastGroup, group - 1);
}
