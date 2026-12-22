/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBJobGPSBase.h"
#include "CHBSWDLDebugLog.h"
#include "CHBTrace.h"

extern "C" char *hbStrncpy(char *destination, const char *source, unsigned size) __asm__("FUN_0804b1ac");
extern "C" unsigned hbStrlen(const char *text) __asm__("FUN_0804cc08");

extern char updateFile[100] __asm__("d_09d77ad4");
extern unsigned char zeroProgressCount __asm__("d_09a5c8e0");
extern int secondTry __asm__("d_09a5c8e4");
extern const CHBTraceInfo traceScanProgress __asm__("d_09d77b44");
extern const CHBTraceInfo traceInterpreter __asm__("d_09d77b50");
extern const CHBTraceInfo traceSendData __asm__("d_09d77b5c");
extern const char msgDevctlOk[] __asm__("s_0994a44c");
extern const char msgDevctlFailed[] __asm__("s_0994a4a0");
extern const char msgScanProgress[] __asm__("s_0994a4f8");
extern const char msgFinished[] __asm__("s_0994a580");
extern const char msgSecondTry[] __asm__("s_0994a5b4");
extern const char msgSecondTryFailed[] __asm__("s_0994a600");
extern const char textFirst[] __asm__("s_0994a658");
extern const char textSecond[] __asm__("s_0994a65c");
extern const char msgUpdateFailed[] __asm__("s_0994a660");
extern const char msgStillZero[] __asm__("s_0994a6a4");
extern const char msgNotActive[] __asm__("s_0994a6e0");
extern const char msgUnknownState[] __asm__("s_0994a71c");
extern const char msgIllegalLength[] __asm__("s_0994a754");
extern const char msgError[] __asm__("s_0994a7ac");
extern const char msgPercentage[] __asm__("s_0994a7d4");

enum { ErrorDriver = 0x2000, ErrorNoProgress = 0x2020, ErrorUpdate = 0x2202 };

int CHBJobGPSUpdate::sendData(const CHBString &data)
{
    CHBTrace trace(&traceSendData);
    int info;
    int command = m_driver->controlCode(CGSwdlIODeviceQNX::ControlStart);
    hbStrncpy(updateFile, data.c_str(), 100);
    updateFile[99] = 0;
    int size = hbStrlen(updateFile) + 1;
    int result = m_driver->devctl(command, updateFile, size, &info, 2000);
    if (result == 1) {
        trace.info(msgDevctlOk, command, updateFile, size, info);
        swdlDebugLog(msgDevctlOk, command, updateFile, size, info);
        m_updateState = Running;
    } else {
        trace.info(msgDevctlFailed, command, updateFile, size, info);
        swdlDebugLog(msgDevctlFailed, command, updateFile, size, info);
        m_updateError = ErrorDriver;
        m_updateState = Failed;
    }
    return m_updateError;
}

int CHBJobGPSUpdate::scanProgress(unsigned *progress)
{
    CHBTrace trace(&traceScanProgress);
    switch (m_updateState) {
    case Running:
        m_updateState = Active;
        *progress = 0;
        break;
    case Finished:
        *progress = 100;
        break;
    case Failed:
        if (!m_updateError)
            m_updateError = ErrorDriver;
        *progress = 100;
        break;
    case Active:
        hbSleep(50);
        m_updateError = interpreter(progress);
        break;
    default:
        *progress = 0;
        break;
    }
    trace.info(msgScanProgress, *progress, m_updateError);
    swdlDebugLog(msgScanProgress, *progress, m_updateError);
    return m_updateError;
}

static inline int isFailed(int retried, int error)
{
    return retried == 1 || error;
}

static inline int isInProgress(int active, int state)
{
    return active == 1 || state == -1;
}

int CHBJobGPSUpdate::interpreter(unsigned *progress)
{
    CHBTrace trace(&traceInterpreter);
    int error = 0;
    char status[4];
    int count = getStatus(status, sizeof(status));
    int active = status[1] != 0;
    char state = status[3];
    unsigned percentage = status[2];
    if (count == 4) {
        if (percentage > 100)
            percentage = 100;
        if (state == 1) {
            percentage = 100;
            trace.info(msgFinished);
            swdlDebugLog(msgFinished);
            m_updateState = Finished;
        } else if (state == 0) {
            if (!secondTry) {
                CHBString file(updateFile);
                trace.info(msgSecondTry);
                swdlDebugLog(msgSecondTry);
                error = sendData(file);
                if (error) {
                    trace.info(msgSecondTryFailed);
                    swdlDebugLog(msgSecondTryFailed);
                }
            }
            if (isFailed(secondTry, error)) {
                m_updateState = Failed;
                if (!error)
                    error = ErrorUpdate;
                trace.info(msgUpdateFailed, status[3], !secondTry ? textFirst : textSecond);
                swdlDebugLog(msgUpdateFailed, status[3], !secondTry ? textFirst : textSecond);
            }
            secondTry = 1;
        } else if (isInProgress(active, state)) {
            if (!percentage) {
                zeroProgressCount++;
                if (zeroProgressCount == 40) {
                    zeroProgressCount = 0;
                    m_updateState = Failed;
                    error = ErrorNoProgress;
                    trace.info(msgStillZero);
                    swdlDebugLog(msgStillZero);
                }
            }
        } else if (!active) {
            percentage = 0;
            m_updateState = Idle;
            trace.info(msgNotActive);
            swdlDebugLog(msgNotActive);
        } else {
            m_updateState = Failed;
            error = ErrorDriver;
            trace.info(msgUnknownState);
            swdlDebugLog(msgUnknownState);
        }
    } else {
        m_updateState = Failed;
        error = ErrorDriver;
        trace.info(msgIllegalLength);
        swdlDebugLog(msgIllegalLength);
    }
    if (m_updateState == Failed) {
        if (!error)
            error = ErrorDriver;
        percentage = 100;
        trace.info(msgError);
        swdlDebugLog(msgError);
    }
    *progress = percentage;
    trace.info(msgPercentage, *progress, error);
    swdlDebugLog(msgPercentage, *progress, error);
    return error;
}
