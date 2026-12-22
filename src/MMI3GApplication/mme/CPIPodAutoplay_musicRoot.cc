/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN14SAutoplayLevelC1Ev=0x0878c4c0 _ZN14SAutoplayLevelC1ERKS_=0x0878c4f8 _ZN9CPlaylistC1Ev=0x08774414 _ZN9CPlaylistC1ERKS_=0x08780498 _ZN9CPlaylistD1Ev=0x08776d68 _ZN9CLastModeD1Ev=0x0878c6d4 */
#include "CPIPodAutoplay.h"

extern const CHBTraceInfo traceMusicRoot __asm__("d_09cf8afc");
extern const CHBString emptyTitle __asm__("d_09a6b4c0");
extern const char msgWrongSession[] __asm__("s_095f6178");
extern const char msgEnterFailed[] __asm__("s_095f61e8");
extern const char nameMusic[] __asm__("s_095f6220");
extern const char msgEmpty[] __asm__("s_095f6228");
extern const char msgStarted[] __asm__("s_095f6270");

void CPIPodAutoplayStrategy::onMusicRootEntered()
{
    CHBTrace trace(&traceMusicRoot);
    if (isAborted())
        return;
    if (m_session != m_explorer->session()) {
        trace.warning(msgWrongSession, m_explorer->session(), m_session);
        return;
    }
    if (m_explorer->result()) {
        trace.error(msgEnterFailed, m_explorer->result());
        abort();
        return;
    }
    SAutoplayLevel level;
    level.m_offset = 0;
    level.m_nextChild = 0;
    level.m_index = 1;
    level.m_childCount = m_explorer->entryCount();
    level.m_entry.m_20 = level.m_entry.m_24 = 0;
    level.m_entry.m_type = 4;
    level.m_entry.m_title = nameMusic;
    level.m_entry.m_artist = nameMusic;
    level.m_entry.m_id = 0;
    if (m_explorer->entryCount() == 0) {
        const long long &mediumID = m_data->m_lastMode.m_8;
        trace.warning(msgEmpty, mediumID, m_explorer->entryCount());
        completedAutoplay(emptyTitle);
    } else {
        trace.info(msgStarted);
        m_levels.append(level);
        noFilesFoundInFolder();
    }
}
