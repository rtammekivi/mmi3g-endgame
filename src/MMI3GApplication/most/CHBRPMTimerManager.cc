/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN17CRPMTimerListenerC1EP16CRPMTimerManageri=0x0904ae8c */
#include "CHBCentralResourceManager.h"

extern const CHBTraceInfo timerManagerInfo __asm__("d_09d7daf4");
extern const char timerManagerFile[] __asm__("d_09984b08");
extern const char alreadyStartedText[] __asm__("d_09984b20");
extern const char timerNullText[] __asm__("d_09984b68");

void copyTimerListeners(SRPMTimerListenerEntry *dst, const SRPMTimerListenerEntry *src, int n) __asm__("FUN_0904b3a8");
void copyTimerListeners(SRPMTimerListenerEntry *dst, const SRPMTimerListenerEntry *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, timerManagerFile);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

void CRPMTimerManager::start(int id, int interval)
{
    CHBTrace trace(&timerManagerInfo);
    int i = m_timers.find((int)id);
    CHBTimer *timer = 0;
    CRPMTimerListener *listener = 0;
    if (i == -1) {
        listener = new CRPMTimerListener(this, id);
        timer = new CHBTimer(listener);
        if (!m_timers.insert((int)id, timer))
            hbAssertFailed(91, timerManagerFile);
        if (!m_listeners.insert((int)id, listener))
            hbAssertFailed(92, timerManagerFile);
    } else {
        trace.warning(alreadyStartedText, id);
        listener = m_listeners.at(i).listener;
        timer = m_timers.at(i).timer;
    }
    if (timer)
        timer->start(interval, 1);
    else
        trace.warning(timerNullText, id);
}

void CRPMTimerManager::removeTimer(int id)
{
    int i = m_timers.find((unsigned)id);
    if (i != -1) {
        delete m_timers.at(i).timer;
        m_timers.remove(i, i);
    }
    i = m_listeners.find((unsigned)id);
    if (i != -1) {
        delete m_listeners.at(i).listener;
        m_listeners.remove(i, i);
    }
}
