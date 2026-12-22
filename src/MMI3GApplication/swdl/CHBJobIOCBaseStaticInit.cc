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

extern const CHBTraceInfo traceInit __asm__("d_09d77e54");
extern const char textInit[] __asm__("s_0994c33c");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09d77e48");
extern const char textProcessEvent[] __asm__("s_0994c370");
extern const CHBTraceInfo traceProcessIPCMessage __asm__("d_09d77e3c");
extern const char textProcessIPCMessage[] __asm__("s_0994c3ac");
extern const CHBTraceInfo traceSendKWPString __asm__("d_09d77e30");
extern const char textSendKWPString[] __asm__("s_0994c3ec");
extern const CHBTraceInfo traceDiagParser __asm__("d_09d77e24");
extern const char textDiagParser[] __asm__("s_0994c428");
extern const CHBTraceInfo traceWriteData __asm__("d_09d77e18");
extern const char textWriteData[] __asm__("s_0994c460");
extern const CHBTraceInfo traceSendStartProgrammingSession __asm__("d_09d77e0c");
extern const char textSendStartProgrammingSession[] __asm__("s_0994c498");
extern const CHBTraceInfo traceSendReadDownloadStatus __asm__("d_09d77e00");
extern const char textSendReadDownloadStatus[] __asm__("s_0994c4e0");
extern const CHBTraceInfo traceSendRequestOurDCXId __asm__("d_09d77df4");
extern const char textSendRequestOurDCXId[] __asm__("s_0994c524");
extern const CHBTraceInfo traceSendRequestOurHWZGS __asm__("d_09d77de8");
extern const char textSendRequestOurHWZGS[] __asm__("s_0994c564");
extern const CHBTraceInfo traceSendRequestOurDeviceName __asm__("d_09d77ddc");
extern const char textSendRequestOurDeviceName[] __asm__("s_0994c5a4");
extern const CHBTraceInfo traceSendRequestDownload __asm__("d_09d77dd0");
extern const char textSendRequestDownload[] __asm__("s_0994c5ec");
extern const CHBTraceInfo traceStartErase __asm__("d_09d77dc4");
extern const char textStartErase[] __asm__("s_0994c62c");
extern const CHBTraceInfo traceSendTransferData __asm__("d_09d77db8");
extern const char textSendTransferData[] __asm__("s_0994c664");
extern const CHBTraceInfo traceSendTransferExit __asm__("d_09d77dac");
extern const char textSendTransferExit[] __asm__("s_0994c6a4");
extern const CHBTraceInfo traceSendCheckCRC __asm__("d_09d77da0");
extern const char textSendCheckCRC[] __asm__("s_0994c6e4");
extern const CHBTraceInfo traceSendECUReset __asm__("d_09d77d94");
extern const char textSendECUReset[] __asm__("s_0994c720");
extern const CHBTraceInfo traceSendActivateModule __asm__("d_09d77d88");
extern const char textSendActivateModule[] __asm__("s_0994c75c");
extern const CHBTraceInfo traceSendWriteDownloadStatus __asm__("d_09d77d7c");
extern const char textSendWriteDownloadStatus[] __asm__("s_0994c79c");
extern const CHBTraceInfo traceSendWriteFingerprint __asm__("d_09d77d70");
extern const char textSendWriteFingerprint[] __asm__("s_0994c7e0");
extern const CHBTraceInfo traceReadyForCD __asm__("d_09d77d64");
extern const char textReadyForCD[] __asm__("s_0994c824");
extern const CHBTraceInfo traceSendResponseToCheckRoutine __asm__("d_09d77d58");
extern const char textSendResponseToCheckRoutine[] __asm__("s_0994c85c");
extern const CHBTraceInfo traceSendResponseToActivateNewModule __asm__("d_09d77d4c");
extern const char textSendResponseToActivateNewModule[] __asm__("s_0994c8a4");
extern const CHBTraceInfo traceSendResponseToWriteFingerprint __asm__("d_09d77d40");
extern const char textSendResponseToWriteFingerprint[] __asm__("s_0994c8f0");
extern const CHBTraceInfo traceSendResponseToInitDownloadFromDisc __asm__("d_09d77d34");
extern const char textSendResponseToInitDownloadFromDisc[] __asm__("s_0994c93c");
extern const CHBTraceInfo traceSendResponseToGetDiscInfo __asm__("d_09d77d28");
extern const char textSendResponseToGetDiscInfo[] __asm__("s_0994c98c");
extern const CHBTraceInfo traceCleanup __asm__("d_09d77d1c");
extern const char textCleanup[] __asm__("s_0994c9d4");
extern const CHBTraceInfo traceSendResponseToCheckPartNumber __asm__("d_09d77d10");
extern const char textSendResponseToCheckPartNumber[] __asm__("s_0994ca08");
extern const CHBTraceInfo traceStartIOCPreprocess __asm__("d_09d77d04");
extern const char textStartIOCPreprocess[] __asm__("s_0994ca54");
extern const CHBTraceInfo traceStartIOCDownload __asm__("d_09d77cf8");
extern const char textStartIOCDownload[] __asm__("s_0994ca94");
extern const CHBTraceInfo traceNotifySWDLPreprocessingIOCFinished __asm__("d_09d77cec");
extern const char textNotifySWDLPreprocessingIOCFinished[] __asm__("s_0994cad4");
extern const CHBTraceInfo traceGetIOCMemType __asm__("d_09d77ce0");
extern const char textGetIOCMemType[] __asm__("s_0994cb24");
extern CHBString defaultString __asm__("d_09d77cdc");

void staticInitHBJobIOCBase(int initialize, int priority) __asm__("FUN_08fa4b70");

void staticInitHBJobIOCBase(int initialize, int priority)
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
        traceInfoInit(&traceSendCheckCRC, textSendCheckCRC);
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
        new (&defaultString) CHBString;
    if (int now = priority == 0xffff && initialize == 0)
        destroyString(&defaultString);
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
        traceInfoFini(&traceSendCheckCRC);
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
