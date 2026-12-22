/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
/* asmtree-syms: */
#include "CASWDLFileCopyThread.h"
#include "CHBTrace.h"

extern const CHBTraceInfo s_trace __asm__("d_09ce5210");

int CASWDLFileCopyThreadWrite::execute()
{
    CHBTrace trace(&s_trace);
    if (m_copy->m_isCancelled) {
        if (!m_copy->m_isReported)
            m_copy->m_cancelled.send();
        return 500;
    }
    if (*m_copy->m_isStopped || *m_copy->m_isFailed) {
        m_isRunning = 0;
        m_copy->finish(0);
        return 200;
    }
    if (*m_copy->m_isFinished) {
        m_copy->finish(0);
        return 500;
    }
    if (!m_isRunning) {
        m_copy->m_started.send();
        m_isRunning = 1;
    }
    m_copy->writeBlock();
    return 0;
}
