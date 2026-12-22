/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK7CHBListI11CGMapJVSignEixEi=0x080c0d7c _ZN20CGManeuverAppearanceC1Ev=0x08340e70 _ZN20CGManeuverAppearanceD1Ev=0x08052a70 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGMapJVView.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceProcessEventForTimer __asm__("d_09a6c6a0");

int CGMapJVSignCache::isBusy() const
{
    return m_loading.isSet() || m_pending.isSet();
}

void CGMapJVView::processEvent(CHBTimerEvent *event)
{
    CHBTrace trace(&traceProcessEventForTimer);
    if (m_timer == *event->m_timer)
        requestNextIntersection(&m_timer);
}

template const CGMapJVSign &CHBList<CGMapJVSign>::operator[](int i) const;
