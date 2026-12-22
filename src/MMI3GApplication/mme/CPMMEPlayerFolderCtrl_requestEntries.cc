/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CPlaylistEntryD1Ev=0x087743ec */
#include "CPMMEPlayerFolderCtrl.h"

const char *entryTypeName(int type) __asm__("FUN_09077b74");

extern const CHBTraceInfo traceRequestEntries __asm__("d_09cf9ebc");
extern const char sRequestEntries[] __asm__("s_09611588");

void CPMMEPlayerFolderCtrl::requestEntries(const unsigned long long &entryID, const int &type, const int &index,
                                           const int &count)
{
    CHBTrace trace(&traceRequestEntries);
    m_counters.m_folderOffset = index;
    m_counters.m_folderCount = count;
    m_syncPending = 1;
    stopQuery(&m_folderPositionQuery);
    stopQuery(&m_trackPositionQuery);
    stopQuery(&m_foldersInFolderQuery);
    m_queue.reset();
    if (trace.isEnabled(64)) {
        trace.debug(sRequestEntries, entryID, index, count, entryTypeName(type));
    }
    CPlaylistEntry last = lastEntry(m_path);
    if (last.id != 0 || last.type != 4 || m_responses->contentFilter() == 0) {
        if (m_syncState.m_requestID != entryID || m_syncState.m_requestType != type ||
            m_syncState.m_requestIndex != index || m_syncState.m_requestCount != count) {
            m_syncState.m_requestID = entryID;
            m_syncState.m_requestType = type;
            m_syncState.m_requestIndex = index;
            m_syncState.m_requestCount = count;
            if (m_filterQuery.m_timestampObserver) {
                if (m_trackTempStamp < m_syncState.m_ownTimestamp || m_createTrackTemp == 0) {
                    updateMaxTimestamp(m_syncState.m_ownTimestamp);
                    m_createTrackTemp = m_filterQuery.m_timestampObserver->executeCreateTrackTemp();
                    m_trackTempStamp = m_syncState.m_maxTimestamp;
                } else {
                    selectEntries(entryID, type, index, count);
                }
            }
        } else {
            selectEntries(entryID, type, index, count);
        }
    } else {
        selectEntries(entryID, type, index, count);
    }
}
