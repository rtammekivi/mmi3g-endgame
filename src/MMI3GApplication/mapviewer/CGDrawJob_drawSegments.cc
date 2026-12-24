/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 _ZN18CGDrawSegmentsListC1Ei=0x09338abc _ZN18CGDrawSegmentsListD1Ev=0x0933738c */
#include "CGDrawJob.h"

void CGDrawJob::drawSegments(const CGDrawTilePointer &content, const int &target, const CGDrawRouteSetting &setting,
                             const CGDrawRouteRange &range, const CGDrawBase &base) const
{
    CGDrawSegmentsList list(20);
    collectSegments(content, setting, range, list);
    for (int i = 0; i < list.m_count; i++) {
        CGDrawSegments segments = list.at(i);
        if (segments.m_content) {
            CGDrawRouteStyle *style = getRouteStyle(content, m_owner, segments.m_style, segments.m_element, range.m_isAhead == 0);
            style->draw(content, m_owner, target, segments.m_symbol, segments, base);
        }
    }
}
