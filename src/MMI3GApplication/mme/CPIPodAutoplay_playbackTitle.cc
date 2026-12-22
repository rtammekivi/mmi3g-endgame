/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN14SAutoplayLevelC1Ev=0x0878c4c0 _ZN14SAutoplayLevelC1ERKS_=0x0878c4f8 _ZN9CPlaylistC1Ev=0x08774414 _ZN9CPlaylistC1ERKS_=0x08780498 _ZN9CPlaylistD1Ev=0x08776d68 _ZN9CLastModeD1Ev=0x0878c6d4 */
#include "CPIPodAutoplay.h"

extern const CHBTraceInfo tracePlaybackTitle __asm__("d_09cf8ae4");
extern const char msgEngineEmpty[] __asm__("s_095f6324");
extern const char msgNoMetadata[] __asm__("s_095f6370");
extern const char msgNotEqual[] __asm__("s_095f63bc");
extern const char msgGotInfo[] __asm__("s_095f6438");
extern const char noName[] __asm__("s_095f6480");
extern const char msgEnterFolder[] __asm__("s_095f6484");
extern const char msgFailed[] __asm__("s_095f64b4");

void CPIPodAutoplayStrategy::onGetPlaybackEntryTitleInfo()
{
    CHBTrace trace(&tracePlaybackTitle);
    if (isAborted())
        return;
    if (!m_explorer->result()) {
        const CExplorerEntryList &entries = m_explorer->entries();
        if (entries.count() <= 0) {
            trace.error(msgEngineEmpty);
            enterFirstFolder();
            return;
        }
        if (entries[0].m_values.size() <= 0) {
            trace.error(msgNoMetadata);
            enterFirstFolder();
            return;
        }
        CHBString title(entries[0].m_values.first().text);
        if (title != m_data->m_lastMode.m_56) {
            trace.warning(msgNotEqual, title.c_str(), m_data->m_lastMode.m_56.c_str());
            enterFirstFolder();
            return;
        }
        if (trace.isEnabled(64))
            trace.debug(msgGotInfo, title.c_str());
        const CLastMode &lastMode = m_data->m_lastMode;
        m_levels.clear();
        for (int i = 0; i < lastMode.m_playlist.count(); i++) {
            SAutoplayLevel level;
            level.m_offset = 0;
            level.m_nextChild = 0;
            level.m_index = lastMode.m_playlist[i].m_id & 0xffffff;
            level.m_childCount = 0;
            level.m_entry = lastMode.m_playlist[i];
            level.m_entry.m_id = 0;
            m_levels.append(level);
        }
        SAutoplayLevel level;
        level.m_offset = 0;
        level.m_nextChild = 0;
        level.m_index = lastMode.m_24 & 0xffffff;
        level.m_childCount = 0;
        level.m_entry.m_type = 1;
        level.m_entry.m_title = noName;
        level.m_entry.m_artist = noName;
        level.m_entry.m_id = 0;
        level.m_entry.m_20 = level.m_entry.m_24 = 0;
        m_levels.append(level);
        CHBString path;
        getFolderPathName(lastMode.m_playlist, path);
        if (trace.isEnabled(64))
            trace.debug(msgEnterFolder, path.c_str());
        int session = m_data->m_session;
        m_explorer->enterFolder(&m_lastModeFolderListener, session, CHBString(path.c_str()), 0);
    } else {
        trace.error(msgFailed);
        startFirstTrack();
    }
}
