/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"


struct CHBStringSlot {
    char *m_text;
};

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructString(CHBStringSlot *string, const char *text) __asm__("FUN_08078040");
void destroyString(CHBStringSlot *string) __asm__("FUN_08077774");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceTMMEQueryExecutorSelect __asm__("d_09cfa1e0");
extern const char textTMMEQueryExecutorSelect[] __asm__("s_09611b3c");
extern const CHBTraceInfo traceTMMEQueryExecutorValuesChanged __asm__("d_09cfa1d4");
extern const char textTMMEQueryExecutorValuesChanged[] __asm__("s_09611b74");
extern const CHBTraceInfo traceTMMEQueryExecutorRelease __asm__("d_09cfa1c8");
extern const char textTMMEQueryExecutorRelease[] __asm__("s_09611bb4");
extern const CHBTraceInfo traceTMMEQueryExecutorReleaseAll __asm__("d_09cfa1bc");
extern const char textTMMEQueryExecutorReleaseAll[] __asm__("s_09611bec");
extern const CHBTraceInfo traceTPMMEDMSListenerStateChanged __asm__("d_09cfa1b0");
extern const char textTPMMEDMSListenerStateChanged[] __asm__("s_09611c28");
extern const CHBTraceInfo traceTPMMEDMSListenerSelect __asm__("d_09cfa1a4");
extern const char textTPMMEDMSListenerSelect[] __asm__("s_09611c74");
extern const CHBTraceInfo traceTPMMEDMSListenerValuesChanged __asm__("d_09cfa198");
extern const char textTPMMEDMSListenerValuesChanged[] __asm__("s_09611cb8");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSetEnable __asm__("d_09cfa18c");
extern const char textCPMMEPlayerFolderCtrlSetEnable[] __asm__("s_09611d04");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlValuesChanged __asm__("d_09cfa180");
extern const char textCPMMEPlayerFolderCtrlValuesChanged[] __asm__("s_09611d50");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcCountTracks __asm__("d_09cfa174");
extern const char textCPMMEPlayerFolderCtrlVcCountTracks[] __asm__("s_09611da0");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcCountFolders __asm__("d_09cfa168");
extern const char textCPMMEPlayerFolderCtrlVcCountFolders[] __asm__("s_09611df0");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcRootFolder __asm__("d_09cfa15c");
extern const char textCPMMEPlayerFolderCtrlVcRootFolder[] __asm__("s_09611e40");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcTracksInFolder __asm__("d_09cfa150");
extern const char textCPMMEPlayerFolderCtrlVcTracksInFolder[] __asm__("s_09611e90");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcFoldersInFolder __asm__("d_09cfa144");
extern const char textCPMMEPlayerFolderCtrlVcFoldersInFolder[] __asm__("s_09611ee4");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlGetSQLTrackSession __asm__("d_09cfa138");
extern const char textCPMMEPlayerFolderCtrlGetSQLTrackSession[] __asm__("s_09611f38");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcDetailInfo __asm__("d_09cfa12c");
extern const char textCPMMEPlayerFolderCtrlVcDetailInfo[] __asm__("s_09611f8c");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlMakeTrackList __asm__("d_09cfa120");
extern const char textCPMMEPlayerFolderCtrlMakeTrackList[] __asm__("s_09611fdc");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcGetPosFromTrackTemp __asm__("d_09cfa114");
extern const char textCPMMEPlayerFolderCtrlVcGetPosFromTrackTemp[] __asm__("s_0961202c");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcGetPosFromFolderTemp __asm__("d_09cfa108");
extern const char textCPMMEPlayerFolderCtrlVcGetPosFromFolderTemp[] __asm__("s_09612084");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcGetInfoFromFolder __asm__("d_09cfa0fc");
extern const char textCPMMEPlayerFolderCtrlVcGetInfoFromFolder[] __asm__("s_096120dc");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcGetFolderFromTrack __asm__("d_09cfa0f0");
extern const char textCPMMEPlayerFolderCtrlVcGetFolderFromTrack[] __asm__("s_09612134");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectCountTracks __asm__("d_09cfa0e4");
extern const char textCPMMEPlayerFolderCtrlSelectCountTracks[] __asm__("s_0961218c");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectCountFolders __asm__("d_09cfa0d8");
extern const char textCPMMEPlayerFolderCtrlSelectCountFolders[] __asm__("s_096121e0");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectRootFolder __asm__("d_09cfa0cc");
extern const char textCPMMEPlayerFolderCtrlSelectRootFolder[] __asm__("s_09612234");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectFoldersInFolder __asm__("d_09cfa0c0");
extern const char textCPMMEPlayerFolderCtrlSelectFoldersInFolder[] __asm__("s_09612288");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectDetailInfo __asm__("d_09cfa0b4");
extern const char textCPMMEPlayerFolderCtrlSelectDetailInfo[] __asm__("s_096122e0");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectGetPosFromFolderTemp __asm__("d_09cfa0a8");
extern const char textCPMMEPlayerFolderCtrlSelectGetPosFromFolderTemp[] __asm__("s_09612334");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectGetPosFromTrackTemp __asm__("d_09cfa09c");
extern const char textCPMMEPlayerFolderCtrlSelectGetPosFromTrackTemp[] __asm__("s_09612390");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectGetInfoFromFolder __asm__("d_09cfa090");
extern const char textCPMMEPlayerFolderCtrlSelectGetInfoFromFolder[] __asm__("s_096123ec");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlExecuteCreateTrackTemp __asm__("d_09cfa084");
extern const char textCPMMEPlayerFolderCtrlExecuteCreateTrackTemp[] __asm__("s_09612448");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectTracksInFolder __asm__("d_09cfa078");
extern const char textCPMMEPlayerFolderCtrlSelectTracksInFolder[] __asm__("s_096124a0");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectGetFolderFromTrack __asm__("d_09cfa06c");
extern const char textCPMMEPlayerFolderCtrlSelectGetFolderFromTrack[] __asm__("s_096124f8");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcRootFolderForFake __asm__("d_09cfa060");
extern const char textCPMMEPlayerFolderCtrlVcRootFolderForFake[] __asm__("s_09612554");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectRootFolderForFake __asm__("d_09cfa054");
extern const char textCPMMEPlayerFolderCtrlSelectRootFolderForFake[] __asm__("s_096125ac");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSetFolderTrackSize __asm__("d_09cfa048");
extern const char textCPMMEPlayerFolderCtrlSetFolderTrackSize[] __asm__("s_09612608");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlRequestSetActiveMedia __asm__("d_09cfa03c");
extern const char textCPMMEPlayerFolderCtrlRequestSetActiveMedia[] __asm__("s_0961265c");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlRequestChangeFolder __asm__("d_09cfa030");
extern const char textCPMMEPlayerFolderCtrlRequestChangeFolder[] __asm__("s_096126b4");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlExecuteDropTrackFolderTemp __asm__("d_09cfa024");
extern const char textCPMMEPlayerFolderCtrlExecuteDropTrackFolderTemp[] __asm__("s_0961270c");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectResult __asm__("d_09cfa018");
extern const char textCPMMEPlayerFolderCtrlSelectResult[] __asm__("s_09612768");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlExecuteResult __asm__("d_09cfa00c");
extern const char textCPMMEPlayerFolderCtrlExecuteResult[] __asm__("s_096127b8");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectFolderForSetTrack __asm__("d_09cfa000");
extern const char textCPMMEPlayerFolderCtrlSelectFolderForSetTrack[] __asm__("s_09612808");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectFolderForRepeat __asm__("d_09cf9ff4");
extern const char textCPMMEPlayerFolderCtrlSelectFolderForRepeat[] __asm__("s_09612864");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcFolderForRepeat __asm__("d_09cf9fe8");
extern const char textCPMMEPlayerFolderCtrlVcFolderForRepeat[] __asm__("s_096128bc");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcFolderForSetTrack __asm__("d_09cf9fdc");
extern const char textCPMMEPlayerFolderCtrlVcFolderForSetTrack[] __asm__("s_09612910");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectFullPathLib __asm__("d_09cf9fd0");
extern const char textCPMMEPlayerFolderCtrlSelectFullPathLib[] __asm__("s_09612968");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcFullPathLib __asm__("d_09cf9fc4");
extern const char textCPMMEPlayerFolderCtrlVcFullPathLib[] __asm__("s_096129bc");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlRequestSetRating __asm__("d_09cf9fb8");
extern const char textCPMMEPlayerFolderCtrlRequestSetRating[] __asm__("s_09612a0c");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSkipFolder __asm__("d_09cf9fac");
extern const char textCPMMEPlayerFolderCtrlSkipFolder[] __asm__("s_09612a60");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcGetFirstTrack __asm__("d_09cf9fa0");
extern const char textCPMMEPlayerFolderCtrlVcGetFirstTrack[] __asm__("s_09612aac");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcGetFirstTrackInFolder __asm__("d_09cf9f94");
extern const char textCPMMEPlayerFolderCtrlVcGetFirstTrackInFolder[] __asm__("s_09612b00");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcFolderList __asm__("d_09cf9f88");
extern const char textCPMMEPlayerFolderCtrlVcFolderList[] __asm__("s_09612b5c");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectGetFirstTrack __asm__("d_09cf9f7c");
extern const char textCPMMEPlayerFolderCtrlSelectGetFirstTrack[] __asm__("s_09612bac");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectGetFirstTrackInFolder __asm__("d_09cf9f70");
extern const char textCPMMEPlayerFolderCtrlSelectGetFirstTrackInFolder[] __asm__("s_09612c04");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcGetAllFtypes __asm__("d_09cf9f64");
extern const char textCPMMEPlayerFolderCtrlVcGetAllFtypes[] __asm__("s_09612c64");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectGetAllFtypes __asm__("d_09cf9f58");
extern const char textCPMMEPlayerFolderCtrlSelectGetAllFtypes[] __asm__("s_09612cb4");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcIsPlaylist __asm__("d_09cf9f4c");
extern const char textCPMMEPlayerFolderCtrlVcIsPlaylist[] __asm__("s_09612d08");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectIsPlaylist __asm__("d_09cf9f40");
extern const char textCPMMEPlayerFolderCtrlSelectIsPlaylist[] __asm__("s_09612d58");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcDumptrackTemp __asm__("d_09cf9f34");
extern const char textCPMMEPlayerFolderCtrlVcDumptrackTemp[] __asm__("s_09612dac");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectDumpTrackTemp __asm__("d_09cf9f28");
extern const char textCPMMEPlayerFolderCtrlSelectDumpTrackTemp[] __asm__("s_09612e00");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlMakeFakeFolderCount __asm__("d_09cf9f1c");
extern const char textCPMMEPlayerFolderCtrlMakeFakeFolderCount[] __asm__("s_09612e58");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectWaitForFID __asm__("d_09cf9f10");
extern const char textCPMMEPlayerFolderCtrlSelectWaitForFID[] __asm__("s_09612eb0");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlProcessEvent __asm__("d_09cf9f04");
extern const char textCPMMEPlayerFolderCtrlProcessEvent[] __asm__("s_09612f04");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlDeselectAll __asm__("d_09cf9ef8");
extern const char textCPMMEPlayerFolderCtrlDeselectAll[] __asm__("s_09612f54");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcGetSyncFlagForMsid __asm__("d_09cf9eec");
extern const char textCPMMEPlayerFolderCtrlVcGetSyncFlagForMsid[] __asm__("s_09612fa4");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectGetSyncFlagForMsid __asm__("d_09cf9ee0");
extern const char textCPMMEPlayerFolderCtrlSelectGetSyncFlagForMsid[] __asm__("s_09612ffc");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlPrintFolder __asm__("d_09cf9ed4");
extern const char textCPMMEPlayerFolderCtrlPrintFolder[] __asm__("s_09613058");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlPrintFile __asm__("d_09cf9ec8");
extern const char textCPMMEPlayerFolderCtrlPrintFile[] __asm__("s_096130a8");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlRequestList __asm__("d_09cf9ebc");
extern const char textCPMMEPlayerFolderCtrlRequestList[] __asm__("s_096130f4");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSetListCount __asm__("d_09cf9eb0");
extern const char textCPMMEPlayerFolderCtrlSetListCount[] __asm__("s_09613144");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSetList __asm__("d_09cf9ea4");
extern const char textCPMMEPlayerFolderCtrlSetList[] __asm__("s_09613194");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectGetFirstTrackContentFilters __asm__("d_09cf9e98");
extern const char textCPMMEPlayerFolderCtrlSelectGetFirstTrackContentFilters[] __asm__("s_096131e0");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlOnNewFirstTrack __asm__("d_09cf9e8c");
extern const char textCPMMEPlayerFolderCtrlOnNewFirstTrack[] __asm__("s_09613244");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcGetSyncFlagForFolder __asm__("d_09cf9e80");
extern const char textCPMMEPlayerFolderCtrlVcGetSyncFlagForFolder[] __asm__("s_09613298");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectGetSyncFlagForFolder __asm__("d_09cf9e74");
extern const char textCPMMEPlayerFolderCtrlSelectGetSyncFlagForFolder[] __asm__("s_096132f0");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectWaitFidByPath __asm__("d_09cf9e68");
extern const char textCPMMEPlayerFolderCtrlSelectWaitFidByPath[] __asm__("s_0961334c");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlWaitForFidByPath __asm__("d_09cf9e5c");
extern const char textCPMMEPlayerFolderCtrlWaitForFidByPath[] __asm__("s_096133a4");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlGetPlaybackFolderPath __asm__("d_09cf9e50");
extern const char textCPMMEPlayerFolderCtrlGetPlaybackFolderPath[] __asm__("s_096133f8");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSetPlaybackModes __asm__("d_09cf9e44");
extern const char textCPMMEPlayerFolderCtrlSetPlaybackModes[] __asm__("s_09613450");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectDetailInfoFromNowplaying __asm__("d_09cf9e38");
extern const char textCPMMEPlayerFolderCtrlSelectDetailInfoFromNowplaying[] __asm__("s_096134a4");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlUpdateMaxtimeStamp __asm__("d_09cf9e2c");
extern const char textCPMMEPlayerFolderCtrlUpdateMaxtimeStamp[] __asm__("s_09613504");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlRequestDetailInfo __asm__("d_09cf9e20");
extern const char textCPMMEPlayerFolderCtrlRequestDetailInfo[] __asm__("s_09613558");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcSelectGetOffsetFromPlaylistTrack __asm__("d_09cf9e14");
extern const char textCPMMEPlayerFolderCtrlVcSelectGetOffsetFromPlaylistTrack[] __asm__("s_096135ac");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectGetOffsetFromPlaylisttrack __asm__("d_09cf9e08");
extern const char textCPMMEPlayerFolderCtrlSelectGetOffsetFromPlaylisttrack[] __asm__("s_09613610");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlSelectWaitForPlaylistFidByPath __asm__("d_09cf9dfc");
extern const char textCPMMEPlayerFolderCtrlSelectWaitForPlaylistFidByPath[] __asm__("s_09613674");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlGetMaxTimestampFromMedialist __asm__("d_09cf9df0");
extern const char textCPMMEPlayerFolderCtrlGetMaxTimestampFromMedialist[] __asm__("s_096136d4");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlGetSyncFlagsFromMedialist __asm__("d_09cf9de4");
extern const char textCPMMEPlayerFolderCtrlGetSyncFlagsFromMedialist[] __asm__("s_09613734");
extern const CHBTraceInfo traceCPMMEPlayerFolderCtrlVcGetTimestamp __asm__("d_09cf9dd8");
extern const char textCPMMEPlayerFolderCtrlVcGetTimestamp[] __asm__("s_09613790");
extern CHBStringSlot trackViews[2] __asm__("d_09cf9dd0");
extern const char textWPtracktemp[] __asm__("s_096137e0");
extern const char textWRtracktemp[] __asm__("s_096137f0");
extern CHBStringSlot folderViews[2] __asm__("d_09cf9dc8");
extern const char textWPfoldertemp[] __asm__("s_09613800");
extern const char textWRfoldertemp[] __asm__("s_09613810");

