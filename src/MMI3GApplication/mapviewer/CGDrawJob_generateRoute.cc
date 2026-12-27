/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 memset=0x0804b7cc memcpy=0x08049910 _ZN10CGDrawBaseC1Ev=0x09336a64 _ZN9CGDrawBoxC1Eiiii=0x08d0b664 _ZN19CGRouteTileAccessorC1Ev=0x0925a6d4 _ZN19CGRouteTileAccessorD1Ev=0x0925a6fc */
#include "CGDrawJob.h"
#include "CHBTrace.h"

class CGRouteTileAccessor {
public:
    CGRouteTileAccessor();
    ~CGRouteTileAccessor();

private:
    void *m_tile;
};

extern const CHBTraceInfo traceGenerateRouteTile __asm__("d_09d8a934");
extern const char s_routeTile[] __asm__("s_09a107b4");
extern const char s_routeParts[] __asm__("s_09a107d8");

void CGDrawJob::generateRoute(const CGDrawTilePointer &content, CGDrawObject *const object, const CGDrawRouteSetting &setting,
                              int relation)
{
    CHBTrace trace(&traceGenerateRouteTile);
    CGRouteTileAccessor accessor;
    unsigned short element = 0;
    unsigned short first = 0;
    unsigned short second = 0;
    CGDrawOrigin position;
    int hasCar = 0;
    if (m_owner->m_isCarShown && content->routeType() == 1 && !findCarPoint(content, element, first, second, position))
        hasCar = 1;
    if (!hasCar || (!first && !second))
        reinterpret_cast<CGDrawRouteEnd &>(position).clear();
    CGDrawBase base;
    if (!calcBaseShift(content, position, 14, &base))
        return;
    trace.info(s_routeTile, content->isPending(), content->routeType(), content->id(), content->segment());
    trace.info(s_routeParts, content->isOutdated(), setting.firstPoint(), element, first, second, relation, hasCar);
    int firstElement = content->m_data->firstElement(2);
    int lastElement = content->m_data->lastElement(2);
    int lastPoint = (unsigned short)content->m_data->pointCount(lastElement) - 1;
    CGDrawRouteRange range;
    int target = 0;
    m_owner->m_pool->resume(object, 1 << base.m_shift, 0.0f, CGDrawVector(base.m_x, base.m_y),
                            CGDrawBox(content->left(), content->top(), content->right(), content->bottom()), 3);
    range.m_isActive = setting->m_isActive;
    range.m_firstPoint = setting->m_firstPoint;
    if (relation) {
        range.m_isAhead = 0;
        range.m_line = setting.behindLine();
        range.m_first.m_element = firstElement;
        range.m_first.m_point = 0;
        range.m_begin.clear();
        range.m_last.m_element = lastElement;
        range.m_last.m_point = lastPoint;
        range.m_end.clear();
        drawSegments(content, target, setting, range, base);
    } else if (hasCar) {
        range.m_isAhead = 0;
        range.m_line = setting.behindLine();
        range.m_first.m_element = firstElement;
        range.m_first.m_point = 0;
        range.m_begin.clear();
        range.m_last.m_element = element;
        range.m_last.m_point = first;
        range.m_end = position;
        drawSegments(content, target, setting, range, base);
        range.m_isAhead = 1;
        range.m_line = setting.aheadLine();
        range.m_first.m_element = element;
        range.m_first.m_point = second;
        range.m_begin = position;
        range.m_last.m_element = lastElement;
        range.m_last.m_point = lastPoint;
        range.m_end.clear();
        drawSegments(content, target, setting, range, base);
    } else {
        range.m_isAhead = 1;
        range.m_line = setting.aheadLine();
        range.m_first.m_element = firstElement;
        range.m_first.m_point = 0;
        range.m_begin.clear();
        range.m_last.m_element = lastElement;
        range.m_last.m_point = lastPoint;
        range.m_end.clear();
        drawSegments(content, target, setting, range, base);
    }
    m_owner->m_pool->finish();
}
