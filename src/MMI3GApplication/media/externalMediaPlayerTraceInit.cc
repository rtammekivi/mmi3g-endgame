/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceIGExternalMediaPlayerHandleRequestConnectToDevice __asm__("d_09d77468");
extern const char nameIGExternalMediaPlayerHandleRequestConnectToDevice[] __asm__("s_0993eb84");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandleRequestDisconnectFromDevice __asm__("d_09d7745c");
extern const char nameIGExternalMediaPlayerHandleRequestDisconnectFromDevice[] __asm__("s_0993ebe4");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandleRequestInit __asm__("d_09d77450");
extern const char nameIGExternalMediaPlayerHandleRequestInit[] __asm__("s_0993ec4c");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandleRequestInsert __asm__("d_09d77444");
extern const char nameIGExternalMediaPlayerHandleRequestInsert[] __asm__("s_0993eca4");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandleRequestLoad __asm__("d_09d77438");
extern const char nameIGExternalMediaPlayerHandleRequestLoad[] __asm__("s_0993ecfc");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandleRequestEject __asm__("d_09d7742c");
extern const char nameIGExternalMediaPlayerHandleRequestEject[] __asm__("s_0993ed54");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandleRequestSelectSlot __asm__("d_09d77420");
extern const char nameIGExternalMediaPlayerHandleRequestSelectSlot[] __asm__("s_0993edac");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandleRequestCloseDoor __asm__("d_09d77414");
extern const char nameIGExternalMediaPlayerHandleRequestCloseDoor[] __asm__("s_0993ee08");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandleRequestLoaderInfo __asm__("d_09d77408");
extern const char nameIGExternalMediaPlayerHandleRequestLoaderInfo[] __asm__("s_0993ee64");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandleRequestDiagnosticInfo __asm__("d_09d773fc");
extern const char nameIGExternalMediaPlayerHandleRequestDiagnosticInfo[] __asm__("s_0993eec0");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandleRequestDriveInfo __asm__("d_09d773f0");
extern const char nameIGExternalMediaPlayerHandleRequestDriveInfo[] __asm__("s_0993ef20");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandleRequestDiscInfo __asm__("d_09d773e4");
extern const char nameIGExternalMediaPlayerHandleRequestDiscInfo[] __asm__("s_0993ef7c");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandleRequestSetDriveSpeed __asm__("d_09d773d8");
extern const char nameIGExternalMediaPlayerHandleRequestSetDriveSpeed[] __asm__("s_0993efd8");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandleRequestEnableDrive __asm__("d_09d773cc");
extern const char nameIGExternalMediaPlayerHandleRequestEnableDrive[] __asm__("s_0993f038");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandleRequestDisableDrive __asm__("d_09d773c0");
extern const char nameIGExternalMediaPlayerHandleRequestDisableDrive[] __asm__("s_0993f094");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXPlay __asm__("d_09d773b4");
extern const char nameIGExternalMediaPlayerHandlePOSIXPlay[] __asm__("s_0993f0f4");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXPause __asm__("d_09d773a8");
extern const char nameIGExternalMediaPlayerHandlePOSIXPause[] __asm__("s_0993f148");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXResume __asm__("d_09d7739c");
extern const char nameIGExternalMediaPlayerHandlePOSIXResume[] __asm__("s_0993f19c");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXStop __asm__("d_09d77390");
extern const char nameIGExternalMediaPlayerHandlePOSIXStop[] __asm__("s_0993f1f4");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXNextTrack __asm__("d_09d77384");
extern const char nameIGExternalMediaPlayerHandlePOSIXNextTrack[] __asm__("s_0993f248");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXPrevTrack __asm__("d_09d77378");
extern const char nameIGExternalMediaPlayerHandlePOSIXPrevTrack[] __asm__("s_0993f2a0");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXFastFWD __asm__("d_09d7736c");
extern const char nameIGExternalMediaPlayerHandlePOSIXFastFWD[] __asm__("s_0993f2f8");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXFastRWD __asm__("d_09d77360");
extern const char nameIGExternalMediaPlayerHandlePOSIXFastRWD[] __asm__("s_0993f350");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXSetPlayTrackPos __asm__("d_09d77354");
extern const char nameIGExternalMediaPlayerHandlePOSIXSetPlayTrackPos[] __asm__("s_0993f3a8");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXSetPlayTimePos __asm__("d_09d77348");
extern const char nameIGExternalMediaPlayerHandlePOSIXSetPlayTimePos[] __asm__("s_0993f408");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXSelectSlot __asm__("d_09d7733c");
extern const char nameIGExternalMediaPlayerHandlePOSIXSelectSlot[] __asm__("s_0993f468");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXGetDeviceState __asm__("d_09d77330");
extern const char nameIGExternalMediaPlayerHandlePOSIXGetDeviceState[] __asm__("s_0993f4c4");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXGetPlayState __asm__("d_09d77324");
extern const char nameIGExternalMediaPlayerHandlePOSIXGetPlayState[] __asm__("s_0993f524");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXGetTrackPos __asm__("d_09d77318");
extern const char nameIGExternalMediaPlayerHandlePOSIXGetTrackPos[] __asm__("s_0993f580");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXGetPlayTimePos __asm__("d_09d7730c");
extern const char nameIGExternalMediaPlayerHandlePOSIXGetPlayTimePos[] __asm__("s_0993f5dc");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXGetNumberOfSlots __asm__("d_09d77300");
extern const char nameIGExternalMediaPlayerHandlePOSIXGetNumberOfSlots[] __asm__("s_0993f63c");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXGetSelectedSlot __asm__("d_09d772f4");
extern const char nameIGExternalMediaPlayerHandlePOSIXGetSelectedSlot[] __asm__("s_0993f69c");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXGetSlotInfo __asm__("d_09d772e8");
extern const char nameIGExternalMediaPlayerHandlePOSIXGetSlotInfo[] __asm__("s_0993f6fc");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXGetFolderEntry __asm__("d_09d772dc");
extern const char nameIGExternalMediaPlayerHandlePOSIXGetFolderEntry[] __asm__("s_0993f758");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXGetPath __asm__("d_09d772d0");
extern const char nameIGExternalMediaPlayerHandlePOSIXGetPath[] __asm__("s_0993f7b8");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXGetAttr __asm__("d_09d772c4");
extern const char nameIGExternalMediaPlayerHandlePOSIXGetAttr[] __asm__("s_0993f810");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXGetRandomMode __asm__("d_09d772b8");
extern const char nameIGExternalMediaPlayerHandlePOSIXGetRandomMode[] __asm__("s_0993f868");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXGetScanMode __asm__("d_09d772ac");
extern const char nameIGExternalMediaPlayerHandlePOSIXGetScanMode[] __asm__("s_0993f8c4");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXGetRepeatMode __asm__("d_09d772a0");
extern const char nameIGExternalMediaPlayerHandlePOSIXGetRepeatMode[] __asm__("s_0993f920");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXSetRandomMode __asm__("d_09d77294");
extern const char nameIGExternalMediaPlayerHandlePOSIXSetRandomMode[] __asm__("s_0993f97c");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXSetScanMode __asm__("d_09d77288");
extern const char nameIGExternalMediaPlayerHandlePOSIXSetScanMode[] __asm__("s_0993f9d8");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXSetRepeatMode __asm__("d_09d7727c");
extern const char nameIGExternalMediaPlayerHandlePOSIXSetRepeatMode[] __asm__("s_0993fa34");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXGetSong __asm__("d_09d77270");
extern const char nameIGExternalMediaPlayerHandlePOSIXGetSong[] __asm__("s_0993fa90");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXGetAlbum __asm__("d_09d77264");
extern const char nameIGExternalMediaPlayerHandlePOSIXGetAlbum[] __asm__("s_0993fae8");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXGetArtist __asm__("d_09d77258");
extern const char nameIGExternalMediaPlayerHandlePOSIXGetArtist[] __asm__("s_0993fb40");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXGetGenre __asm__("d_09d7724c");
extern const char nameIGExternalMediaPlayerHandlePOSIXGetGenre[] __asm__("s_0993fb98");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXGetComposer __asm__("d_09d77240");
extern const char nameIGExternalMediaPlayerHandlePOSIXGetComposer[] __asm__("s_0993fbf0");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXGetReleaseDate __asm__("d_09d77234");
extern const char nameIGExternalMediaPlayerHandlePOSIXGetReleaseDate[] __asm__("s_0993fc4c");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXGetPublisher __asm__("d_09d77228");
extern const char nameIGExternalMediaPlayerHandlePOSIXGetPublisher[] __asm__("s_0993fcac");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXGetComment __asm__("d_09d7721c");
extern const char nameIGExternalMediaPlayerHandlePOSIXGetComment[] __asm__("s_0993fd08");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXGetNumberOfTracks __asm__("d_09d77210");
extern const char nameIGExternalMediaPlayerHandlePOSIXGetNumberOfTracks[] __asm__("s_0993fd64");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXEject __asm__("d_09d77204");
extern const char nameIGExternalMediaPlayerHandlePOSIXEject[] __asm__("s_0993fdc4");
extern const CHBTraceInfo traceIGExternalMediaPlayerHandlePOSIXLoad __asm__("d_09d771f8");
extern const char nameIGExternalMediaPlayerHandlePOSIXLoad[] __asm__("s_0993fe18");

