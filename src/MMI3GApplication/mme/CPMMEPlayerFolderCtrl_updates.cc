/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN18CPlaylistEntryListC1Ei=0x08777400 _ZN18CPlaylistEntryListD1Ev=0x08776d68 _ZN16CFolderPathQueryD1Ev=0x087db4a8 _ZN19CFolderContentQueryD1Ev=0x087da9fc _ZN17CFolderTrackQueryD1Ev=0x087da168 _ZN17CFolderCountQueryD1Ev=0x087d8a24 _ZN17CFolderScopeQueryD1Ev=0x087d7478 _ZN18CFolderFilterQueryD1Ev=0x087d6acc _ZN16CFolderSyncStateD1Ev=0x087dbd7c _ZN16CFolderMediumKeyD1Ev=0x091825ec _ZN17CFolderQueryQueueD1Ev=0x087b7cb8 _ZN15CFolderModeCtrlD1Ev=0x087c0bc8 _ZN16CFolderSelectionD1Ev=0x087bcf44 _ZN17CFolderEntryCacheD1Ev=0x087b782c _ZN15CFolderRowCacheD1Ev=0x087b9b4c _ZN19CFolderPendingStateD1Ev=0x087b9b80 _ZN17CFolderDetailInfoD1Ev=0x087b7880 _ZN20CFolderTrackCountersD1Ev=0x087b9b24 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN21CPMMEPlayerFolderCtrlD1Ev=0x087c1028 _ZN21CPMMEPlayerFolderCtrlD0Ev=0x087c0c28 _ZN21CPMMEPlayerFolderCtrlD2Ev=0x087c0e40 _ZN14CFolderSubCtrlD2Ev=0x0878a408 _ZN17CMediaDMSListenerD2Ev=0x08f5b1f4 _ZN18CFolderMmeListenerD2Ev=0x08466704 _ZN24CFolderMediaSyncListenerD2Ev=0x0918de38 _ZTV21CPMMEPlayerFolderCtrl=0x0960e6a0 _ZdlPv=0x0807e414 _ZN17CPlaybackModeListC1Ev=0x08774138 _ZN17CPlaybackModeListD1Ev=0x08776de8 */
#include "CPMMEPlayerFolderCtrl.h"

void *clearMemory(void *p, int c, unsigned n) __asm__("FUN_0804b7cc");
const char *getScopeName(int scope) __asm__("FUN_09077c44");
const char *getModeName(int mode) __asm__("FUN_09077c18");

extern const CHBTraceInfo tracePlaybackModes __asm__("d_09cf9e44");
extern const CHBTraceInfo traceFolderTrackSize __asm__("d_09cfa048");
extern const CHBTraceInfo traceFolderForTrack __asm__("d_09cf9ff4");
extern const CHBTraceInfo traceNextFolderForTrack __asm__("d_09cfa000");
extern const CHBTraceInfo traceSetRating __asm__("d_09cf9fb8");
extern const char sScopeMode[] __asm__("s_09611444");
extern const char sFolderTrackSize[] __asm__("s_09610a60");
extern const char sSyncedComplete[] __asm__("s_09610a84");
extern const char sNoFacade[] __asm__("s_096104e4");
extern const char sqlFolderForTrack[] __asm__("s_096108f8");
extern const char sFolderName[] __asm__("s_09610910");
extern const char sPlaylistModeOff[] __asm__("s_09610e20");
extern const char sSettingRating[] __asm__("s_096114fc");
extern const char sqlUpdateRating[] __asm__("s_0961152c");

void CPMMEPlayerFolderCtrl::updatePlaybackModes()
{
    CHBTrace trace(&tracePlaybackModes);
    CPlaybackModeList modes;
    SPlaybackModeState fill;
    clearMemory(&fill, 0, sizeof(fill));
    modes.resize(0, fill);
    for (int i = 0; i < m_rowCache.m_tracksessions.count; i++) {
        if (trace.isEnabled(64))
            trace.debug(sScopeMode, getScopeName(m_rowCache.m_tracksessions.data[i].scope),
                        getModeName(m_rowCache.m_tracksessions.data[i].mode));
        modes.append(m_rowCache.m_tracksessions.data[i]);
    }
    m_responses->updatePlaybackModes(modes);
}

void CPMMEPlayerFolderCtrl::setFolderTrackSize()
{
    CHBTrace trace(&traceFolderTrackSize);
    unsigned size = (m_counters.m_unknownCount + m_counters.m_trackCount + (unsigned)m_filterQuery.m_playlistCount +
                     (unsigned)m_filterQuery.m_folderCount) | m_syncState.m_sizeFlags;
    trace.info(sFolderTrackSize, size);
    m_responses->updateFolderPath(m_path);
    for (int i = 0; i < m_path.size(); i++)
        traceEntry(m_path[i]);
    if (m_mediumID == 0 || (m_syncState.m_sizeFlags >> 30) & 1)
        m_responses->requestMetadata(0xc0000005);
    else
        trace.info(sSyncedComplete);
    m_responses->updateListSize(size);
    m_lastSyncPending = m_syncPending;
    if (!m_syncPending)
        m_syncState.m_sizeFlags = 0;
}

void CPMMEPlayerFolderCtrl::requestFolderForTrack(const long long &trackID)
{
    CHBTrace trace(&traceFolderForTrack);
    if (!m_folderQuery) {
        if (!m_playlistMode) {
            if (m_dmsFacade) {
                CHBVariant64 arguments(trackID);
                CHBString sql(sqlFolderForTrack);
                m_folderQuery = m_dmsFacade->selectQuery(this, sql, 0, -1, 0, 0, &arguments, -1);
            } else {
                trace.error(sNoFacade);
            }
        } else {
            if (trace.isEnabled(64))
                trace.debug(sFolderName, playlistName());
            m_responses->updateFolder(trackID, m_playlistID, m_playlistName, CFolderPath(0), 0);
        }
    }
}

void CPMMEPlayerFolderCtrl::requestNextFolderForTrack(const long long &trackID)
{
    CHBTrace trace(&traceNextFolderForTrack);
    if (!m_nextFolderQuery) {
        if (entryFromEnd(m_path, 1).type != 6) {
            clearPlaylist();
            trace.info(sPlaylistModeOff);
            if (m_dmsFacade) {
                CHBVariant64 arguments(trackID);
                CHBString sql(sqlFolderForTrack);
                m_nextFolderQuery = m_dmsFacade->selectQuery(this, sql, 0, -1, 0, 0, &arguments, -1);
            } else {
                trace.error(sNoFacade);
            }
        } else {
            setPlaylist(lastEntry(m_path));
            if (trace.isEnabled(64))
                trace.debug(sFolderName, playlistName());
            m_responses->updateNextFolder(trackID, m_playlistID, m_playlistName, CFolderPath(0), 0);
        }
    }
}

void CPMMEPlayerFolderCtrl::setRating(const unsigned long long &entryID, const int &rating)
{
    CHBTrace trace(&traceSetRating);
    trace.info(sSettingRating, rating, entryID);
    if (m_dmsFacade) {
        CHBVariantListBuilder builder(2, 1);
        builder.append(CHBVariant64(rating));
        builder.append(CHBVariant64(entryID));
        CHBVariant64 arguments(builder.list());
        m_dmsFacade->execute(this, CHBString(sqlUpdateRating), 0, &arguments, 1);
    } else {
        trace.error(sNoFacade);
    }
    m_responses->updateRating(entryID, rating);
}

CPMMEPlayerFolderCtrl::~CPMMEPlayerFolderCtrl()
{
    m_mediaSync->removeListener(this);
    setActive(0);
}
