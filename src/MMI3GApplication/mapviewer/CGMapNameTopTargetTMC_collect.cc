/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CGMapNameC2Ev=0x0929fafc _ZN15CGMapNameTargetC1Ev=0x09346d24 _ZN21CGMapNameTopTargetTMCC1Ev=0x09299018 _ZN9CGMapNameD2Ev=0x0929fb34 _ZN21CGMapNameTopTargetTMCD1Ev=0x0929908c _ZN21CGMapNameTopTargetTMCD0Ev=0x092990d0 _ZTV21CGMapNameTopTargetTMC=0x09a00580 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CGMapNameRectC1Ev=0x080bbd60 _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 */
#define MAPNAME_FILE "s_09a005e0"
#include "CHBTrace.h"
#include "CGMapNameTopTargetTMC.h"

extern const CHBTraceInfo traceCollect __asm__("d_09d85d54");
extern const char s_collect[] __asm__("s_09a00680");
extern const char s_faceRect[] __asm__("s_09a0069c");

int CGMapNameTopTargetTMC::collect(CGMapNameContext *view, CGMapNameContext *faceView, const SGMapNamePoint &point, int radius,
                                   CGMapObjectSelection *const hits)
{
    CHBTrace trace(&traceCollect);
    trace.info(s_collect, point.x(), point.y(), radius);
    int isFound = 0;
    if (faceView) {
        CGMapNameRect rect;
        boundingRect(rect, faceView);
        trace.info(s_faceRect, rect.m_origin.x(), rect.m_origin.y(), rect.m_origin.x() + rect.m_size.width(), rect.m_origin.y() + rect.m_size.height());
        if (isNearRect(rect.m_origin.x(), rect.m_origin.y(), rect.m_origin.x() + rect.m_size.width(),
                       rect.m_origin.y() + rect.m_size.height(), point, radius))
            isFound = addHit(hits, point, &rect);
    } else {
        SGMapNamePoint from;
        SGMapNamePoint to;
        if (m_target.isFace() && m_type <= TypeTmc) {
            SGMapNamePoint size;
            SGMapNamePoint anchor;
            if (m_style && m_style->iconBounds(&size, &anchor, m_type == TypeTmcSmall)) {
                SGMapNamePoint position(&m_geoPosition);
                view->toDisplay(position);
                from = position - anchor;
                while (0)
                    ;
                to = from + size;
            }
        } else {
            displayBounds(&from, &to);
        }
        if (isNearRect(from.x(), from.y(), to.x(), to.y(), point, radius)) {
            CGMapNameRect rect(from, SGMapNameSize(to.x() - from.x(), to.y() - from.y()));
            isFound = addHit(hits, point, &rect);
        }
    }
    return isFound;
}
