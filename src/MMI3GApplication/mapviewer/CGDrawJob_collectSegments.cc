/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcpy=0x08049910 _ZN20CGDrawRouteRangeListC1Ei=0x09338abc _ZN20CGDrawRouteRangeListD1Ev=0x0933738c */
#include "CGDrawJob.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceCollectFragments __asm__("d_09d8a928");
extern const char s_behindTile[] __asm__("s_09a10654");
extern const char s_fragment[] __asm__("s_09a10698");
extern const char s_noLastPoint[] __asm__("s_09a106d4");
extern const char s_noPoint[] __asm__("s_09a1070c");
extern const char s_noElementPoint[] __asm__("s_09a1073c");
extern const char s_splitFragment[] __asm__("s_09a10770");

void CGDrawJob::collectSegments(const CGDrawTilePointer &content, const CGDrawRouteSetting &setting,
                                const CGDrawRouteRange &range, CGDrawRouteRangeList &fragments) const
{
    CHBTrace trace(&traceCollectFragments);
    CGDrawRouteRange current = range;
    CGDrawRouteRangeList ranges(20);
    int index;
    for (index = 0; index < setting.partCount(); index++) {
        int point;
        int element;
        if (findSplitPoint(content, setting.part(index).m_last, element, point) >= 0) {
            trace.info(s_behindTile, index, content->isPending(), content->routeType(), content->id(), content->segment());
            break;
        }
    }
    for (; index < setting.partCount(); index++) {
        if (!setting.part(index).m_isUsed)
            continue;
        if (!splitRoute(content, setting.part(index).m_first, range, current, ranges))
            break;
        current.m_isActive = 1;
        current.m_firstPoint = range.m_firstPoint + 1;
        if (range.m_isAhead)
            current.m_line = setting.part(index).m_aheadLine;
        else
            current.m_line = setting.part(index).m_behindLine;
        if (!splitRoute(content, setting.part(index).m_last, range, current, ranges))
            break;
        current.m_isActive = range.m_isActive;
        current.m_line = range.m_line;
    }
    current.m_last.m_element = range.m_last.m_element;
    current.m_last.m_point = range.m_last.m_point;
    current.m_end = range.m_end;
    ranges.append(current);
    for (int i = 0; i < ranges.count(); i++) {
        CGDrawRouteRange &fragment = ranges.at(i);
        trace.info(s_fragment, fragment.m_first.m_element, fragment.m_first.m_point, fragment.m_last.m_element,
                   fragment.m_last.m_point, fragment.m_line);
        int element = fragment.m_first.m_element;
        int lastPoint = (unsigned short)content->m_data->pointCount(element) - 1;
        if (lastPoint < 0) {
            trace.error(s_noLastPoint, i, lastPoint);
            continue;
        }
        CGDrawShapePoint last;
        if (content->readPoint(element, lastPoint, last) != 1) {
            trace.error(s_noPoint, lastPoint);
            continue;
        }
        for (element++; element <= fragment.m_last.m_element; element++) {
            CGDrawShapePoint first;
            unsigned short next = element;
            if (content->readPoint(next, 0, first) != 1) {
                trace.error(s_noElementPoint, element);
            } else if (first.x() != last.x() || first.y() != last.y()) {
                fragments.append(fragment);
                fragments.last().m_last.m_element = element - 1;
                fragments.last().m_last.m_point = lastPoint;
                fragments.last().m_end.clear();
                fragment.m_first.m_element = element;
                fragment.m_first.m_point = 0;
                fragment.m_begin.clear();
                trace.info(s_splitFragment, fragments.last().m_first.m_element, fragments.last().m_first.m_point,
                           fragments.last().m_last.m_element, fragments.last().m_last.m_point, fragment.m_first.m_element,
                           fragment.m_first.m_point, fragment.m_last.m_element, fragment.m_last.m_point);
            }
            lastPoint = (unsigned short)content->m_data->pointCount(next) - 1;
            if (lastPoint < 0) {
                trace.error(s_noLastPoint, i, lastPoint);
                break;
            }
            if (content->readPoint(next, lastPoint, last) != 1) {
                trace.error(s_noPoint, lastPoint);
                break;
            }
        }
        fragments.append(fragment);
    }
}
