/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN16CFolderMediumKeyC1Ev=0x091825b2 _ZN16CFolderMediumKeyD1Ev=0x091825ec _ZN9CHBStringaSERKS_=0x080641d0 */
#include "CHBTrace.h"
#include "CPMMEPlayerFolderCtrl.h"

extern const CHBTraceInfo traceSetSource __asm__("d_09cfa03c");
extern const char sPlaylistName[] __asm__("s_09610910");
extern const char sMediaID[] __asm__("s_09611ac0");

void CPMMEPlayerFolderCtrl::setSource(const CFolderSourceInfo &source, int cacheValid)
{
    CHBTrace trace(&traceSetSource);
    m_filterQuery.m_cacheValid = cacheValid;
    m_rowCache.m_source = source;
    CFolderMediumKey key;
    key.m_mediaID = source.mediaID;
    key.m_deviceID = source.deviceID;
    setSource(key);
    refreshPlaybackModes();
    if (m_filterQuery.m_timestampObserver != 0)
        m_filterQuery.m_timestampObserver->setSource(key);
    m_responses->updateSourceType(m_rowCache.m_source.type);
    m_responses->updateSourceFlags(source.flags);
    m_responses->updateSyncProgress(m_syncState.m_30);
    int index = 1;
    if (entryFromEnd(source.path, index).type != 6) {
        clearPlaylist();
    } else {
        setPlaylist(lastEntry(source.path));
        if (trace.isEnabled(64))
            trace.debug(sPlaylistName, playlistName());
    }
    trace.info(sMediaID, m_medium.m_mediaID);
    unsigned long long timestamp = lastSyncTimestamp();
    if (timestamp < m_syncState.m_globalTimestamp)
        timestamp = m_syncState.m_globalTimestamp;
    m_syncState.m_globalTimestamp = timestamp;
    addMode();
    select();
    if (source.path.size() > 0 && source.path.last().id != 0 && source.position != 0) {
        if (m_playlistMode == 0) {
            m_entryCache.m_state = 0;
            requestPosition(source.path.last().id, source.position);
        } else {
            m_entryCache.m_state = 5;
            m_mediaSync->setActiveMedia(m_medium.m_deviceID, 0, (unsigned)m_medium.m_mediaID, 0, m_tempTables);
            syncPlaylistFile(m_rowCache.m_source.file);
        }
    } else {
        int depth = 0;
        if (m_responses->contentFilter() != 0)
            depth = 2;
        if (source.path.size() >= depth && source.file.length() != 0) {
            if (m_playlistMode == 0) {
                m_entryCache.m_state = 3;
                syncFile(source.file);
            } else {
                m_entryCache.m_state = 5;
                m_mediaSync->setActiveMedia(m_medium.m_deviceID, 0, (unsigned)m_medium.m_mediaID, 0, m_tempTables);
                syncPlaylistFile(m_rowCache.m_source.file);
            }
        } else if (m_responses->contentFilter() != 0) {
            m_entryCache.m_state = 2;
            selectContent();
        } else {
            m_entryCache.m_state = 1;
            selectRoot((long long)(unsigned)m_medium.m_mediaID);
        }
    }
    if (m_responses->contentFilter() == 0) {
        if (source.path.size() == 0 || lastEntry(source.path).id == 0) {
            long long mediaID = (unsigned)m_medium.m_mediaID;
            selectRootFolder(mediaID);
        } else {
            setPath(source.path);
        }
    } else {
        setPath(source.path);
    }
}
