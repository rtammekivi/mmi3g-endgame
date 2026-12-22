/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN14SAutoplayLevelC1Ev=0x0878c4c0 _ZN14SAutoplayLevelC1ERKS_=0x0878c4f8 _ZN9CPlaylistC1Ev=0x08774414 _ZN9CPlaylistC1ERKS_=0x08780498 _ZN9CPlaylistD1Ev=0x08776d68 _ZN9CLastModeD1Ev=0x0878c6d4 */
#include "CPIPodAutoplay.h"

extern const CHBTraceInfo traceCompleted __asm__("d_09cf8b5c");

void CPIPodAutoplayStrategy::completedAutoplay(const CHBString &title)
{
    CHBTrace trace(&traceCompleted);
    CPIPodAutoplayObserver *observer = m_observer;
    m_observer = 0;
    if (observer) {
        CPlaylistEntry entry;
        CPlaylist folders;
        CHBString path;
        entry.m_id = 0;
        if (m_levels.count() > 1) {
            int folder = 0;
            for (int i = 0; i < m_levels.count(); i++) {
                if (i == 0) {
                    m_levels[0].m_entry.m_id = m_data->m_mapper.rootID();
                    folders.append(m_levels[0].m_entry);
                    folder = m_data->m_mapper.sequenceNumber(m_data->m_mapper.rootID());
                } else {
                    CIPodAutoplayIDMapper::makeEntryID(m_levels[i].m_entry.id(), m_levels[i].index(), folder,
                                                       m_levels[i].m_entry.m_artist.c_str());
                    if (m_levels[i].m_entry.m_type == 4) {
                        folders.append(m_levels[i].m_entry);
                        folder = m_data->m_mapper.sequenceNumber(m_levels[i].m_entry.m_id);
                    } else {
                        entry = m_levels[i].m_entry;
                    }
                }
            }
            getPath(path);
            entry.m_artist = title;
            observer->onAutoplayCompleted(1, entry, path, folders, m_levels[m_levels.count() - 2].m_childCount);
        } else {
            observer->onAutoplayCompleted(2, entry, path, folders, 0);
        }
    }
}
