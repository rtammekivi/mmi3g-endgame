/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN18CPlaylistEntryListC1Ev=0x08774414 _ZN18CPlaylistEntryListD1Ev=0x08776d68 */
#include "CPMMEPlayerFolderCtrl.h"

const char *entryTypeName(int type) __asm__("FUN_09077b74");

extern const CHBTraceInfo traceSelectEntries __asm__("d_09cf9ebc");
extern const char sSelectEntriesContinued[] __asm__("s_09611818");
extern const char sSelectEntriesEmpty[] __asm__("s_09611860");

void CPMMEPlayerFolderCtrl::selectEntriesNow(const unsigned long long &entryID, const int &type, const int &index,
                                             const int &count)
{
    CHBTrace trace(&traceSelectEntries);
    m_counters.m_folderOffset = index;
    m_counters.m_folderCount = count;
    m_syncPending = 1;
    if (trace.isEnabled(64)) {
        trace.debug(sSelectEntriesContinued, entryID, index, count, entryTypeName(type));
    }
    if (count != 0) {
        CPlaylistEntry last = lastEntry(m_path);
        if (last.id != 0 || last.type != 4 || m_responses->contentFilter() == 0) {
            if (type == 4 || type == 5) {
                requestFolderPosition(entryID);
            } else {
                requestTrackPosition(entryID);
            }
        } else {
            CPlaylistEntryList entries;
            CPlaylistEntryList *folders = m_filterQuery.m_timestampObserver->cachedEntries(1, index, count);
            CPlaylistEntryList *tracks = m_countQuery.cachedEntries(2, index, count);
            if (tracks) {
                for (int i = 0; i < tracks->count; i++) {
                    entries.append((*tracks)[i]);
                }
            }
            if (folders) {
                for (int i = 0; i < folders->count; i++) {
                    entries.append((*folders)[i]);
                }
            }
            onEntries(entries, 0, 1);
        }
    } else {
        trace.info(sSelectEntriesEmpty);
        CPlaylistEntryList entries;
        onEntries(entries, 0, 0);
    }
}
