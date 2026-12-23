/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN14SAutoplayLevelC1Ev=0x0878c4c0 _ZN14SAutoplayLevelC1ERKS_=0x0878c4f8 _ZN9CPlaylistC1Ev=0x08774414 _ZN9CPlaylistC1ERKS_=0x08780498 _ZN9CPlaylistD1Ev=0x08776d68 _ZN9CLastModeD1Ev=0x0878c6d4 */
#include "CPIPodAutoplay.h"

extern const CHBTraceInfo traceFolderEntries __asm__("d_09cf8b44");
extern const CHBString emptyTitle __asm__("d_09a6b4c0");
extern const char msgUnknownFolder[] __asm__("s_095f51e4");
extern const char msgWrongSession[] __asm__("s_095f5e28");
extern const char msgFailed[] __asm__("s_095f5e90");
extern const char msgNoEntries[] __asm__("s_095f5ec0");
extern const char msgEntry[] __asm__("s_095f5f04");
extern const char msgFoundFile[] __asm__("s_095f5f10");
extern const char msgNoFiles[] __asm__("s_095f5f38");

static inline void setTitle(CPlaylistEntry &entry, const CHBString &title)
{
    entry.m_title = title;
}

void CPIPodAutoplayStrategy::onFolderEntriesReceived()
{
    CHBTrace trace(&traceFolderEntries);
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
    if (m_explorer->result()) {
        trace.error(msgFailed, m_explorer->result());
        abort();
        return;
    }
    const CExplorerEntryList &entries = m_explorer->entries();
    if (entries.count() <= 0) {
        trace.error(msgNoEntries);
        abort();
        return;
    }
    for (int i = 0; i < entries.count(); i++) {
        if (trace.isEnabled(64)) {
            const SExplorerEntry &entry = entries[i];
            trace.debug(msgEntry, entry.m_type, entries[i].m_name.c_str());
        }
        int type = entries[i].m_type;
        if (type == 1) {
            if (trace.isEnabled(64))
                trace.debug(msgFoundFile, entries[i].m_name.c_str());
            SAutoplayLevel level;
            level.m_offset = 0;
            level.m_nextChild = 0;
            level.m_childCount = 0;
            level.m_index = entries[i].m_index;
            level.m_entry.m_20 = level.m_entry.m_24 = 0;
            level.m_entry.m_type = type;
            setTitle(level.m_entry, readableName(entries[i].m_name));
            level.m_entry.m_artist = level.m_entry.m_title;
            level.m_entry.m_id = 0;
            m_levels.append(level);
            completedAutoplay(emptyTitle);
            return;
        }
    }
    if (trace.isEnabled(64))
        trace.debug(msgNoFiles, m_levels.last().m_entry.m_title.c_str());
    noFilesFoundInFolder();
}
