/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 memset=0x0804b7cc memcpy=0x08049910 _ZN10CGDrawBaseC1Ev=0x09336a64 _ZN9CGDrawBoxC1Eiiii=0x08d0b664 */
#include "CGDrawJob.h"
#include "CHBTrace.h"

enum { Trace_Info = 8 };

extern const CHBTraceInfo traceGenerateRouteTile __asm__("d_09d8a934");
extern const char s_tile[] __asm__("s_09a102ac");
extern const char s_base[] __asm__("s_09a102e4");
extern const char s_fill[] __asm__("s_09a10330");
extern const char s_noSplit[] __asm__("s_09a10358");
extern const char s_noPoint[] __asm__("s_09a10380");
extern const char s_endPoint[] __asm__("s_09a103a8");
extern const char s_splitPoint[] __asm__("s_09a103e0");
extern const char s_fewPoints[] __asm__("s_09a1042c");
extern int isFrameShown __asm__("d_09a5f718");

void CGDrawJob::generateSelectedRoute(const CGDrawTilePointer &content, CGDrawObject *const object,
                                      const CGDrawRouteSetting &setting)
{
    CHBTrace trace(&traceGenerateRouteTile);
    CGDrawOrigin point;
    CGDrawBase base;
    if (!calcBaseShift(content, point, 14, &base))
        return;
    trace.info(s_tile, content->left(), content->top(), content->right(), content->bottom(), content->isPending(),
               content->routeType(), content->id(), content->segment());
    trace.info(s_base, base.m_x, base.m_y, base.m_shift, object, content->isOutdated(), setting.firstPoint());
    int firstElement = content->m_data->firstElement(2);
    int lastElement = content->m_data->lastElement(2);
    CGDrawVector position(base.m_x, base.m_y);
    float scale = 1 << base.m_shift;
    m_owner->m_pool->resume(object, scale, 0.0f, position,
                            CGDrawBox(content->left(), content->top(), content->right(), content->bottom()), 3);
    trace.info(s_fill);
    int element;
    for (element = firstElement; element <= lastElement; element++) {
        if ((unsigned short)content->m_data->pointCount(element) > 1) {
            CGDrawRouteStyle *style = getRouteStyle(content, m_owner, setting.aheadLine(), element, 0);
            style->draw(element, setting.firstPoint(), point, m_owner, content, base);
        }
    }
    if (isFrameShown)
        drawTileFrame(object, 0, 1);
    m_owner->m_pool->finish();
    int group = firstElement;
    for (element = firstElement; element <= lastElement; element++) {
        if ((unsigned short)content->m_data->pointCount(element) > 1) {
            CGDrawRouteStyle *style = getRouteStyle(content, m_owner, setting.behindLine(), element, 1);
            m_owner->m_pool->setLine(object, group++, style->line());
        }
    }
    int splitElement;
    int splitPoint;
    CGDrawShapePoint car;
    if (!m_owner->m_isCarShown || content->routeType() != 1 || !determineCarPos(content, splitElement, splitPoint, car)) {
        trace.info(s_noSplit);
        return;
    }
    group = firstElement;
    for (element = firstElement; element < splitElement; element++) {
        int last = (unsigned short)content->m_data->pointCount(element) - 1;
        if (last > 0) {
            if (content->readPoint(element, last, point) != 1) {
                trace.error(s_noPoint, element, last);
                group++;
            } else {
                trace.info(s_endPoint, point.m_x, point.m_y, element, last);
                CGDrawPoint relative((point.m_x - base.m_x) >> base.m_shift, (point.m_y - base.m_y) >> base.m_shift);
                m_owner->m_pool->movePoint(object, group++, relative, last);
            }
        }
    }
    if (splitElement <= lastElement) {
        if ((unsigned short)content->m_data->pointCount(splitElement) > 1) {
            if (trace.isEnabled(Trace_Info))
                trace.info(s_splitPoint, car.m_position.m_x, car.m_position.m_y, splitElement, splitPoint, lastElement,
                           (unsigned short)content->m_data->pointCount(lastElement) - 1, group);
            CGDrawPoint relative((car.m_position.m_x - base.m_x) >> base.m_shift,
                                 (car.m_position.m_y - base.m_y) >> base.m_shift);
            m_owner->m_pool->movePoint(object, group, relative, splitPoint);
        } else {
            trace.warning(s_fewPoints, (unsigned short)content->m_data->pointCount(splitElement));
        }
    }
}