void staticInitExternalMediaPlayerTraces(int initialize, int priority) __asm__("FUN_08f8f634");

void staticInitExternalMediaPlayerTraces(int initialize, int priority)
{
    int k = 0xffff;
    int first = priority == k;
    int starting = initialize == 1;
    int g = first & starting;
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandleRequestConnectToDevice, nameIGExternalMediaPlayerHandleRequestConnectToDevice);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandleRequestDisconnectFromDevice, nameIGExternalMediaPlayerHandleRequestDisconnectFromDevice);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandleRequestInit, nameIGExternalMediaPlayerHandleRequestInit);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandleRequestInsert, nameIGExternalMediaPlayerHandleRequestInsert);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandleRequestLoad, nameIGExternalMediaPlayerHandleRequestLoad);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandleRequestEject, nameIGExternalMediaPlayerHandleRequestEject);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandleRequestSelectSlot, nameIGExternalMediaPlayerHandleRequestSelectSlot);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandleRequestCloseDoor, nameIGExternalMediaPlayerHandleRequestCloseDoor);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandleRequestLoaderInfo, nameIGExternalMediaPlayerHandleRequestLoaderInfo);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandleRequestDiagnosticInfo, nameIGExternalMediaPlayerHandleRequestDiagnosticInfo);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandleRequestDriveInfo, nameIGExternalMediaPlayerHandleRequestDriveInfo);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandleRequestDiscInfo, nameIGExternalMediaPlayerHandleRequestDiscInfo);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandleRequestSetDriveSpeed, nameIGExternalMediaPlayerHandleRequestSetDriveSpeed);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandleRequestEnableDrive, nameIGExternalMediaPlayerHandleRequestEnableDrive);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandleRequestDisableDrive, nameIGExternalMediaPlayerHandleRequestDisableDrive);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXPlay, nameIGExternalMediaPlayerHandlePOSIXPlay);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXPause, nameIGExternalMediaPlayerHandlePOSIXPause);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXResume, nameIGExternalMediaPlayerHandlePOSIXResume);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXStop, nameIGExternalMediaPlayerHandlePOSIXStop);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXNextTrack, nameIGExternalMediaPlayerHandlePOSIXNextTrack);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXPrevTrack, nameIGExternalMediaPlayerHandlePOSIXPrevTrack);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXFastFWD, nameIGExternalMediaPlayerHandlePOSIXFastFWD);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXFastRWD, nameIGExternalMediaPlayerHandlePOSIXFastRWD);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXSetPlayTrackPos, nameIGExternalMediaPlayerHandlePOSIXSetPlayTrackPos);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXSetPlayTimePos, nameIGExternalMediaPlayerHandlePOSIXSetPlayTimePos);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXSelectSlot, nameIGExternalMediaPlayerHandlePOSIXSelectSlot);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXGetDeviceState, nameIGExternalMediaPlayerHandlePOSIXGetDeviceState);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXGetPlayState, nameIGExternalMediaPlayerHandlePOSIXGetPlayState);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXGetTrackPos, nameIGExternalMediaPlayerHandlePOSIXGetTrackPos);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXGetPlayTimePos, nameIGExternalMediaPlayerHandlePOSIXGetPlayTimePos);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXGetNumberOfSlots, nameIGExternalMediaPlayerHandlePOSIXGetNumberOfSlots);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXGetSelectedSlot, nameIGExternalMediaPlayerHandlePOSIXGetSelectedSlot);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXGetSlotInfo, nameIGExternalMediaPlayerHandlePOSIXGetSlotInfo);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXGetFolderEntry, nameIGExternalMediaPlayerHandlePOSIXGetFolderEntry);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXGetPath, nameIGExternalMediaPlayerHandlePOSIXGetPath);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXGetAttr, nameIGExternalMediaPlayerHandlePOSIXGetAttr);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXGetRandomMode, nameIGExternalMediaPlayerHandlePOSIXGetRandomMode);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXGetScanMode, nameIGExternalMediaPlayerHandlePOSIXGetScanMode);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXGetRepeatMode, nameIGExternalMediaPlayerHandlePOSIXGetRepeatMode);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXSetRandomMode, nameIGExternalMediaPlayerHandlePOSIXSetRandomMode);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXSetScanMode, nameIGExternalMediaPlayerHandlePOSIXSetScanMode);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXSetRepeatMode, nameIGExternalMediaPlayerHandlePOSIXSetRepeatMode);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXGetSong, nameIGExternalMediaPlayerHandlePOSIXGetSong);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXGetAlbum, nameIGExternalMediaPlayerHandlePOSIXGetAlbum);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXGetArtist, nameIGExternalMediaPlayerHandlePOSIXGetArtist);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXGetGenre, nameIGExternalMediaPlayerHandlePOSIXGetGenre);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXGetComposer, nameIGExternalMediaPlayerHandlePOSIXGetComposer);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXGetReleaseDate, nameIGExternalMediaPlayerHandlePOSIXGetReleaseDate);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXGetPublisher, nameIGExternalMediaPlayerHandlePOSIXGetPublisher);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXGetComment, nameIGExternalMediaPlayerHandlePOSIXGetComment);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXGetNumberOfTracks, nameIGExternalMediaPlayerHandlePOSIXGetNumberOfTracks);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXEject, nameIGExternalMediaPlayerHandlePOSIXEject);
    if (int c = g)
        traceInfoInit(&traceIGExternalMediaPlayerHandlePOSIXLoad, nameIGExternalMediaPlayerHandlePOSIXLoad);
    int stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXLoad);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXEject);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXGetNumberOfTracks);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXGetComment);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXGetPublisher);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXGetReleaseDate);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXGetComposer);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXGetGenre);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXGetArtist);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXGetAlbum);
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXGetSong);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXSetRepeatMode);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXSetScanMode);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXSetRandomMode);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXGetRepeatMode);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXGetScanMode);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXGetRandomMode);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXGetAttr);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXGetPath);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXGetFolderEntry);
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXGetSlotInfo);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXGetSelectedSlot);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXGetNumberOfSlots);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXGetPlayTimePos);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXGetTrackPos);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXGetPlayState);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXGetDeviceState);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXSelectSlot);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXSetPlayTimePos);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXSetPlayTrackPos);
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXFastRWD);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXFastFWD);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXPrevTrack);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXNextTrack);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXStop);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXResume);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXPause);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandlePOSIXPlay);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandleRequestDisableDrive);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandleRequestEnableDrive);
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandleRequestSetDriveSpeed);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandleRequestDiscInfo);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandleRequestDriveInfo);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandleRequestDiagnosticInfo);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandleRequestLoaderInfo);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandleRequestCloseDoor);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandleRequestSelectSlot);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandleRequestEject);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandleRequestLoad);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandleRequestInsert);
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandleRequestInit);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandleRequestDisconnectFromDevice);
    if (int c = g)
        traceInfoFini(&traceIGExternalMediaPlayerHandleRequestConnectToDevice);
}
