/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBGWavePlayer.h"

void CHBGWavePlayer::clearThreadId()
{
    if (noThread != m_threadId) {
        m_threadMutex.lock();
        m_threadId = noThread;
        m_threadMutex.unlock();
    }
}

bool CHBGWavePlayer::needsData(const CWaveSetUp &setUp)
{
    bool needed = false;
    if ((unsigned)m_job.m_filled < (unsigned)m_fragmentSize) {
        if (m_job.m_repeats < setUp.repeatCount()) {
            if (m_job.m_state != PLAY_END)
                needed = true;
        } else if (m_job.m_state <= PLAY_ONCE) {
            needed = true;
        }
    }
    return needed;
}
