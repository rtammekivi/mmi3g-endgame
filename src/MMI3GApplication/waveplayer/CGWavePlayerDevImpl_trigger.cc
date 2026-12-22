/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CWavePlayJobC1EP14CHBGWavePlayer=0x0854b684 */
#include "CGWavePlayerPlayStates.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceWavePlayer __asm__("d_09cdfe90");
extern const char sFile[] __asm__("s_095557e8");
extern const char sNoWorkerThread[] __asm__("s_09556ba4");
extern const char sNoValidSetUp[] __asm__("s_09556bf8");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

bool CGWavePlayerDevImpl::triggerSendPlayToHW()
{
    CHBTrace trace(&traceWavePlayer);
    bool triggered = m_setUp.index() != 0;
    if (triggered == true) {
        CWavePlayJob *job = new CWavePlayJob(m_player);
        m_jobIndices.insert(job->m_runnable, m_setUp.index());
        SWaveThreadId threadId = m_threadPool.start(*job);
        if ((noThread == threadId) == true) {
            hbAssertFailed(1323, sFile);
            triggered = false;
            trace.error(sNoWorkerThread, m_instanceId);
        }
    } else {
        trace.warning(sNoValidSetUp, m_instanceId);
    }
    return triggered;
}
