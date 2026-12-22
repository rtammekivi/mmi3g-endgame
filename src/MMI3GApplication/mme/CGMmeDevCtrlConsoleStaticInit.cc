/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CParameterInfo;
class CRequestInfo;

struct CConsoleSource {
    int m_0[4];
};

typedef void (*RequestHandler)();

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructConsoleSource(CConsoleSource *source) __asm__("FUN_083fdd88");
void requestInfoInit(CRequestInfo *info, RequestHandler handler, const char *name, const char *help) __asm__("FUN_0807c028");
void parameterInfoInit(CParameterInfo *info, CRequestInfo *request, const char *name, int type) __asm__("FUN_0807b720");
void parameterInfoFini(CParameterInfo *info) __asm__("FUN_0807b794");
void requestInfoFini(CRequestInfo *info) __asm__("FUN_0807c174");
void destroyConsoleSource(CConsoleSource *source) __asm__("FUN_083fddac");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceCGMmePlaybackIfRequestPlayback __asm__("d_09cdb3c8");
extern const char textCGMmePlaybackIfRequestPlayback[] __asm__("s_09504c70");
extern const CHBTraceInfo traceCGMmePlaybackIfRequestPos __asm__("d_09cdb3bc");
extern const char textCGMmePlaybackIfRequestPos[] __asm__("s_09504cac");
extern const CHBTraceInfo traceCGMmePlaybackIfRequestMetadata __asm__("d_09cdb3b0");
extern const char textCGMmePlaybackIfRequestMetadata[] __asm__("s_09504ce4");
extern const CHBTraceInfo traceCGMmePlaybackIfResponseMetadata __asm__("d_09cdb3a4");
extern const char textCGMmePlaybackIfResponseMetadata[] __asm__("s_09504d20");
extern const CHBTraceInfo traceCGMmePlaybackIfUpdatePlayback __asm__("d_09cdb398");
extern const char textCGMmePlaybackIfUpdatePlayback[] __asm__("s_09504d5c");
extern const CHBTraceInfo traceCGMmePlaybackIfUpdatePos __asm__("d_09cdb38c");
extern const char textCGMmePlaybackIfUpdatePos[] __asm__("s_09504d98");
extern const CHBTraceInfo traceCGMmePlaybackIfUpdatePreview __asm__("d_09cdb380");
extern const char textCGMmePlaybackIfUpdatePreview[] __asm__("s_09504dcc");
extern const CHBTraceInfo traceCGMmePlaybackIfNotifyError __asm__("d_09cdb374");
extern const char textCGMmePlaybackIfNotifyError[] __asm__("s_09504e04");
extern const CHBTraceInfo traceCGMmePlaybackIfNotifyEvent __asm__("d_09cdb368");
extern const char textCGMmePlaybackIfNotifyEvent[] __asm__("s_09504e3c");
extern CConsoleSource consoleSource __asm__("d_09cdb358");
extern CRequestInfo requestInfoMmeDevCtrlPlaybackSetPlayMode __asm__("d_09cdb33c");
void handleMmeDevCtrlPlaybackSetPlayMode() __asm__("FUN_083fde08");
extern const char nameMmeDevCtrlPlaybackSetPlayMode[] __asm__("s_09504e74");
extern const char helpMmeDevCtrlPlaybackSetPlayMode[] __asm__("s_09504e94");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackSetPlayModeMode __asm__("d_09cdb32c");
extern const char textMode[] __asm__("s_09504ec8");
extern CRequestInfo requestInfoPlay __asm__("d_09cdb310");
void handlePlay() __asm__("FUN_083fdea4");
extern const char namePlay[] __asm__("s_09504ed0");
extern const char helpPlay[] __asm__("s_09504eec");
extern CRequestInfo requestInfoPause __asm__("d_09cdb2f4");
void handlePause() __asm__("FUN_083fdee4");
extern const char namePause[] __asm__("s_09504ef4");
extern const char helpPause[] __asm__("s_09504f10");
extern CRequestInfo requestInfoStop __asm__("d_09cdb2d8");
void handleStop() __asm__("FUN_083fdf24");
extern const char nameStop[] __asm__("s_09504f18");
extern const char helpStop[] __asm__("s_09504f34");
extern CRequestInfo requestInfoMmeDevCtrlPlaybackSeek __asm__("d_09cdb2bc");
void handleMmeDevCtrlPlaybackSeek() __asm__("FUN_083fdf64");
extern const char nameMmeDevCtrlPlaybackSeek[] __asm__("s_09504f3c");
extern const char helpMmeDevCtrlPlaybackSeek[] __asm__("s_09504f58");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackSeekSpeed __asm__("d_09cdb2ac");
extern const char textSpeed[] __asm__("s_09504f90");
extern CRequestInfo requestInfoMmeDevCtrlPlaybackSkip __asm__("d_09cdb290");
void handleMmeDevCtrlPlaybackSkip() __asm__("FUN_083fdff4");
extern const char nameMmeDevCtrlPlaybackSkip[] __asm__("s_09504f98");
extern const char helpMmeDevCtrlPlaybackSkip[] __asm__("s_09504fb4");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackSkipDirection __asm__("d_09cdb280");
extern const char textDirection[] __asm__("s_09504fe0");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackSkipForce __asm__("d_09cdb270");
extern const char textForce[] __asm__("s_09504fec");
extern CRequestInfo requestInfoMmeDevCtrlPlaybackSetPlayPos __asm__("d_09cdb254");
void handleMmeDevCtrlPlaybackSetPlayPos() __asm__("FUN_083fe07c");
extern const char nameMmeDevCtrlPlaybackSetPlayPos[] __asm__("s_09504ff4");
extern const char helpMmeDevCtrlPlaybackSetPlayPos[] __asm__("s_09505014");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackSetPlayPosFileID __asm__("d_09cdb244");
extern const char textFileID[] __asm__("s_09505038");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackSetPlayPosTimePos __asm__("d_09cdb234");
extern const char textTimePos[] __asm__("s_09505040");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackSetPlayPosSetTime __asm__("d_09cdb224");
extern const char textSetTime[] __asm__("s_09505048");
extern CRequestInfo requestInfoMmeDevCtrlPlaybackSetTrackPos __asm__("d_09cdb208");
void handleMmeDevCtrlPlaybackSetTrackPos() __asm__("FUN_083fe118");
extern const char nameMmeDevCtrlPlaybackSetTrackPos[] __asm__("s_09505050");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackSetTrackPosTrackPos __asm__("d_09cdb1f8");
extern const char textTrackPos[] __asm__("s_09505070");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackSetTrackPosTimePos __asm__("d_09cdb1e8");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackSetTrackPosSetTime __asm__("d_09cdb1d8");
extern CRequestInfo requestInfoMmeDevCtrlPlaybackSetFilePos __asm__("d_09cdb1bc");
void handleMmeDevCtrlPlaybackSetFilePos() __asm__("FUN_083fe1a8");
extern const char nameMmeDevCtrlPlaybackSetFilePos[] __asm__("s_0950507c");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackSetFilePosMSID __asm__("d_09cdb1ac");
extern const char textMSID[] __asm__("s_0950509c");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackSetFilePosPath __asm__("d_09cdb19c");
extern const char textPath[] __asm__("s_095050a4");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackSetFilePosTimePos __asm__("d_09cdb18c");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackSetFilePosSetTime __asm__("d_09cdb17c");
extern CRequestInfo requestInfoMmeDevCtrlPlaybackSetAutoPlay __asm__("d_09cdb160");
void handleMmeDevCtrlPlaybackSetAutoPlay() __asm__("FUN_083fe270");
extern const char nameMmeDevCtrlPlaybackSetAutoPlay[] __asm__("s_095050ac");
extern const char helpMmeDevCtrlPlaybackSetAutoPlay[] __asm__("s_095050cc");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackSetAutoPlayAutoPlay __asm__("d_09cdb150");
extern const char textAutoPlay[] __asm__("s_095050e4");
extern CRequestInfo requestInfoMmeDevCtrlPlaybackContinue __asm__("d_09cdb134");
void handleMmeDevCtrlPlaybackContinue() __asm__("FUN_083fe2d8");
extern const char nameMmeDevCtrlPlaybackContinue[] __asm__("s_095050f0");
extern const char helpMmeDevCtrlPlaybackContinue[] __asm__("s_09505110");
extern CRequestInfo requestInfoMmeDevCtrlPlaybackCreateTrkSession __asm__("d_09cdb118");
void handleMmeDevCtrlPlaybackCreateTrkSession() __asm__("FUN_083fe318");
extern const char nameMmeDevCtrlPlaybackCreateTrkSession[] __asm__("s_0950512c");
extern const char helpMmeDevCtrlPlaybackCreateTrkSession[] __asm__("s_09505154");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackCreateTrkSessionSQLStatement __asm__("d_09cdb108");
extern const char textSQLStatement[] __asm__("s_09505170");
extern CRequestInfo requestInfoMmeDevCtrlPlaybackSaveTrkSession __asm__("d_09cdb0ec");
void handleMmeDevCtrlPlaybackSaveTrkSession() __asm__("FUN_083fe3a8");
extern const char nameMmeDevCtrlPlaybackSaveTrkSession[] __asm__("s_09505180");
extern const char helpMmeDevCtrlPlaybackSaveTrkSession[] __asm__("s_095051a4");
extern CRequestInfo requestInfoMmeDevCtrlPlaybackRestoreTrkSession __asm__("d_09cdb0d0");
void handleMmeDevCtrlPlaybackRestoreTrkSession() __asm__("FUN_083fe3e8");
extern const char nameMmeDevCtrlPlaybackRestoreTrkSession[] __asm__("s_095051d4");
extern const char helpMmeDevCtrlPlaybackRestoreTrkSession[] __asm__("s_095051fc");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackRestoreTrkSessionTrackSessionId __asm__("d_09cdb0c0");
extern const char textTrackSessionId[] __asm__("s_09505230");
extern CRequestInfo requestInfoMmeDevCtrlPlaybackResumeMediastore __asm__("d_09cdb0a4");
void handleMmeDevCtrlPlaybackResumeMediastore() __asm__("FUN_083fe450");
extern const char nameMmeDevCtrlPlaybackResumeMediastore[] __asm__("s_09505240");
extern const char helpMmeDevCtrlPlaybackResumeMediastore[] __asm__("s_09505268");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackResumeMediastoreMsId __asm__("d_09cdb094");
extern const char textMsId[] __asm__("s_09505294");
extern CRequestInfo requestInfoMmeDevCtrlPlaybackCreateBookmark __asm__("d_09cdb078");
void handleMmeDevCtrlPlaybackCreateBookmark() __asm__("FUN_083fe4b8");
extern const char nameMmeDevCtrlPlaybackCreateBookmark[] __asm__("s_0950529c");
extern const char helpMmeDevCtrlPlaybackCreateBookmark[] __asm__("s_095052c0");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackCreateBookmarkName __asm__("d_09cdb068");
extern const char textName[] __asm__("s_095052d8");
extern CRequestInfo requestInfoMmeDevCtrlPlaybackResumeBookmark __asm__("d_09cdb04c");
void handleMmeDevCtrlPlaybackResumeBookmark() __asm__("FUN_083fe52c");
extern const char nameMmeDevCtrlPlaybackResumeBookmark[] __asm__("s_095052e0");
extern const char helpMmeDevCtrlPlaybackResumeBookmark[] __asm__("s_09505304");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackResumeBookmarkBookmarkId __asm__("d_09cdb03c");
extern const char textBookmarkId[] __asm__("s_0950532c");
extern CRequestInfo requestInfoMmeDevCtrlPlaybackExecCmd __asm__("d_09cdb020");
void handleMmeDevCtrlPlaybackExecCmd() __asm__("FUN_083fe594");
extern const char nameMmeDevCtrlPlaybackExecCmd[] __asm__("s_09505338");
extern const char helpMmeDevCtrlPlaybackExecCmd[] __asm__("s_09505354");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackExecCmdCmd __asm__("d_09cdb010");
extern const char textCmd[] __asm__("s_09505368");
extern CRequestInfo requestInfoMmeDevCtrlPlaybackSetPlayOrder __asm__("d_09cdaff4");
void handleMmeDevCtrlPlaybackSetPlayOrder() __asm__("FUN_083fe5fc");
extern const char nameMmeDevCtrlPlaybackSetPlayOrder[] __asm__("s_0950536c");
extern const char helpMmeDevCtrlPlaybackSetPlayOrder[] __asm__("s_09505390");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackSetPlayOrderMode __asm__("d_09cdafe4");
extern CRequestInfo requestInfoMmeDevCtrlPlaybackSetRepeatMode __asm__("d_09cdafc8");
void handleMmeDevCtrlPlaybackSetRepeatMode() __asm__("FUN_083fe6d4");
extern const char nameMmeDevCtrlPlaybackSetRepeatMode[] __asm__("s_09505410");
extern const char helpMmeDevCtrlPlaybackSetRepeatMode[] __asm__("s_09505434");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackSetRepeatModeMode __asm__("d_09cdafb8");
extern CRequestInfo requestInfoUpdateTracksessionView __asm__("d_09cdaf9c");
void handleUpdateTracksessionView() __asm__("FUN_083fe798");
extern const char nameUpdateTracksessionView[] __asm__("s_09505488");
extern const char helpUpdateTracksessionView[] __asm__("s_095054b4");
extern CRequestInfo requestInfoMmeDevCtrlPlaybackGetTracksessionData __asm__("d_09cdaf80");
void handleMmeDevCtrlPlaybackGetTracksessionData() __asm__("FUN_083fe7d8");
extern const char nameMmeDevCtrlPlaybackGetTracksessionData[] __asm__("s_095054cc");
extern const char helpMmeDevCtrlPlaybackGetTracksessionData[] __asm__("s_095054f4");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackGetTracksessionDataStart __asm__("d_09cdaf70");
extern const char textStart[] __asm__("s_0950550c");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackGetTracksessionDataLength __asm__("d_09cdaf60");
extern const char textLength[] __asm__("s_09505514");
extern CRequestInfo requestInfoMmeDevCtrlPlaybackGetMetadata __asm__("d_09cdaf44");
void handleMmeDevCtrlPlaybackGetMetadata() __asm__("FUN_083fe854");
extern const char nameMmeDevCtrlPlaybackGetMetadata[] __asm__("s_0950551c");
extern const char helpMmeDevCtrlPlaybackGetMetadata[] __asm__("s_0950553c");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackGetMetadataStart __asm__("d_09cdaf34");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackGetMetadataLength __asm__("d_09cdaf24");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackGetMetadataMetadata __asm__("d_09cdaf14");
extern const char textMetadata[] __asm__("s_09505560");
extern CRequestInfo requestInfoMmeDevCtrlPlaybackEnableBlockTrace __asm__("d_09cdaef8");
void handleMmeDevCtrlPlaybackEnableBlockTrace() __asm__("FUN_083fe8f0");
extern const char nameMmeDevCtrlPlaybackEnableBlockTrace[] __asm__("s_0950556c");
extern const char helpMmeDevCtrlPlaybackEnableBlockTrace[] __asm__("s_09505594");
extern CParameterInfo parameterInfoMmeDevCtrlPlaybackEnableBlockTraceEnable __asm__("d_09cdaee8");
extern const char textEnable[] __asm__("s_095055b4");

