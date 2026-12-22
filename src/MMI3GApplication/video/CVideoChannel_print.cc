/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CVideoChannel.h"

extern const char msgChannel[] __asm__("s_09517af4");
extern const char msgActiveSource[] __asm__("s_09517b20");
extern const char msgNoActiveSource[] __asm__("s_09517b48");
extern const char msgPendingSource[] __asm__("s_09517b70");
extern const char msgChannelEnd[] __asm__("s_09517b98");

void CVideoChannel::print()
{
    CHBTrace trace(&traceVideoChannel);
    trace.info(msgChannel, m_sink);
    if (m_active)
        trace.info(msgActiveSource, m_active->source());
    else
        trace.info(msgNoActiveSource);
    for (unsigned char i = 0; i < m_pending.count(); i++) {
        CVideoConnection *pending = m_pending[i];
        if (pending)
            trace.info(msgPendingSource, i, m_pending[i]->source());
    }
    trace.info(msgChannelEnd);
}
