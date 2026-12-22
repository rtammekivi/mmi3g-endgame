/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPIPodAutoplay.h"

extern const CHBTraceInfo traceFirstTrack __asm__("d_09cf8b14");
extern const char msgExploringFailed[] __asm__("s_095f5458");
extern const char msgAborted[] __asm__("s_095f62a0");
extern const char msgEnterRoot[] __asm__("s_095f6300");

void CPIPodAutoplayStrategy::onFirstTrackStrategyStarted()
{
    CHBTrace trace(&traceFirstTrack);
    if (isAborted()) {
        if (!m_explorer->result()) {
            if (trace.isEnabled(64))
                trace.debug(msgAborted, m_explorer->session());
            m_explorer->closeSession(&m_sessionListener, m_explorer->session());
        }
        return;
    }
    if (!m_explorer->result()) {
        m_session = m_explorer->session();
        m_data->m_session = m_session;
        trace.info(msgEnterRoot);
        onMusicRootEntered();
    } else {
        trace.error(msgExploringFailed, m_explorer->result());
        abort();
    }
}