void initMmeDevCtrlConsole(int initialize, int priority) __asm__("FUN_083febbc");

void initMmeDevCtrlConsole(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGMmePlaybackIfRequestPlayback, textCGMmePlaybackIfRequestPlayback);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGMmePlaybackIfRequestPos, textCGMmePlaybackIfRequestPos);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGMmePlaybackIfRequestMetadata, textCGMmePlaybackIfRequestMetadata);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGMmePlaybackIfResponseMetadata, textCGMmePlaybackIfResponseMetadata);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGMmePlaybackIfUpdatePlayback, textCGMmePlaybackIfUpdatePlayback);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGMmePlaybackIfUpdatePos, textCGMmePlaybackIfUpdatePos);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGMmePlaybackIfUpdatePreview, textCGMmePlaybackIfUpdatePreview);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGMmePlaybackIfNotifyError, textCGMmePlaybackIfNotifyError);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGMmePlaybackIfNotifyEvent, textCGMmePlaybackIfNotifyEvent);
    if (int now = priority == 0xffff && initialize == 1)
        constructConsoleSource(&consoleSource);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMmeDevCtrlPlaybackSetPlayMode, handleMmeDevCtrlPlaybackSetPlayMode, nameMmeDevCtrlPlaybackSetPlayMode, helpMmeDevCtrlPlaybackSetPlayMode);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackSetPlayModeMode, &requestInfoMmeDevCtrlPlaybackSetPlayMode, textMode, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoPlay, handlePlay, namePlay, helpPlay);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoPause, handlePause, namePause, helpPause);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoStop, handleStop, nameStop, helpStop);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMmeDevCtrlPlaybackSeek, handleMmeDevCtrlPlaybackSeek, nameMmeDevCtrlPlaybackSeek, helpMmeDevCtrlPlaybackSeek);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackSeekSpeed, &requestInfoMmeDevCtrlPlaybackSeek, textSpeed, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMmeDevCtrlPlaybackSkip, handleMmeDevCtrlPlaybackSkip, nameMmeDevCtrlPlaybackSkip, helpMmeDevCtrlPlaybackSkip);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackSkipDirection, &requestInfoMmeDevCtrlPlaybackSkip, textDirection, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackSkipForce, &requestInfoMmeDevCtrlPlaybackSkip, textForce, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMmeDevCtrlPlaybackSetPlayPos, handleMmeDevCtrlPlaybackSetPlayPos, nameMmeDevCtrlPlaybackSetPlayPos, helpMmeDevCtrlPlaybackSetPlayPos);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackSetPlayPosFileID, &requestInfoMmeDevCtrlPlaybackSetPlayPos, textFileID, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackSetPlayPosTimePos, &requestInfoMmeDevCtrlPlaybackSetPlayPos, textTimePos, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackSetPlayPosSetTime, &requestInfoMmeDevCtrlPlaybackSetPlayPos, textSetTime, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMmeDevCtrlPlaybackSetTrackPos, handleMmeDevCtrlPlaybackSetTrackPos, nameMmeDevCtrlPlaybackSetTrackPos, helpMmeDevCtrlPlaybackSetPlayPos);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackSetTrackPosTrackPos, &requestInfoMmeDevCtrlPlaybackSetTrackPos, textTrackPos, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackSetTrackPosTimePos, &requestInfoMmeDevCtrlPlaybackSetTrackPos, textTimePos, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackSetTrackPosSetTime, &requestInfoMmeDevCtrlPlaybackSetTrackPos, textSetTime, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMmeDevCtrlPlaybackSetFilePos, handleMmeDevCtrlPlaybackSetFilePos, nameMmeDevCtrlPlaybackSetFilePos, helpMmeDevCtrlPlaybackSetPlayPos);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackSetFilePosMSID, &requestInfoMmeDevCtrlPlaybackSetFilePos, textMSID, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackSetFilePosPath, &requestInfoMmeDevCtrlPlaybackSetFilePos, textPath, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackSetFilePosTimePos, &requestInfoMmeDevCtrlPlaybackSetFilePos, textTimePos, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackSetFilePosSetTime, &requestInfoMmeDevCtrlPlaybackSetFilePos, textSetTime, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMmeDevCtrlPlaybackSetAutoPlay, handleMmeDevCtrlPlaybackSetAutoPlay, nameMmeDevCtrlPlaybackSetAutoPlay, helpMmeDevCtrlPlaybackSetAutoPlay);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackSetAutoPlayAutoPlay, &requestInfoMmeDevCtrlPlaybackSetAutoPlay, textAutoPlay, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMmeDevCtrlPlaybackContinue, handleMmeDevCtrlPlaybackContinue, nameMmeDevCtrlPlaybackContinue, helpMmeDevCtrlPlaybackContinue);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMmeDevCtrlPlaybackCreateTrkSession, handleMmeDevCtrlPlaybackCreateTrkSession, nameMmeDevCtrlPlaybackCreateTrkSession, helpMmeDevCtrlPlaybackCreateTrkSession);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackCreateTrkSessionSQLStatement, &requestInfoMmeDevCtrlPlaybackCreateTrkSession, textSQLStatement, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMmeDevCtrlPlaybackSaveTrkSession, handleMmeDevCtrlPlaybackSaveTrkSession, nameMmeDevCtrlPlaybackSaveTrkSession, helpMmeDevCtrlPlaybackSaveTrkSession);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMmeDevCtrlPlaybackRestoreTrkSession, handleMmeDevCtrlPlaybackRestoreTrkSession, nameMmeDevCtrlPlaybackRestoreTrkSession, helpMmeDevCtrlPlaybackRestoreTrkSession);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackRestoreTrkSessionTrackSessionId, &requestInfoMmeDevCtrlPlaybackRestoreTrkSession, textTrackSessionId, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMmeDevCtrlPlaybackResumeMediastore, handleMmeDevCtrlPlaybackResumeMediastore, nameMmeDevCtrlPlaybackResumeMediastore, helpMmeDevCtrlPlaybackResumeMediastore);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackResumeMediastoreMsId, &requestInfoMmeDevCtrlPlaybackResumeMediastore, textMsId, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMmeDevCtrlPlaybackCreateBookmark, handleMmeDevCtrlPlaybackCreateBookmark, nameMmeDevCtrlPlaybackCreateBookmark, helpMmeDevCtrlPlaybackCreateBookmark);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackCreateBookmarkName, &requestInfoMmeDevCtrlPlaybackCreateBookmark, textName, 2);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMmeDevCtrlPlaybackResumeBookmark, handleMmeDevCtrlPlaybackResumeBookmark, nameMmeDevCtrlPlaybackResumeBookmark, helpMmeDevCtrlPlaybackResumeBookmark);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackResumeBookmarkBookmarkId, &requestInfoMmeDevCtrlPlaybackResumeBookmark, textBookmarkId, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMmeDevCtrlPlaybackExecCmd, handleMmeDevCtrlPlaybackExecCmd, nameMmeDevCtrlPlaybackExecCmd, helpMmeDevCtrlPlaybackExecCmd);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackExecCmdCmd, &requestInfoMmeDevCtrlPlaybackExecCmd, textCmd, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMmeDevCtrlPlaybackSetPlayOrder, handleMmeDevCtrlPlaybackSetPlayOrder, nameMmeDevCtrlPlaybackSetPlayOrder, helpMmeDevCtrlPlaybackSetPlayOrder);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackSetPlayOrderMode, &requestInfoMmeDevCtrlPlaybackSetPlayOrder, textMode, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMmeDevCtrlPlaybackSetRepeatMode, handleMmeDevCtrlPlaybackSetRepeatMode, nameMmeDevCtrlPlaybackSetRepeatMode, helpMmeDevCtrlPlaybackSetRepeatMode);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackSetRepeatModeMode, &requestInfoMmeDevCtrlPlaybackSetRepeatMode, textMode, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoUpdateTracksessionView, handleUpdateTracksessionView, nameUpdateTracksessionView, helpUpdateTracksessionView);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMmeDevCtrlPlaybackGetTracksessionData, handleMmeDevCtrlPlaybackGetTracksessionData, nameMmeDevCtrlPlaybackGetTracksessionData, helpMmeDevCtrlPlaybackGetTracksessionData);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackGetTracksessionDataStart, &requestInfoMmeDevCtrlPlaybackGetTracksessionData, textStart, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackGetTracksessionDataLength, &requestInfoMmeDevCtrlPlaybackGetTracksessionData, textLength, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMmeDevCtrlPlaybackGetMetadata, handleMmeDevCtrlPlaybackGetMetadata, nameMmeDevCtrlPlaybackGetMetadata, helpMmeDevCtrlPlaybackGetMetadata);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackGetMetadataStart, &requestInfoMmeDevCtrlPlaybackGetMetadata, textStart, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackGetMetadataLength, &requestInfoMmeDevCtrlPlaybackGetMetadata, textLength, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackGetMetadataMetadata, &requestInfoMmeDevCtrlPlaybackGetMetadata, textMetadata, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMmeDevCtrlPlaybackEnableBlockTrace, handleMmeDevCtrlPlaybackEnableBlockTrace, nameMmeDevCtrlPlaybackEnableBlockTrace, helpMmeDevCtrlPlaybackEnableBlockTrace);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMmeDevCtrlPlaybackEnableBlockTraceEnable, &requestInfoMmeDevCtrlPlaybackEnableBlockTrace, textEnable, 1);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackEnableBlockTraceEnable);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMmeDevCtrlPlaybackEnableBlockTrace);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackGetMetadataMetadata);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackGetMetadataLength);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackGetMetadataStart);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMmeDevCtrlPlaybackGetMetadata);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackGetTracksessionDataLength);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackGetTracksessionDataStart);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMmeDevCtrlPlaybackGetTracksessionData);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoUpdateTracksessionView);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackSetRepeatModeMode);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMmeDevCtrlPlaybackSetRepeatMode);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackSetPlayOrderMode);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMmeDevCtrlPlaybackSetPlayOrder);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackExecCmdCmd);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMmeDevCtrlPlaybackExecCmd);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackResumeBookmarkBookmarkId);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMmeDevCtrlPlaybackResumeBookmark);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackCreateBookmarkName);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMmeDevCtrlPlaybackCreateBookmark);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackResumeMediastoreMsId);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMmeDevCtrlPlaybackResumeMediastore);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackRestoreTrkSessionTrackSessionId);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMmeDevCtrlPlaybackRestoreTrkSession);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMmeDevCtrlPlaybackSaveTrkSession);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackCreateTrkSessionSQLStatement);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMmeDevCtrlPlaybackCreateTrkSession);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMmeDevCtrlPlaybackContinue);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackSetAutoPlayAutoPlay);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMmeDevCtrlPlaybackSetAutoPlay);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackSetFilePosSetTime);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackSetFilePosTimePos);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackSetFilePosPath);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackSetFilePosMSID);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMmeDevCtrlPlaybackSetFilePos);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackSetTrackPosSetTime);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackSetTrackPosTimePos);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackSetTrackPosTrackPos);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMmeDevCtrlPlaybackSetTrackPos);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackSetPlayPosSetTime);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackSetPlayPosTimePos);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackSetPlayPosFileID);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMmeDevCtrlPlaybackSetPlayPos);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackSkipForce);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackSkipDirection);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMmeDevCtrlPlaybackSkip);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackSeekSpeed);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMmeDevCtrlPlaybackSeek);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoStop);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoPause);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoPlay);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMmeDevCtrlPlaybackSetPlayModeMode);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMmeDevCtrlPlaybackSetPlayMode);
    if (int now = priority == 0xffff && initialize == 0)
        destroyConsoleSource(&consoleSource);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGMmePlaybackIfNotifyEvent);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGMmePlaybackIfNotifyError);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGMmePlaybackIfUpdatePreview);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGMmePlaybackIfUpdatePos);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGMmePlaybackIfUpdatePlayback);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGMmePlaybackIfResponseMetadata);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGMmePlaybackIfRequestMetadata);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGMmePlaybackIfRequestPos);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGMmePlaybackIfRequestPlayback);
}
