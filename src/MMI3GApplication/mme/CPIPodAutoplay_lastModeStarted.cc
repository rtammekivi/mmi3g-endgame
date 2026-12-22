/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN14SAutoplayLevelC1Ev=0x0878c4c0 _ZN14SAutoplayLevelC1ERKS_=0x0878c4f8 _ZN9CPlaylistC1Ev=0x08774414 _ZN9CPlaylistC1ERKS_=0x08780498 _ZN9CPlaylistD1Ev=0x08776d68 _ZN9CLastModeD1Ev=0x0878c6d4 */
#include "CPIPodAutoplay.h"

extern const CHBTraceInfo traceLastModeStarted __asm__("d_09cf8b08");
extern "C" int TraceEvent(int code, ...) __asm__("FUN_0804b9c4");
extern "C" int formatText(char *text, const char *format, ...) __asm__("FUN_0804bf58");
void *clearMemory(void *p, int c, unsigned n) __asm__("FUN_0804b7cc");
extern const char msgAborted[] __asm__("s_095f57a8");
extern const char msgOffsetTooLarge[] __asm__("s_095f5810");
extern const char fmtOffsetTooLarge[] __asm__("s_095f58b4");
extern const char msgGetEntry[] __asm__("s_095f5900");
extern const char listFilter[] __asm__("s_095f50f0");
extern const char msgBrowseFailed[] __asm__("s_095f5950");
extern const char eventBrowseFailed[] __asm__("s_095f59b4");

void CPIPodAutoplayStrategy::onLastModeStrategyStarted()
{
    CHBTrace trace(&traceLastModeStarted);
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
        int offset = m_data->m_lastMode.m_24 & 0xffffff;
        if ((unsigned)offset >= (unsigned)m_explorer->entryCount()) {
            trace.warning(msgOffsetTooLarge, offset, m_explorer->entryCount());
            char text[200];
            clearMemory(text, 0, sizeof(text));
            formatText(text, fmtOffsetTooLarge, offset, m_explorer->entryCount());
            TraceEvent(0x30000020, 501, text);
            enterFirstFolder();
        } else {
            trace.info(msgGetEntry, offset);
            m_explorer->requestEntries(&m_lastModeListener, m_session, offset + 1, 1, listFilter);
        }
    } else {
        trace.error(msgBrowseFailed);
        TraceEvent(0x30000020, 501, eventBrowseFailed);
        startFirstTrack();
    }
}
