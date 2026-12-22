/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN14SAutoplayLevelC1Ev=0x0878c4c0 _ZN14SAutoplayLevelC1ERKS_=0x0878c4f8 _ZN9CPlaylistC1Ev=0x08774414 _ZN9CPlaylistC1ERKS_=0x08780498 _ZN9CPlaylistD1Ev=0x08776d68 _ZN9CLastModeD1Ev=0x0878c6d4 */
#include "CPIPodAutoplay.h"

extern const CHBTraceInfo traceLastModeTitle __asm__("d_09cf8af0");
extern const CHBString emptyTitle __asm__("d_09a6b4c0");
extern const char msgUnknownFolder[] __asm__("s_095f51e4");
extern const char msgWrongType[] __asm__("s_095f5498");
extern const char msgGotTitle[] __asm__("s_095f5504");
extern const char msgNoInfo[] __asm__("s_095f553c");
extern const char msgFailed[] __asm__("s_095f5570");

void CPIPodAutoplayStrategy::onLastModeTitleInfo()
{
    CHBTrace trace(&traceLastModeTitle);
    if (isAborted())
        return;
    if (m_levels.count() <= 0) {
        trace.error(msgUnknownFolder);
        abort();
        return;
    }
    if (!m_explorer->result()) {
        const CExplorerEntryList &entries = m_explorer->entries();
        if (entries.count() > 0) {
            if (entries[0].m_type != 1) {
                trace.warning(msgWrongType);
                enterFirstFolder();
            } else {
                CHBString title(emptyTitle);
                if (entries[0].m_values.size() > 0)
                    title = entries[0].m_values.first().text;
                if (trace.isEnabled(64))
                    trace.debug(msgGotTitle, entries[0].m_name.c_str(), title.c_str());
                m_levels[m_levels.count() - 1].m_entry.m_title = readableName(entries[0].m_name);
                m_levels[m_levels.count() - 1].m_entry.m_artist = m_levels[m_levels.count() - 1].m_entry.m_title;
                completedAutoplay(title);
            }
        } else {
            trace.error(msgNoInfo);
            abort();
        }
    } else {
        trace.error(msgFailed);
        abort();
    }
}
