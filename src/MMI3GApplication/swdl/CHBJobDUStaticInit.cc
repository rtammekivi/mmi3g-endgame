/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"
#include "CHBTrace.h"

inline void *operator new(unsigned, void *place) throw()
{
    return place;
}

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void destroyString(CHBString *string) __asm__("FUN_08077774");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceInit __asm__("d_09d77a40");
extern const char textInit[] __asm__("s_09949210");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09d77a34");
extern const char textProcessEvent[] __asm__("s_0994923c");
extern const CHBTraceInfo traceProcessIPCMessage __asm__("d_09d77a28");
extern const char textProcessIPCMessage[] __asm__("s_09949270");
extern const CHBTraceInfo traceSendKWPString __asm__("d_09d77a1c");
extern const char textSendKWPString[] __asm__("s_099492ac");
extern const CHBTraceInfo traceDiagParser __asm__("d_09d77a10");
extern const char textDiagParser[] __asm__("s_099492e4");
extern const CHBTraceInfo traceWriteData __asm__("d_09d77a04");
extern const char textWriteData[] __asm__("s_09949318");
extern const CHBTraceInfo traceSendStartProgrammingSession __asm__("d_09d779f8");
extern const char textSendStartProgrammingSession[] __asm__("s_0994934c");
extern const CHBTraceInfo traceSendReadDownloadStatus __asm__("d_09d779ec");
extern const char textSendReadDownloadStatus[] __asm__("s_09949390");
extern const CHBTraceInfo traceSendRequestOurDCXId __asm__("d_09d779e0");
extern const char textSendRequestOurDCXId[] __asm__("s_099493d0");
extern const CHBTraceInfo traceSendRequestOurHWZGS __asm__("d_09d779d4");
extern const char textSendRequestOurHWZGS[] __asm__("s_0994940c");
extern const CHBTraceInfo traceSendRequestOurDeviceName __asm__("d_09d779c8");
extern const char textSendRequestOurDeviceName[] __asm__("s_09949448");
extern const CHBTraceInfo traceSendRequestDownload __asm__("d_09d779bc");
extern const char textSendRequestDownload[] __asm__("s_09949488");
extern const CHBTraceInfo traceStartErase __asm__("d_09d779b0");
extern const char textStartErase[] __asm__("s_099494c4");
extern const CHBTraceInfo traceSendTransferData __asm__("d_09d779a4");
extern const char textSendTransferData[] __asm__("s_099494f8");
extern const CHBTraceInfo traceSendTransferExit __asm__("d_09d77998");
extern const char textSendTransferExit[] __asm__("s_09949530");
extern const CHBTraceInfo traceSendECUReset __asm__("d_09d7798c");
extern const char textSendECUReset[] __asm__("s_09949568");
extern const CHBTraceInfo traceSendActivateModule __asm__("d_09d77980");
extern const char textSendActivateModule[] __asm__("s_0994959c");
extern const CHBTraceInfo traceSendWriteDownloadStatus __asm__("d_09d77974");
extern const char textSendWriteDownloadStatus[] __asm__("s_099495d8");
extern const CHBTraceInfo traceSendWriteFingerprint __asm__("d_09d77968");
extern const char textSendWriteFingerprint[] __asm__("s_09949618");
extern const CHBTraceInfo traceReadyForCD __asm__("d_09d7795c");
extern const char textReadyForCD[] __asm__("s_09949654");
extern const CHBTraceInfo traceSendResponseToCheckRoutine __asm__("d_09d77950");
extern const char textSendResponseToCheckRoutine[] __asm__("s_09949688");
extern const CHBTraceInfo traceSendResponseToActivateNewModule __asm__("d_09d77944");
extern const char textSendResponseToActivateNewModule[] __asm__("s_099496cc");
extern const CHBTraceInfo traceSendResponseToWriteFingerprint __asm__("d_09d77938");
extern const char textSendResponseToWriteFingerprint[] __asm__("s_09949714");
extern const CHBTraceInfo traceSendResponseToInitDownloadFromDisc __asm__("d_09d7792c");
extern const char textSendResponseToInitDownloadFromDisc[] __asm__("s_0994975c");
extern const CHBTraceInfo traceSendResponseToGetDiscInfo __asm__("d_09d77920");
extern const char textSendResponseToGetDiscInfo[] __asm__("s_099497a8");
extern const CHBTraceInfo traceCleanup __asm__("d_09d77914");
extern const char textCleanup[] __asm__("s_099497ec");
extern const CHBTraceInfo traceSendResponseToCheckPartNumber __asm__("d_09d77908");
extern const char textSendResponseToCheckPartNumber[] __asm__("s_0994981c");
extern const CHBTraceInfo traceStartIOCPreprocess __asm__("d_09d778fc");
extern const char textStartIOCPreprocess[] __asm__("s_09949864");
extern const CHBTraceInfo traceStartIOCDownload __asm__("d_09d778f0");
extern const char textStartIOCDownload[] __asm__("s_099498a0");
extern const CHBTraceInfo traceNotifySWDLPreprocessingIOCFinished __asm__("d_09d778e4");
extern const char textNotifySWDLPreprocessingIOCFinished[] __asm__("s_099498d8");
extern const CHBTraceInfo traceGetIOCMemType __asm__("d_09d778d8");
extern const char textGetIOCMemType[] __asm__("s_09949924");
extern const CHBTraceInfo traceExecute __asm__("d_09d778cc");
extern const char textExecute[] __asm__("s_0994995c");
extern const CHBTraceInfo traceContinueJob __asm__("d_09d778c0");
extern const char textContinueJob[] __asm__("s_0994998c");
extern const CHBTraceInfo tracePauseJob __asm__("d_09d778b4");
extern const char textPauseJob[] __asm__("s_099499c0");
extern CHBString defaultString __asm__("d_09d778b0");

