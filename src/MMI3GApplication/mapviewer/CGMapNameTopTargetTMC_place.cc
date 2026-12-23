/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#define MAPNAME_FILE "s_09a005e0"
#include "CHBTrace.h"
#include "CGMapNameTopTargetTMC.h"

extern const CHBTraceInfo tracePlace __asm__("d_09d85d3c");
extern const char textType[] __asm__("s_09a00678");

int CGMapNameTopTargetTMC::place(CGMapNameContext *view, int changes, CGMapNameDrawContext *const context, int mode)
{
    CHBTrace trace(&tracePlace);
    m_position = m_geoPosition;
    view->toDisplay(m_position);
    enum { HitCount = 5 };
    SGMapCollisionHit hits[HitCount];
    int isFree = check(view->m_collision, (int)hits, HitCount) != CGMapCollision::ResultOccupied;
    if (m_type <= TypeTmc) {
        if (!isFree) {
            int isIgnored = 1;
            for (int i = HitCount - 1; i >= 0; i--) {
                if (hits[i].m_name) {
                    trace.info(textType, hits[i].m_name->m_type);
                    if (hits[i].m_name->m_type <= TypeTmc)
                        isIgnored = 0;
                }
            }
            isFree = isIgnored;
        }
    }
    if (mode == 1) {
        if (isFree && m_target.image() && (changes & 6)) {
            if (m_type == TypeTmcMessage && m_style && !m_style->isMessageVisible(m_zoom))
                release(context);
            if (m_type == TypeTopTarget && m_style && !m_style->isTargetInRange(m_zoom))
                release(context);
            if (m_type <= TypeTmc && m_style && !m_style->isIconVisible(m_zoom))
                release(context);
        }
    }
    m_zoom = view->m_zoom;
    return isFree;
}
