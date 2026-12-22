/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN18CPlaylistEntryListC1Ev=0x08774414 _ZN18CPlaylistEntryListC1Ei=0x08777400 _ZN18CPlaylistEntryListD1Ev=0x08776d68 */
#include "CPMMEPlayerFolderCtrl.h"

long long positionToTime(int position) __asm__("FUN_0879cde4");

extern const CHBTraceInfo traceFolderExecuted __asm__("d_09cfa00c");
extern const char sCreateTrackTempError[] __asm__("s_096110cc");
extern const char sUpdateTimeStampError[] __asm__("s_09611100");
extern const char sExecuteFailed[] __asm__("s_09611134");

void CPMMEPlayerFolderCtrl::onExecuted(int id, const int &error)
{
    CHBTrace trace(&traceFolderExecuted);
    if (id == m_createTrackTemp) {
        if (error == 0) {
            selectEntries(m_syncState.m_requestID, m_syncState.m_requestType, m_syncState.m_requestIndex,
                          m_syncState.m_requestCount);
        } else {
            trace.warning(sCreateTrackTempError);
            CPlaylistEntryList entries;
            entries.append(CPlaylistEntry());
            m_responses->updateEntries(entries, 0);
            m_createTrackTemp = 0;
            m_syncPending = 0;
            m_trackTempStamp = 0;
        }
    } else if (id == m_timestampUpdate) {
        if (error == 0) {
            m_responses->timestampUpdated();
            if (m_entryCache.m_state == 4) {
                m_responses->updateSelection((long long)m_entryCache.m_entry.id, m_entryCache.m_range, m_entryCache.m_names,
                                             CPlaylistEntryList(0), positionToTime(m_entryCache.m_entry.type));
                m_entryCache.m_state = -1;
            }
        } else {
            trace.warning(sUpdateTimeStampError);
        }
    }
    if (error != 0) {
        trace.error(sExecuteFailed);
    }
}
