/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN18CPlaylistEntryListC1Ei=0x08777400 _ZN18CPlaylistEntryListD1Ev=0x08776d68 _ZN16CFolderPathQueryD1Ev=0x087db4a8 _ZN19CFolderContentQueryD1Ev=0x087da9fc _ZN17CFolderTrackQueryD1Ev=0x087da168 _ZN17CFolderCountQueryD1Ev=0x087d8a24 _ZN17CFolderScopeQueryD1Ev=0x087d7478 _ZN18CFolderFilterQueryD1Ev=0x087d6acc _ZN16CFolderSyncStateD1Ev=0x087dbd7c _ZN16CFolderMediumKeyD1Ev=0x091825ec _ZN17CFolderQueryQueueD1Ev=0x087b7cb8 _ZN15CFolderModeCtrlD1Ev=0x087c0bc8 _ZN16CFolderSelectionD1Ev=0x087bcf44 _ZN17CFolderEntryCacheD1Ev=0x087b782c _ZN15CFolderRowCacheD1Ev=0x087b9b4c _ZN19CFolderPendingStateD1Ev=0x087b9b80 _ZN21CFolderPendingRequestD1Ev=0x087b7880 _ZN20CFolderTrackCountersD1Ev=0x087b9b24 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN21CPMMEPlayerFolderCtrlD1Ev=0x087c1028 _ZN14CFolderSubCtrlD2Ev=0x0878a408 _ZN17CMediaDMSListenerD2Ev=0x08f5b1f4 _ZN18CFolderMmeListenerD2Ev=0x08466704 _ZN24CFolderMediaSyncListenerD2Ev=0x0918de38 _ZTV21CPMMEPlayerFolderCtrl=0x0960e6a0 _ZdlPv=0x0807e414 _ZN17CPlaybackModeListC1Ev=0x08774138 _ZN17CPlaybackModeListD1Ev=0x08776de8 */
#include "CPMMEPlayerFolderCtrl.h"

extern const CHBTraceInfo traceSkipFolder __asm__("d_09cf9fac");
extern const char sSkipPrevious[] __asm__("s_09610d20");
extern const char sSkipNext[] __asm__("s_09610d4c");
extern const char sSkipTrack[] __asm__("s_09610d74");
extern const char sEmpty[] __asm__("s_0960fe54");
extern const char sqlSkipFolders[] __asm__("s_09610d98");
extern const char sqlSkipPlaylists[] __asm__("s_09610e0c");
extern const char sNoFacade[] __asm__("s_096104e4");

void CPMMEPlayerFolderCtrl::skipFolder(const CFolderPath &path, const unsigned long long &trackID, int previous)
{
    CHBTrace trace(&traceSkipFolder);
    m_skipPrevious = previous;
    if (previous) {
        trace.info(sSkipPrevious);
    } else {
        trace.info(sSkipNext);
    }
    trace.info(sSkipTrack, trackID);
    m_skipFolderID = lastEntry(path).id;
    CHBString sql(sEmpty);
    int type = entryFromEnd(path, 1).type;
    if (type != 6) {
        sql = sqlSkipFolders;
    } else {
        sql = sqlSkipPlaylists;
    }
    if (m_dmsFacade != 0) {
        CHBVariant64 key(trackID);
        m_skipQuery = m_dmsFacade->selectQuery(this, sql, 0, -1, 0, 0, 0, -1);
    } else {
        trace.error(sNoFacade);
    }
}
