/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPMMEPlayerFolderCtrl.h"

extern const CHBTraceInfo traceValuesChanged __asm__("d_09cfa180");
extern const char sQueryFailed[] __asm__("s_096116a0");
extern const char sNotConsumed[] __asm__("s_096116d4");

void CPMMEPlayerFolderCtrl::valuesChanged(const int &error, CMediaResultSet *result)
{
    bool consumed = false;
    CHBTrace trace(&traceValuesChanged);
    if (result != 0) {
        bool failed = error != 0;
        if (failed && trace.isEnabled(2)) {
            trace.critical(sQueryFailed, error);
        }
        if (m_detailInfoQuery == result) {
            vcDetailInfo(result);
            consumed = true;
        }
        if (m_countTracksQuery == result) {
            vcCountTracks(result);
            consumed = true;
        }
        if (m_countFoldersQuery == result) {
            vcCountFolders(result);
            consumed = true;
        }
        if (m_rootFolderQuery == result) {
            vcRootFolder(result);
            consumed = true;
        }
        if (m_foldersInFolderQuery == result) {
            vcFoldersInFolder(result);
            consumed = true;
        }
        if (m_trackPositionQuery == result) {
            vcGetPosFromTrackTemp(result);
            consumed = true;
        }
        if (m_folderPositionQuery == result) {
            vcFoldersFromFolderTemp(result);
            consumed = true;
        }
        if (m_firstQuery == result) {
            vcGetFolderFromTrack(result);
            consumed = true;
        }
        if (m_secondQuery == result) {
            vcGetInfoFromFolder(result);
            consumed = true;
        }
        if (result == m_folderQuery) {
            vcFolderForRepeat(result);
            consumed = true;
        }
        if (result == m_nextFolderQuery) {
            vcFolderForSetTrack(result);
            consumed = true;
        }
        if (result == m_fullPathLibQuery) {
            vcFullPathLib(result);
            consumed = true;
        }
        if (result == m_firstTrackInFolderQuery) {
            vcGetFirstTrackInFolder(result);
            consumed = true;
        }
        if (result == m_skipQuery) {
            vcFolderList(result);
            consumed = true;
        }
        if (result == m_fidQuery) {
            vcGetFid(result);
            consumed = true;
        }
        if (result == m_syncFlagForMsidQuery) {
            vcGetSyncFlagForMsid(result);
            consumed = true;
        }
        if (result == m_syncFlagForFolderQuery) {
            vcGetSyncFlagForFolder(result);
            consumed = true;
        }
    }
    if (!consumed) {
        trace.warning(sNotConsumed);
    }
}
