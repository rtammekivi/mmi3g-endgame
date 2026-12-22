/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 _ZNK7CHBListIiEixEi=0x080a0610 */
#include "CSPHSwdlLoggingStubDebug.h"

extern const CHBTraceInfo traceLogging __asm__("d_09ce33fc");
extern const char sDeviceError[] __asm__("s_095acb90");
extern const char sUserAbortedThisDevice[] __asm__("s_095acba4");
extern const char sUserAbortedCompletly[] __asm__("s_095acbbc");
extern const char sUserAbortedAfterDeviceerror[] __asm__("s_095acbd4");
extern const char sUserRetriedAfterDeviceerror[] __asm__("s_095acbf0");
extern const char sBemHighlyCritical[] __asm__("s_095acc0c");
extern const char sBemMediumCritical[] __asm__("s_095acc20");
extern const char sDeviceNotInDlmode[] __asm__("s_095acc34");
extern const char sDeviceDead[] __asm__("s_095acc48");
extern const char sDeviceNotfiesTooLate[] __asm__("s_095acc54");
extern const char sDeviceIsAlive[] __asm__("s_095acc6c");
extern const char sDeviceAbortMaxTime[] __asm__("s_095acc7c");
extern const char sCdErrorRetry[] __asm__("s_095acc90");
extern const char sCdErrorCrcMissingRetry[] __asm__("s_095acca0");
extern const char sCdErrorInternalRetry[] __asm__("s_095accb8");
extern const char sCdErrorCrcFailedRetry[] __asm__("s_095accd0");
extern const char sCdErrorFsNoDataCdRetry[] __asm__("s_095acce8");
extern const char sCdErrorFsNoCdRetry[] __asm__("s_095acd00");
extern const char sCdErrorFsUnloadRetry[] __asm__("s_095acd14");
extern const char sCdErrorFsDriveErrorRetry[] __asm__("s_095acd2c");
extern const char sCdErrorFsNotReadableRetry[] __asm__("s_095acd48");
extern const char sCdErrorFsNoInfoRetry[] __asm__("s_095acd64");
extern const char sCdErrorFsInternalRetry[] __asm__("s_095acd7c");
extern const char sCdErrorFsFileNotFoundRetry[] __asm__("s_095acd94");
extern const char sCdErrorFsDirNotFoundRetry[] __asm__("s_095acdb0");
extern const char sCdErrorFsUnknownRetry[] __asm__("s_095acdcc");
extern const char sCdErrorAbort[] __asm__("s_095acde4");
extern const char sCdErrorCrcMissingAbort[] __asm__("s_095acdf4");
extern const char sCdErrorInternalAbort[] __asm__("s_095ace0c");
extern const char sCdErrorCrcFailedAbort[] __asm__("s_095ace24");
extern const char sCdErrorFsNoDataCdAbort[] __asm__("s_095ace3c");
extern const char sCdErrorFsNoCdAbort[] __asm__("s_095ace54");
extern const char sCdErrorFsUnloadAbort[] __asm__("s_095ace68");
extern const char sCdErrorFsDriveErrorAbort[] __asm__("s_095ace80");
extern const char sCdErrorFsNotReadableAbort[] __asm__("s_095ace9c");
extern const char sCdErrorFsNoInfoAbort[] __asm__("s_095aceb8");
extern const char sCdErrorFsInternalAbort[] __asm__("s_095aced0");
extern const char sCdErrorFsFileNotFoundAbort[] __asm__("s_095acee8");
extern const char sCdErrorFsDirNotFoundAbort[] __asm__("s_095acf04");
extern const char sCdErrorFsUnknownAbort[] __asm__("s_095acf20");
extern const char sCdErrorFsNoCdAutoRetry[] __asm__("s_095acf38");
extern const char sCdErrorFsFileNotFoundAutoretry[] __asm__("s_095acf50");
extern const char sErrorInitInflateRetry[] __asm__("s_095acf70");
extern const char sErrorInitInflateAbort[] __asm__("s_095acf88");
extern const char sErrorCdTimeoutReadingRetry[] __asm__("s_095acfa0");
extern const char sErrorCdTimeoutOpeninGretry[] __asm__("s_095acfbc");
extern const char sErrorCdTimeoutReadingAbort[] __asm__("s_095acfd8");
extern const char sErrorCdTimeoutOpeningAbort[] __asm__("s_095acff4");
extern const char sUnknown[] __asm__("s_095ad010");
extern const char sNoUpdate[] __asm__("s_095ad050");
extern const char sOK[] __asm__("s_095ad060");
extern const char sNOK[] __asm__("s_095ad064");
extern const char sNew[] __asm__("s_095ad068");
extern const char sOld[] __asm__("s_095ad06c");
extern const char sNotInitialised[] __asm__("s_095ad070");
extern const char sUnknownValueForSummary[] __asm__("s_095ad084");
extern const char sUnusualEventDetails[] __asm__("s_095ad020");
extern const char sUnusualEventsStart[] __asm__("s_095ad0a4");
extern const char sUnusualEvent[] __asm__("s_095ad0c4");
extern const char sUnusualEventsEnd[] __asm__("s_095ad0e8");
extern const char sGeneralInformation[] __asm__("s_095ad140");
extern const char sStd[] __asm__("s_095ad10c");
extern const char sUserDef[] __asm__("s_095ad110");
extern const char sRetry[] __asm__("s_095ad118");
extern const char sNoRetry[] __asm__("s_095ad120");
extern const char sEngineering[] __asm__("s_095ad12c");
extern const char sSeparator[] __asm__("s_095ad13c");
extern const char sResponseGetHistoryStart[] __asm__("s_095ad1c8");
extern const char sResponseGetHistory[] __asm__("s_095ad1e8");
extern const char sResponseGetHistoryEnd[] __asm__("s_095ad208");

