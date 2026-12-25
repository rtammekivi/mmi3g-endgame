/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN14CPlaylistEntryD1Ev=0x087743ec */
#include "CPMMEPlayerFolderCtrl.h"

extern const CHBTraceInfo traceSetPath __asm__("d_09cfa030");
extern const char sEmpty[] __asm__("s_0960fe54");
extern const char sTracePath[] __asm__("s_09610e68");

void CPMMEPlayerFolderCtrl::setPath(const CFolderPath &path)
{
    CHBTrace trace(&traceSetPath);
    m_path = path;
    CHBString name(sEmpty);
    for (int i = 0; i < path.size(); i++) {
        long long id = path[i].id;
        name = path[i].name;
        if (trace.isEnabled(64)) {
            const char *file = name.c_str();
            const char *title = path[i].displayName.c_str();
            const CPlaylistEntry &e1 = path[i];
            const CPlaylistEntry &e2 = path[i];
            const CPlaylistEntry &e3 = path[i];
            trace.debug(sTracePath, id, file, title, e1.type, e2.m_20, e3.flags);
        }
    }

    stopQuery(&m_countTracksQuery);
    stopQuery(&m_countFoldersQuery);
    stopQuery(&m_syncFlagForFolderQuery);

    m_syncState.m_requestType = 0;
    long long noID = 0;
    m_syncState.m_requestID = noID;
    m_createTrackTemp = 0;
    m_trackTempStamp = noID;
    m_syncState.m_requestType = 0;
    m_syncState.m_requestIndex = 0;
    m_syncState.m_requestCount = 0;

    if (m_syncPending != 0) {
        m_responses->requestMetadata(0x80000000);
        m_syncPending = 0;
        m_lastSyncPending = 0;
    }
    m_responses->requestMetadata(0xc0000005);

    unsigned long long folderID = m_path.lastEntry().id;
    m_filterQuery.m_timestampObserver->setMedia(0);
    m_countQuery.setMedia(0);

    m_filterQuery.m_folderCount = noID;
    m_counters.m_trackCount = 0;
    m_counters.m_unknownCount = 0;
    m_filterQuery.m_playlistCount = noID;
    m_mediumID = noID;
    m_syncState.m_sizeFlags = 0;

    selectSyncFlagForFolder();

    if (folderID == 0 && m_path.size() <= 1 && m_responses->contentFilter() != 0) {
        m_filterQuery.m_timestampObserver = &m_trackQuery;
    } else if (lastEntry(m_path).type == 6) {
        m_filterQuery.m_timestampObserver = &m_scopeQuery;
    } else if (lastEntry(m_path).type == 5) {
        m_filterQuery.m_timestampObserver = &m_filterQuery;
    } else if (m_responses->contentFilter() != 0) {
        m_filterQuery.m_timestampObserver = &m_contentQuery;
    } else {
        m_filterQuery.m_timestampObserver = m_filterQuery.m_defaultObserver;
    }

    m_filterQuery.m_timestampObserver->setMedia(1);
    m_filterQuery.m_timestampObserver->setSource(m_medium);
    m_filterQuery.m_timestampObserver->setTypeFlags(parentTypeFlags());
    m_filterQuery.m_timestampObserver->updateMaxTimestamp(m_syncState.m_maxTimestamp);

    if (m_path.size() <= 1 && m_filterQuery.m_cacheValid != 0) {
        m_countQuery.setMedia(1);
        m_countQuery.setSource(m_medium);
        m_countQuery.setTypeFlags(parentTypeFlags());
        m_countQuery.setFolderPath(path);
        m_countQuery.setMediaId(2);
    }

    if (m_filterQuery.m_timestampObserver != 0) {
        if (m_filterQuery.m_timestampObserver->setFolderPath(path) != 0) {
            m_filterQuery.m_timestampObserver->setMediaId(1);
        } else {
            m_mediaStore->syncFolder(folderID);
            m_countFoldersQuery = m_filterQuery.m_timestampObserver->selectCountFolders();
        }
    }
}
