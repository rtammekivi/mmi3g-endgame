/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPIPodAutoplay.h"

extern const CHBTraceInfo traceParentFolder __asm__("d_09cf8b20");
extern const char listFilter[] __asm__("s_095f50f0");
extern const char msgUnknownFolder[] __asm__("s_095f51e4");
extern const char msgWrongSession[] __asm__("s_095f5220");
extern const char msgReturned[] __asm__("s_095f5288");

void CPIPodAutoplayStrategy::onParentFolderEntered()
{
    CHBTrace trace(&traceParentFolder);
    if (isAborted())
        return;
    if (m_levels.count() <= 0) {
        trace.error(msgUnknownFolder);
        abort();
        return;
    }
    if (m_session != m_explorer->session()) {
        trace.warning(msgWrongSession, m_explorer->session(), m_session);
        return;
    }
    if (trace.isEnabled(64))
        trace.debug(msgReturned, m_levels.count(), m_levels.last().m_entry.m_title.c_str(), m_levels.last().m_offset - 1);
    m_explorer->requestEntries(&m_entriesListener, m_session, m_levels.last().m_offset, 1, listFilter);
}
