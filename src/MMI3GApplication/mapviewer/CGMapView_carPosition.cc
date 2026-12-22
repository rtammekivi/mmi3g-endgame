/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGMapView.h"
#include "CHBTrace.h"

extern const CHBTraceInfo carPositionTrace __asm__("d_09d0d2e8");
extern const char carPositionText[] __asm__("s_09833ffc");

void CGMapView::carPositionChanged()
{
    CHBTrace trace(&carPositionTrace);
    m_drawing.m_changes |= 64;
    if (m_carPosition) {
        m_window.m_carPosition = m_carPosition->position();
        if (!m_viewMode.m_isTransition)
            followCar();
        else if (!m_viewMode.m_mode) {
            trace.info(carPositionText);
            m_camera.moveTo(m_carTracker->camera(), 0, 1);
        } else if (!m_isJobPending)
            update();
    } else
        update();
}
