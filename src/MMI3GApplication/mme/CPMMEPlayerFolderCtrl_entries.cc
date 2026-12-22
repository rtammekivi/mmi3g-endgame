/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CPlaylistEntryC1ERKS_=0x0877facc _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN18CPlaylistEntryListC1Ev=0x08774414 _ZN18CPlaylistEntryListD1Ev=0x08776d68 */
#include "CPMMEPlayerFolderCtrl.h"

void stripExtension(CHBString &name) __asm__("FUN_0879cec8");

void CPMMEPlayerFolderCtrl::onEntries(CPlaylistEntryList &entries, const int &start, int valid)
{
    CPlaylistEntryList result;
    if (valid) {
        if (m_path.size() > 0 && m_responses->currentPath().size() > 0 && m_responses->currentFlags() != 0) {
            if (m_path.lastEntry().id == m_responses->currentPath().lastEntry().id &&
                (long long)m_path.lastEntry().id > 0) {
                m_pendingState.m_path = m_path;
                m_pendingState.m_entries = entries;
                m_pendingState.m_84 = start;
                m_pendingState.m_flags = m_responses->currentFlags();
            }
        }
        for (int i = 0; i < entries.count; i++) {
            CPlaylistEntry entry(entries[i]);
            if (!(entry.flags & 16) && entry.type != 4) {
                stripExtension(entry.name);
            }
            result.append(entry);
        }
        m_responses->updateEntries(result, start);
    } else {
        m_responses->requestMetadata(0x80000000);
    }
    m_syncPending = 0;
    if (m_lastSyncPending) {
        m_responses->requestMetadata(0xc0000005);
        setFolderTrackSize();
        m_lastSyncPending = 0;
    }
}
