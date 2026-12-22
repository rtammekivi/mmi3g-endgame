/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mme */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#pragma interface
#include "CHBTrace.h"
#include "CPMMETracksessionManager.h"

extern const CHBTraceInfo t087afd48 __asm__("d_09cf9aa0");
extern const char ma087afd48[] __asm__("s_0960a010");
extern const char mb087afd48[] __asm__("s_0960a04c");
extern const char mc087afd48[] __asm__("s_0960a090");
extern const char md087afd48[] __asm__("s_0960a0c4");

struct CTimeoutEvent {
    char m_pad[20];
    int m_20;
};

int timerOwns087afd48(int id, CTracksessionTimer *timer) __asm__("FUN_080949b0");

void CPMMETracksessionManager::onTimeout(const CTimeoutEvent *event)
{
    CHBTrace trace(&t087afd48);
    if (timerOwns087afd48(event->m_20, &m_timer)) {
        m_timer.stop();
        trace.info(ma087afd48, m_topState, m_sessionState);
        switch (m_topState) {
        case 1:
            if (m_sessionState == 3) {
                m_pendingTopState = 0;
                m_sessionState = 0;
                trace.info(mb087afd48);
            }
            break;
        case 2:
            if (m_sessionState == 3) {
                m_sessionState = 0;
                if (m_pendingTopState == 1) {
                    trace.info(mc087afd48);
                    m_pendingTopState = 0;
                    m_lastModeId = m_pending.m_lastModeId;
                    m_establishedMedium = m_pending.m_medium;
                    m_medium = m_manager->getMedium(m_pending.m_medium);
                    triggerMediumEstablished(m_pending.m_query);
                } else {
                    m_trackChanging = 1;
                    trace.info(md087afd48);
                }
            }
            break;
        }
    }
}
