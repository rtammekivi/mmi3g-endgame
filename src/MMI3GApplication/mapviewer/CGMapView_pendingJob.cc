/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CGMapView.h"

extern const CHBTraceInfo pendingJobTrace __asm__("d_09d0d228");
extern const char pendingJobFormat[] __asm__("s_09833a44");

enum { DrawJobPriority = 127 };

int isWaitingForMapData(const CGMapView *view) __asm__("FUN_08d33d54") __attribute__((pure));

void CGMapView::startPendingJob()
{
    CHBTrace trace(&pendingJobTrace);
    trace.info(pendingJobFormat, m_window.m_isReady, ::isWaitingForMapData(this));
    if (m_window.m_isReady && !::isWaitingForMapData(this)) {
        if (m_job) {
            m_job->setToken(m_viewMode.m_token);
            m_window.m_isReady = 1;
        }
        m_isInterrupted = 0;
        m_jobs.add(m_job, DrawJobPriority);
        m_job = 0;
    }
}
