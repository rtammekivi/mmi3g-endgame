/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 */
#include "CGMapViewportTransition.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceStart __asm__("d_09d8bd68");
extern const CHBTraceInfo traceProcessTimerEvent __asm__("d_09d8bd5c");
extern const char msgInvalidStart[] __asm__("s_09a168e0");
extern const char msgInvalidEvent[] __asm__("s_09a16910");

void CGMapViewportTransition::stop()
{
    if (!m_timer.isRunning())
        return;
    m_timer.stop();
    m_view->stopJob();
}

void CGMapViewportTransition::start(const CGMapViewportCamera &from, const CGMapViewportCamera &to, int interval)
{
    CHBTrace trace(&traceStart);
    if (!m_x || !m_y || !m_rotation || !m_scale) {
        trace.info(msgInvalidStart);
        return;
    }
    m_x->set(from.m_center.m_x, to.m_center.m_x, 100.0f, 0.0f);
    m_y->set(from.m_center.m_y, to.m_center.m_y, 100.0f, 0.0f);
    m_rotation->set(from.m_rotation, from.m_rotation > 180 ? to.m_rotation + 360 : to.m_rotation, 1.0f, 0.0f);
    m_scale->set(from.m_scale, to.m_scale, 1000.0f, 0.0f);
    m_camera = from;
    m_view->setCamera(m_camera, 0);
    m_view->startJob();
    m_timer.start(interval, -1);
}

void CGMapViewportTransition::processTimerEvent()
{
    CHBTrace trace(&traceProcessTimerEvent);
    if (!m_x || !m_y || !m_rotation || !m_scale) {
        trace.info(msgInvalidEvent);
        return;
    }
    int isChanged = 0;
    if (!m_x->isFinished()) {
        m_camera.m_center.m_x = m_x->next(1);
        isChanged = 1;
    }
    if (!m_y->isFinished()) {
        const float y = m_y->next(1);
        m_camera.m_center.m_y = y;
        isChanged = 1;
    }
    if (!m_rotation->isFinished()) {
        const float rotation = m_rotation->next(1);
        m_camera.m_rotation = (short)rotation;
        isChanged = 1;
    }
    if (!m_scale->isFinished()) {
        m_camera.m_scale = m_scale->next(1);
        isChanged = 1;
    }
    if (isChanged)
        m_view->setCamera(m_camera, 0);
    else
        stop();
}
