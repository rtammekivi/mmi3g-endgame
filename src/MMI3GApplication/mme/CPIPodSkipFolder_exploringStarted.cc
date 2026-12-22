/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN16SSkipFolderLevelC1Ev=0x087b5a34 _ZN16SSkipFolderLevelD1Ev=0x087b5a54 _ZN12CPFolderPathC1Ev=0x08774414 _ZN12CPFolderPathD1Ev=0x08776d68 */
#include "CPIPodSkipFolder.h"

extern const CHBTraceInfo traceExploringStarted __asm__("d_09cf9d5c");
extern const char msgExploringFailed[] __asm__("s_0960e18c");
extern const char nameAborted[] __asm__("s_0960e1f8");
extern const char nameNotAborted[] __asm__("s_0960e200");
extern const char nameEnabled[] __asm__("s_0960e20c");
extern const char nameDisabled[] __asm__("s_0960e214");
extern const char msgClosing[] __asm__("s_0960e220");
extern const char msgStarted[] __asm__("s_0960e274");

void CPIPodSkipFolder::onExploringStarted()
{
    CHBTrace trace(&traceExploringStarted);
    if (m_explorer->result()) {
        trace.error(msgExploringFailed, m_msid);
        m_status = STATUS_IDLE;
    } else {
        m_status = STATUS_EXPLORING;
        m_session = m_explorer->session();
        if (isAborted() || !m_enabled) {
            trace.error(msgClosing, isAborted() ? nameAborted : nameNotAborted, m_enabled ? nameEnabled : nameDisabled,
                        m_session);
            reset();
            return;
        }
        if (startQueuedRequest())
            return;
        trace.info(msgStarted, m_session, m_explorer->entryCount(), m_msid);
        m_levels[m_levels.count() - 1].m_childCount = m_explorer->entryCount();
        enterNextChild();
    }
}