void staticInitHBJobDU(int initialize, int priority) __asm__("FUN_08f9fd60");

void staticInitHBJobDU(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceInit, textInit);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessEvent, textProcessEvent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessIPCMessage, textProcessIPCMessage);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendKWPString, textSendKWPString);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDiagParser, textDiagParser);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceWriteData, textWriteData);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendStartProgrammingSession, textSendStartProgrammingSession);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendReadDownloadStatus, textSendReadDownloadStatus);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendRequestOurDCXId, textSendRequestOurDCXId);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendRequestOurHWZGS, textSendRequestOurHWZGS);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendRequestOurDeviceName, textSendRequestOurDeviceName);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendRequestDownload, textSendRequestDownload);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceStartErase, textStartErase);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendTransferData, textSendTransferData);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendTransferExit, textSendTransferExit);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendECUReset, textSendECUReset);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendActivateModule, textSendActivateModule);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendWriteDownloadStatus, textSendWriteDownloadStatus);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendWriteFingerprint, textSendWriteFingerprint);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadyForCD, textReadyForCD);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendResponseToCheckRoutine, textSendResponseToCheckRoutine);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendResponseToActivateNewModule, textSendResponseToActivateNewModule);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendResponseToWriteFingerprint, textSendResponseToWriteFingerprint);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendResponseToInitDownloadFromDisc, textSendResponseToInitDownloadFromDisc);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendResponseToGetDiscInfo, textSendResponseToGetDiscInfo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCleanup, textCleanup);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendResponseToCheckPartNumber, textSendResponseToCheckPartNumber);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceStartIOCPreprocess, textStartIOCPreprocess);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceStartIOCDownload, textStartIOCDownload);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceNotifySWDLPreprocessingIOCFinished, textNotifySWDLPreprocessingIOCFinished);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetIOCMemType, textGetIOCMemType);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceExecute, textExecute);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceContinueJob, textContinueJob);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&tracePauseJob, textPauseJob);
    if (int now = priority == 0xffff && initialize == 1)
        new (&defaultString) CHBString;
    if (int now = priority == 0xffff && initialize == 0)
        destroyString(&defaultString);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&tracePauseJob);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceContinueJob);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceExecute);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetIOCMemType);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceNotifySWDLPreprocessingIOCFinished);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceStartIOCDownload);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceStartIOCPreprocess);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendResponseToCheckPartNumber);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCleanup);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendResponseToGetDiscInfo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendResponseToInitDownloadFromDisc);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendResponseToWriteFingerprint);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendResponseToActivateNewModule);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendResponseToCheckRoutine);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadyForCD);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendWriteFingerprint);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendWriteDownloadStatus);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendActivateModule);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendECUReset);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendTransferExit);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendTransferData);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceStartErase);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendRequestDownload);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendRequestOurDeviceName);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendRequestOurHWZGS);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendRequestOurDCXId);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendReadDownloadStatus);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendStartProgrammingSession);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceWriteData);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDiagParser);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendKWPString);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessIPCMessage);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessEvent);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceInit);
}