CHBString CSPHSwdlLoggingStubDebug::eventToString(int event) const
{
    CHBString text;
    if (event < 256)
        text.format(sDeviceError, event);
    else if (event == 0x100)
        text = sUserAbortedThisDevice;
    else if (event == 0x101)
        text = sUserAbortedCompletly;
    else if (event == 0x102)
        text = sUserAbortedAfterDeviceerror;
    else if (event == 0x103)
        text = sUserRetriedAfterDeviceerror;
    else if (event == 0x110)
        text = sBemHighlyCritical;
    else if (event == 0x111)
        text = sBemMediumCritical;
    else if (event == 0x120)
        text = sDeviceNotInDlmode;
    else if (event == 0x121)
        text = sDeviceDead;
    else if (event == 0x122)
        text = sDeviceNotfiesTooLate;
    else if (event == 0x123)
        text = sDeviceIsAlive;
    else if (event == 0x126)
        text = sDeviceAbortMaxTime;
    else if (event == 0x130)
        text = sCdErrorRetry;
    else if (event == 0x131)
        text = sCdErrorCrcMissingRetry;
    else if (event == 0x132)
        text = sCdErrorInternalRetry;
    else if (event == 0x133)
        text = sCdErrorCrcFailedRetry;
    else if (event == 0x134)
        text = sCdErrorFsNoDataCdRetry;
    else if (event == 0x135)
        text = sCdErrorFsNoCdRetry;
    else if (event == 0x136)
        text = sCdErrorFsUnloadRetry;
    else if (event == 0x137)
        text = sCdErrorFsDriveErrorRetry;
    else if (event == 0x138)
        text = sCdErrorFsNotReadableRetry;
    else if (event == 0x139)
        text = sCdErrorFsNoInfoRetry;
    else if (event == 0x13a)
        text = sCdErrorFsInternalRetry;
    else if (event == 0x13b)
        text = sCdErrorFsFileNotFoundRetry;
    else if (event == 0x13c)
        text = sCdErrorFsDirNotFoundRetry;
    else if (event == 0x13d)
        text = sCdErrorFsUnknownRetry;
    else if (event == 0x13e)
        text = sCdErrorAbort;
    else if (event == 0x13f)
        text = sCdErrorCrcMissingAbort;
    else if (event == 0x140)
        text = sCdErrorInternalAbort;
    else if (event == 0x141)
        text = sCdErrorCrcFailedAbort;
    else if (event == 0x142)
        text = sCdErrorFsNoDataCdAbort;
    else if (event == 0x143)
        text = sCdErrorFsNoCdAbort;
    else if (event == 0x144)
        text = sCdErrorFsUnloadAbort;
    else if (event == 0x145)
        text = sCdErrorFsDriveErrorAbort;
    else if (event == 0x146)
        text = sCdErrorFsNotReadableAbort;
    else if (event == 0x147)
        text = sCdErrorFsNoInfoAbort;
    else if (event == 0x148)
        text = sCdErrorFsInternalAbort;
    else if (event == 0x149)
        text = sCdErrorFsFileNotFoundAbort;
    else if (event == 0x14a)
        text = sCdErrorFsDirNotFoundAbort;
    else if (event == 0x14b)
        text = sCdErrorFsUnknownAbort;
    else if (event == 0x14c)
        text = sCdErrorFsNoCdAutoRetry;
    else if (event == 0x14d)
        text = sCdErrorFsFileNotFoundAutoretry;
    else if (event == 0x14e)
        text = sErrorInitInflateRetry;
    else if (event == 0x14f)
        text = sErrorInitInflateAbort;
    else if (event == 0x150)
        text = sErrorCdTimeoutReadingRetry;
    else if (event == 0x151)
        text = sErrorCdTimeoutOpeninGretry;
    else if (event == 0x152)
        text = sErrorCdTimeoutReadingAbort;
    else if (event == 0x153)
        text = sErrorCdTimeoutOpeningAbort;
    else if (event == 0xffff)
        text.format(sUnknown, event);
    return text;
}

