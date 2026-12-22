/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN14SAutoplayLevelC1Ev=0x0878c4c0 _ZN14SAutoplayLevelC1ERKS_=0x0878c4f8 _ZN9CPlaylistC1Ev=0x08774414 _ZN9CPlaylistC1ERKS_=0x08780498 _ZN9CPlaylistD1Ev=0x08776d68 _ZN9CLastModeD1Ev=0x0878c6d4 */
#include "CPIPodAutoplay.h"

extern const CHBTraceInfo traceFolderInfo __asm__("d_09cf8b38");
extern const char msgFailed[] __asm__("s_095f5c14");
extern const char textWithName[] __asm__("s_095f5c58");
extern const char textNameRemains[] __asm__("s_095f5c6c");
extern const char msgGotFolder[] __asm__("s_095f5c8c");

void CPIPodAutoplayStrategy::onFolderInfo()
{
    CHBTrace trace(&traceFolderInfo);
    if (isAborted())
        return;
    const CExplorerEntryList &entries = m_explorer->entries();
    if (entries.count() <= 0 || m_explorer->result()) {
        trace.error(msgFailed, m_explorer->result(), entries.count());
        abort();
        return;
    }
    SAutoplayLevel level;
    level.m_childCount = -1;
    level.m_offset = 0;
    level.m_nextChild = 0;
    level.m_entry.m_type = 4;
    level.m_index = entries[0].m_index;
    level.m_entry.m_20 = level.m_entry.m_24 = 0;
    level.m_entry.m_artist = readableName(entries[0].m_name);
    level.m_entry.m_title = level.m_entry.m_artist;
    level.m_entry.m_id = 0;
    int named = 0;
    for (int i = 0; i < entries[0].m_values.size(); i++) {
        if (entries[0].m_values[i].type == 1) {
            named = 1;
            level.m_entry.m_title = entries[0].m_values[i].text;
            break;
        }
    }
    m_levels.append(level);
    CHBString path;
    getPath(path);
    if (trace.isEnabled(64))
        trace.debug(msgGotFolder, entries[0].m_name.c_str(), m_levels.count(), named ? textWithName : textNameRemains,
                    level.m_entry.m_title.c_str());
    m_explorer->enterFolder(&m_childListener, m_session, path, 1);
}