void staticInitPMMEPlayerFolderCtrl(int initialize, int priority) __asm__("FUN_087c1a5c");

void staticInitPMMEPlayerFolderCtrl(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTMMEQueryExecutorSelect, textTMMEQueryExecutorSelect);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTMMEQueryExecutorValuesChanged, textTMMEQueryExecutorValuesChanged);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTMMEQueryExecutorRelease, textTMMEQueryExecutorRelease);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTMMEQueryExecutorReleaseAll, textTMMEQueryExecutorReleaseAll);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTPMMEDMSListenerStateChanged, textTPMMEDMSListenerStateChanged);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTPMMEDMSListenerSelect, textTPMMEDMSListenerSelect);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTPMMEDMSListenerValuesChanged, textTPMMEDMSListenerValuesChanged);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSetEnable, textCPMMEPlayerFolderCtrlSetEnable);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlValuesChanged, textCPMMEPlayerFolderCtrlValuesChanged);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcCountTracks, textCPMMEPlayerFolderCtrlVcCountTracks);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcCountFolders, textCPMMEPlayerFolderCtrlVcCountFolders);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcRootFolder, textCPMMEPlayerFolderCtrlVcRootFolder);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcTracksInFolder, textCPMMEPlayerFolderCtrlVcTracksInFolder);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcFoldersInFolder, textCPMMEPlayerFolderCtrlVcFoldersInFolder);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlGetSQLTrackSession, textCPMMEPlayerFolderCtrlGetSQLTrackSession);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcDetailInfo, textCPMMEPlayerFolderCtrlVcDetailInfo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlMakeTrackList, textCPMMEPlayerFolderCtrlMakeTrackList);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcGetPosFromTrackTemp, textCPMMEPlayerFolderCtrlVcGetPosFromTrackTemp);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcGetPosFromFolderTemp, textCPMMEPlayerFolderCtrlVcGetPosFromFolderTemp);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcGetInfoFromFolder, textCPMMEPlayerFolderCtrlVcGetInfoFromFolder);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcGetFolderFromTrack, textCPMMEPlayerFolderCtrlVcGetFolderFromTrack);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectCountTracks, textCPMMEPlayerFolderCtrlSelectCountTracks);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectCountFolders, textCPMMEPlayerFolderCtrlSelectCountFolders);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectRootFolder, textCPMMEPlayerFolderCtrlSelectRootFolder);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectFoldersInFolder, textCPMMEPlayerFolderCtrlSelectFoldersInFolder);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectDetailInfo, textCPMMEPlayerFolderCtrlSelectDetailInfo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectGetPosFromFolderTemp, textCPMMEPlayerFolderCtrlSelectGetPosFromFolderTemp);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectGetPosFromTrackTemp, textCPMMEPlayerFolderCtrlSelectGetPosFromTrackTemp);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectGetInfoFromFolder, textCPMMEPlayerFolderCtrlSelectGetInfoFromFolder);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlExecuteCreateTrackTemp, textCPMMEPlayerFolderCtrlExecuteCreateTrackTemp);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectTracksInFolder, textCPMMEPlayerFolderCtrlSelectTracksInFolder);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectGetFolderFromTrack, textCPMMEPlayerFolderCtrlSelectGetFolderFromTrack);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcRootFolderForFake, textCPMMEPlayerFolderCtrlVcRootFolderForFake);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectRootFolderForFake, textCPMMEPlayerFolderCtrlSelectRootFolderForFake);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSetFolderTrackSize, textCPMMEPlayerFolderCtrlSetFolderTrackSize);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlRequestSetActiveMedia, textCPMMEPlayerFolderCtrlRequestSetActiveMedia);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlRequestChangeFolder, textCPMMEPlayerFolderCtrlRequestChangeFolder);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlExecuteDropTrackFolderTemp, textCPMMEPlayerFolderCtrlExecuteDropTrackFolderTemp);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectResult, textCPMMEPlayerFolderCtrlSelectResult);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlExecuteResult, textCPMMEPlayerFolderCtrlExecuteResult);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectFolderForSetTrack, textCPMMEPlayerFolderCtrlSelectFolderForSetTrack);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectFolderForRepeat, textCPMMEPlayerFolderCtrlSelectFolderForRepeat);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcFolderForRepeat, textCPMMEPlayerFolderCtrlVcFolderForRepeat);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcFolderForSetTrack, textCPMMEPlayerFolderCtrlVcFolderForSetTrack);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectFullPathLib, textCPMMEPlayerFolderCtrlSelectFullPathLib);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcFullPathLib, textCPMMEPlayerFolderCtrlVcFullPathLib);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlRequestSetRating, textCPMMEPlayerFolderCtrlRequestSetRating);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSkipFolder, textCPMMEPlayerFolderCtrlSkipFolder);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcGetFirstTrack, textCPMMEPlayerFolderCtrlVcGetFirstTrack);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcGetFirstTrackInFolder, textCPMMEPlayerFolderCtrlVcGetFirstTrackInFolder);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcFolderList, textCPMMEPlayerFolderCtrlVcFolderList);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectGetFirstTrack, textCPMMEPlayerFolderCtrlSelectGetFirstTrack);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectGetFirstTrackInFolder, textCPMMEPlayerFolderCtrlSelectGetFirstTrackInFolder);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcGetAllFtypes, textCPMMEPlayerFolderCtrlVcGetAllFtypes);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectGetAllFtypes, textCPMMEPlayerFolderCtrlSelectGetAllFtypes);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcIsPlaylist, textCPMMEPlayerFolderCtrlVcIsPlaylist);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectIsPlaylist, textCPMMEPlayerFolderCtrlSelectIsPlaylist);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcDumptrackTemp, textCPMMEPlayerFolderCtrlVcDumptrackTemp);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectDumpTrackTemp, textCPMMEPlayerFolderCtrlSelectDumpTrackTemp);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlMakeFakeFolderCount, textCPMMEPlayerFolderCtrlMakeFakeFolderCount);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectWaitForFID, textCPMMEPlayerFolderCtrlSelectWaitForFID);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlProcessEvent, textCPMMEPlayerFolderCtrlProcessEvent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlDeselectAll, textCPMMEPlayerFolderCtrlDeselectAll);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcGetSyncFlagForMsid, textCPMMEPlayerFolderCtrlVcGetSyncFlagForMsid);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectGetSyncFlagForMsid, textCPMMEPlayerFolderCtrlSelectGetSyncFlagForMsid);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlPrintFolder, textCPMMEPlayerFolderCtrlPrintFolder);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlPrintFile, textCPMMEPlayerFolderCtrlPrintFile);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlRequestList, textCPMMEPlayerFolderCtrlRequestList);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSetListCount, textCPMMEPlayerFolderCtrlSetListCount);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSetList, textCPMMEPlayerFolderCtrlSetList);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectGetFirstTrackContentFilters, textCPMMEPlayerFolderCtrlSelectGetFirstTrackContentFilters);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlOnNewFirstTrack, textCPMMEPlayerFolderCtrlOnNewFirstTrack);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcGetSyncFlagForFolder, textCPMMEPlayerFolderCtrlVcGetSyncFlagForFolder);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectGetSyncFlagForFolder, textCPMMEPlayerFolderCtrlSelectGetSyncFlagForFolder);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectWaitFidByPath, textCPMMEPlayerFolderCtrlSelectWaitFidByPath);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlWaitForFidByPath, textCPMMEPlayerFolderCtrlWaitForFidByPath);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlGetPlaybackFolderPath, textCPMMEPlayerFolderCtrlGetPlaybackFolderPath);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSetPlaybackModes, textCPMMEPlayerFolderCtrlSetPlaybackModes);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectDetailInfoFromNowplaying, textCPMMEPlayerFolderCtrlSelectDetailInfoFromNowplaying);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlUpdateMaxtimeStamp, textCPMMEPlayerFolderCtrlUpdateMaxtimeStamp);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlRequestDetailInfo, textCPMMEPlayerFolderCtrlRequestDetailInfo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcSelectGetOffsetFromPlaylistTrack, textCPMMEPlayerFolderCtrlVcSelectGetOffsetFromPlaylistTrack);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectGetOffsetFromPlaylisttrack, textCPMMEPlayerFolderCtrlSelectGetOffsetFromPlaylisttrack);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlSelectWaitForPlaylistFidByPath, textCPMMEPlayerFolderCtrlSelectWaitForPlaylistFidByPath);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlGetMaxTimestampFromMedialist, textCPMMEPlayerFolderCtrlGetMaxTimestampFromMedialist);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlGetSyncFlagsFromMedialist, textCPMMEPlayerFolderCtrlGetSyncFlagsFromMedialist);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCPMMEPlayerFolderCtrlVcGetTimestamp, textCPMMEPlayerFolderCtrlVcGetTimestamp);
    if (int now = priority == 0xffff && initialize == 1) {
        constructString(&trackViews[0], textWPtracktemp);
        constructString(&trackViews[1], textWRtracktemp);
    }
    if (int now = priority == 0xffff && initialize == 1) {
        constructString(&folderViews[0], textWPfoldertemp);
        constructString(&folderViews[1], textWRfoldertemp);
    }
    if (int now = priority == 0xffff && initialize == 0) {
        CHBStringSlot *view = folderViews + 2;
        for (;;) {
            if (view == folderViews)
                break;
            --view;
            destroyString(view);
        }
    }
    if (int now = priority == 0xffff && initialize == 0) {
        CHBStringSlot *view = trackViews + 2;
        for (;;) {
            if (view == trackViews)
                break;
            --view;
            destroyString(view);
        }
    }
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcGetTimestamp);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlGetSyncFlagsFromMedialist);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlGetMaxTimestampFromMedialist);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectWaitForPlaylistFidByPath);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectGetOffsetFromPlaylisttrack);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcSelectGetOffsetFromPlaylistTrack);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlRequestDetailInfo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlUpdateMaxtimeStamp);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectDetailInfoFromNowplaying);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSetPlaybackModes);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlGetPlaybackFolderPath);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlWaitForFidByPath);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectWaitFidByPath);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectGetSyncFlagForFolder);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcGetSyncFlagForFolder);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlOnNewFirstTrack);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectGetFirstTrackContentFilters);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSetList);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSetListCount);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlRequestList);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlPrintFile);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlPrintFolder);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectGetSyncFlagForMsid);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcGetSyncFlagForMsid);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlDeselectAll);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlProcessEvent);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectWaitForFID);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlMakeFakeFolderCount);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectDumpTrackTemp);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcDumptrackTemp);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectIsPlaylist);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcIsPlaylist);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectGetAllFtypes);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcGetAllFtypes);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectGetFirstTrackInFolder);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectGetFirstTrack);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcFolderList);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcGetFirstTrackInFolder);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcGetFirstTrack);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSkipFolder);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlRequestSetRating);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcFullPathLib);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectFullPathLib);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcFolderForSetTrack);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcFolderForRepeat);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectFolderForRepeat);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectFolderForSetTrack);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlExecuteResult);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectResult);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlExecuteDropTrackFolderTemp);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlRequestChangeFolder);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlRequestSetActiveMedia);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSetFolderTrackSize);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectRootFolderForFake);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcRootFolderForFake);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectGetFolderFromTrack);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectTracksInFolder);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlExecuteCreateTrackTemp);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectGetInfoFromFolder);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectGetPosFromTrackTemp);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectGetPosFromFolderTemp);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectDetailInfo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectFoldersInFolder);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectRootFolder);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectCountFolders);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSelectCountTracks);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcGetFolderFromTrack);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcGetInfoFromFolder);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcGetPosFromFolderTemp);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcGetPosFromTrackTemp);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlMakeTrackList);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcDetailInfo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlGetSQLTrackSession);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcFoldersInFolder);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcTracksInFolder);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcRootFolder);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcCountFolders);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlVcCountTracks);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlValuesChanged);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCPMMEPlayerFolderCtrlSetEnable);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTPMMEDMSListenerValuesChanged);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTPMMEDMSListenerSelect);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTPMMEDMSListenerStateChanged);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTMMEQueryExecutorReleaseAll);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTMMEQueryExecutorRelease);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTMMEQueryExecutorValuesChanged);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTMMEQueryExecutorSelect);
}