CHBString CSPHSwdlLoggingStubDebug::resultToString(int result) const
{
    CHBString text;
    if (result == 1)
        text = sNoUpdate;
    else if (result == 2)
        text = sOK;
    else if (result == 3)
        text = sNOK;
    else if (result == 4)
        text = sNew;
    else if (result == 5)
        text = sOld;
    else if (result == 0)
        text = sNotInitialised;
    else
        text.format(sUnknownValueForSummary, result);
    return text;
}

void CSPHSwdlLoggingStubDebug::responseGetUnusualEvent(const int &event, const CHBString &device,
                                                       const CHBString &file, const CHBString &time,
                                                       const char &retry, const int &count)
{
    CHBTrace trace(&traceLogging);
    if (trace.isEnabled(64))
        trace.debug(sUnusualEventDetails, device.c_str(), file.c_str(), eventToString(event).c_str(), time.c_str(), retry,
                    count);
    CSPHSwdlLoggingStub::responseGetUnusualEvent(event, device, file, time, retry, count);
}

void CSPHSwdlLoggingStubDebug::responseGetUnusualEvents(const CHBList<int> &events, const CHBList<CHBString> &times)
{
    CHBTrace trace(&traceLogging);
    trace.info(sUnusualEventsStart);
    for (int i = 0; i < events.m_count; i++) {
        if (trace.isEnabled(64))
            trace.debug(sUnusualEvent, times[i].c_str(), eventToString(events[i]).c_str());
    }
    trace.info(sUnusualEventsEnd);
    CSPHSwdlLoggingStub::responseGetUnusualEvents(events, times);
}

void CSPHSwdlLoggingStubDebug::responseGetGeneralInformation(const int &standard, const CHBString &region,
                                                             const CHBString &variant, const int &retry,
                                                             const CHBString &release, const unsigned &crc,
                                                             const CHBList<int> &signature, const int &engineering,
                                                             const unsigned short &stage, const CHBList<int> &key)
{
    CHBTrace trace(&traceLogging);
    if (trace.isEnabled(64))
        trace.debug(sGeneralInformation, release.c_str(), standard ? sStd : sUserDef, region.c_str(), variant.c_str(),
                    retry ? sRetry : sNoRetry, crc, item(signature, 0), item(signature, 1), item(signature, 2),
                    item(signature, 3), engineering ? sEngineering : sSeparator, stage, item(key, 0), item(key, 1),
                    item(key, 2), item(key, 3));
    CSPHSwdlLoggingStub::responseGetGeneralInformation(standard, region, variant, retry, release, crc, signature,
                                                       engineering, stage, key);
}

void CSPHSwdlLoggingStubDebug::responseGetHistory(const CHBList<CHBString> &devices, const CHBList<int> &results)
{
    CHBTrace trace(&traceLogging);
    trace.info(sResponseGetHistoryStart);
    for (int i = 0; i < devices.m_count; i++) {
        if (trace.isEnabled(64))
            trace.debug(sResponseGetHistory, devices[i].c_str(), resultToString(results[i]).c_str());
    }
    trace.info(sResponseGetHistoryEnd);
    CSPHSwdlLoggingStub::responseGetHistory(devices, results);
}
