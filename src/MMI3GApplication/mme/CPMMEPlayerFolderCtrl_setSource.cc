/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN18CPlaylistEntryListC1Ev=0x08774414 _ZN18CPlaylistEntryListD1Ev=0x08776d68 */
#include "CPMMEPlayerFolderCtrl.h"

void CPMMEPlayerFolderCtrl::setSource(const CFolderMediumKey &key)
{
    m_medium = key;
    dropTemp();
    stopQueries();
    m_path.clear();
    if (m_syncPending) {
        CPlaylistEntryList entries;
        entries.append(CPlaylistEntry());
        m_responses->updateEntries(entries, 0);
        m_syncPending = 0;
        m_lastSyncPending = 0;
    }
    m_syncOptions = 0;
    m_selection.reset();
    m_mediumID = 0;
    m_syncState.m_ownTimestamp = 0;
    m_syncState.m_30 = 0;
}
