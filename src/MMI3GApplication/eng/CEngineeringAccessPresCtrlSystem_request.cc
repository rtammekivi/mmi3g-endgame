/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c strcat=0x0804a8ec strcpy=0x08048cd0 strstr=0x0804ae2c fprintf=0x0804a7f0 */
#include "CEngineeringAccessPresCtrlSystem.h"

extern const CHBTraceInfo traceLsdConstellation __asm__("d_09d04ab4");
extern const CHBTraceInfo traceRequestWriteInt __asm__("d_09d04b38");
extern const CHBTraceInfo traceRequestWriteString __asm__("d_09d04b14");
extern const char sLs[] __asm__("s_096e079c");
extern const char sLsd[] __asm__("s_096e07a0");
extern const char sRt[] __asm__("s_096e07a8");
extern const char sELsdConstellationThereIsNoLsdFolder[] __asm__("s_096e07ac");
extern const char sNextLine[] __asm__("s_096e0800");
extern const char sLsdSh[] __asm__("s_096e0810");
extern const char sLsdNotraceSh[] __asm__("s_096e0818");
extern const char sLsdTraceSh[] __asm__("s_096e0828");
extern const char sRequestWriteIntKeyValue[] __asm__("s_096e0eec");
extern const char sSystemToneSlider[] __asm__("s_096e0f34");
extern const char sPlaySystemToneChoice[] __asm__("s_096e088c");
extern const char sDtcCollector[] __asm__("s_096e02a8");
extern const char sMSplashScreenProxyPtrRequestCheckSetSplashscreen[] __asm__("s_096e0e68");
extern const char sLsdLsdSh[] __asm__("s_096e0f4c");
extern const char sLsdLsdNotraceSh[] __asm__("s_096e0f58");
extern const char sRequestWriteIntCouldNotBeReanmedTo[] __asm__("s_096e0f6c");
extern const char sLsdLsdTraceSh[] __asm__("s_096e0fc4");
extern const char sRequestWriteStringKey[] __asm__("s_096e0cbc");
extern const char sActivateTheftProtection[] __asm__("s_096e0cfc");
extern const char sDeactivateTheftProtection[] __asm__("s_096e0d18");
extern const char sActivateMultipleCoreDump[] __asm__("s_096e0d34");
extern const char sWt[] __asm__("s_096e0d50");
extern const char sTheFileCouldBeOpened[] __asm__("s_096e0d54");
extern const char sRequestWriteStringTheFileCouldNotBeOpened[] __asm__("s_096e0d70");
extern const char sDeactivateMultipleCoreDump[] __asm__("s_096e0dd8");
extern const char sResetTimerValues[] __asm__("s_096e0df8");
extern const char sResetTimerTest[] __asm__("s_096e0e0c");
extern const char sEraseIfsEmg[] __asm__("s_096e0e20");
extern const char sUsrBinFlashctlPDevFs0E[] __asm__("s_096e0e30");
extern const char sRequestWriteStringInvalidKey[] __asm__("s_096e0ea0");

struct FILE;
extern "C" char *strcpy(char *to, const char *from) __asm__("FUN_08048cd0");
extern "C" char *strcat(char *to, const char *from) __asm__("FUN_0804a8ec");
extern "C" char *strstr(const char *text, const char *part) __asm__("FUN_0804ae2c");
extern "C" int rename(const char *from, const char *to) __asm__("FUN_0804a534");
extern "C" int system(const char *command) __asm__("FUN_085d08d4");
FILE *openPipe(const char *command, const char *mode) __asm__("FUN_093cac20");
char *readLine(char *line, int size, FILE *file) __asm__("FUN_080497a4");
int atEnd(FILE *file) __asm__("FUN_08049be8");
extern "C" FILE *fopen(const char *path, const char *mode) __asm__("FUN_0804b778");
extern "C" int fclose(FILE *file) __asm__("FUN_0804b98c");
extern "C" int fprintf(FILE *file, const char *format, ...) __asm__("FUN_0804a7f0");
void reboot() __asm__("FUN_085ffa64");

extern const EngKey writeIntSplashscreenId __asm__("d_096e0fd8");
extern const EngKey writeStringSplashscreenId __asm__("d_096e0ee4");
extern const char *singleCoreDump __asm__("d_09a503e8");
extern const char *multipleCoreDump __asm__("d_09a503ec");
extern const char *coreDumpHeader __asm__("d_09a503f0");
extern const char *coreDumpFile __asm__("d_09a503f4");

int CEngineeringAccessPresCtrlSystem::lsdConstellation()
{
    CHBTrace trace(&traceLsdConstellation);
    char command[256];
    strcpy(command, sLs);
    strcat(command, sLsd);
    FILE *files = openPipe(command, sRt);
    if (files == 0) {
        trace.warning(sELsdConstellationThereIsNoLsdFolder);
        return 0;
    }
    int lsd = 0;
    int noTrace = 0;
    int withTrace = 0;
    char line[256];
    while (!atEnd(files)) {
        if (readLine(line, sizeof(line), files)) {
            trace.info(sNextLine, line);
            if (strstr(line, sLsdSh))
                lsd = 1;
            if (strstr(line, sLsdNotraceSh))
                noTrace = 1;
            if (strstr(line, sLsdTraceSh))
                withTrace = 1;
            if (lsd) {
                if (noTrace)
                    break;
                if (withTrace)
                    break;
            }
        }
    }
    if (lsd) {
        if (!noTrace) {
            if (withTrace)
                return 1;
        } else {
            return 2;
        }
    }
    return 0;
}

static inline int toTriggerMode(int value)
{
    switch (value) {
    case 1:
        return 0;
    case 0:
        return 1;
    default:
        return 0;
    }
}

static inline int toMMIState(int value)
{
    switch (value) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    case 7:
        return 7;
    case 8:
        return 8;
    case 9:
        return 9;
    case 10:
        return 10;
    default:
        return 0;
    }
}

void CEngineeringAccessPresCtrlSystem::requestWriteInt(const EngKey &key, const int &value)
{
    CHBTrace trace(&traceRequestWriteInt);
    trace.info(sRequestWriteIntKeyValue, key, value);
    m_status = ENG_TRANSACTION_FAILED;
    switch (key) {
    case 0x50035:
        trace.info(sSystemToneSlider, value);
        m_268 = value;
        mSPHWavePlayerProxyPtr->requestSetVolume(m_268);
        m_status = ENG_OK;
        break;
    case 0x50036:
        trace.info(sPlaySystemToneChoice, value);
        if (value == 0)
            m_272 = 0;
        else
            m_272 = 1;
        m_status = ENG_OK;
        break;
    case 0x50005:
        mSGOnOffProxyPtr->requestSetMMIState(toMMIState(value));
        return;
    case 0x50002: {
        int on;
        switch (value) {
        case 0:
            on = 0;
            break;
        case 1:
            on = 1;
            break;
        default:
            on = 0;
            break;
        }
        mSPHOnOffProxyPtr->requestSetPersistent(on);
        m_284 = value;
        m_status = ENG_OK;
        break;
    }
    case 0x50003:
        break;
    case 0x50023:
        CSPHDtcCollectorProxy::reset(sDtcCollector);
        m_status = ENG_OK;
        break;
    case 0x50024:
        mSPHSelfDiagnosisTriggerProxyPtr->requestSetTuner(toTriggerMode(value));
        m_status = ENG_OK;
        break;
    case 0x50025:
        mSPHSelfDiagnosisTriggerProxyPtr->requestSetTelephony(toTriggerMode(value));
        m_status = ENG_OK;
        break;
    case 0x50026:
        mSGOnOffProxyPtr->requestReset();
        return;
    case 0x50027:
        mSGOnOffProxyPtr->requestDownload();
        return;
    case 0x5002d:
        m_280 = 1;
        mSPSwdlDevCtrlProxyPtr->requestDownload(this, value);
        return;
    case 0x5003e:
        trace.info(sMSplashScreenProxyPtrRequestCheckSetSplashscreen);
        m_event = ((EngKey)(int)mSPHSplashscreenCtrlProxyPtr << 32) + writeIntSplashscreenId;
        m_request.key = key;
        m_request.type = ENG_WRITE_INT;
        m_pending.insert(m_event, m_request);
        mSPHSplashscreenCtrlProxyPtr->requestCheckSetSplashscreen();
        return;
    case 0x50040: {
        int failed = 0;
        int constellation = lsdConstellation();
        if (constellation == 1) {
            if (value == 1) {
                if (rename(sLsdLsdSh, sLsdLsdNotraceSh)) {
                    trace.warning(sRequestWriteIntCouldNotBeReanmedTo, sLsdLsdSh, sLsdLsdNotraceSh);
                    failed = 1;
                }
                if (rename(sLsdLsdTraceSh, sLsdLsdSh)) {
                    trace.warning(sRequestWriteIntCouldNotBeReanmedTo, sLsdLsdTraceSh, sLsdLsdSh);
                    failed = 1;
                }
            }
        } else if (constellation == 2) {
            if (value == 0) {
                if (rename(sLsdLsdSh, sLsdLsdTraceSh)) {
                    trace.warning(sRequestWriteIntCouldNotBeReanmedTo, sLsdLsdSh, sLsdLsdTraceSh);
                    failed = 1;
                }
                if (rename(sLsdLsdNotraceSh, sLsdLsdSh)) {
                    trace.warning(sRequestWriteIntCouldNotBeReanmedTo, sLsdLsdNotraceSh, sLsdLsdSh);
                    failed = 1;
                }
            }
        }
        if (!failed)
            m_status = ENG_OK;
        break;
    }
    default:
        m_status = ENG_INVALID_KEY;
        break;
    }
    m_listener->responseWriteInt(1, key, m_status);
}

void CEngineeringAccessPresCtrlSystem::requestWriteString(const EngKey &key, const CHBString &value)
{
    CHBTrace trace(&traceRequestWriteString);
    trace.info(sRequestWriteStringKey, key);
    switch (key) {
    case 0x50033:
        trace.info(sActivateTheftProtection);
        mSPHAMEngineeringProxyPtr->requestSetTheftProtection(1);
        m_listener->responseWriteString(1, key, ENG_OK);
        break;
    case 0x50034:
        trace.info(sDeactivateTheftProtection);
        mSPHAMEngineeringProxyPtr->requestSetTheftProtection(0);
        m_listener->responseWriteString(1, key, ENG_OK);
        break;
    case 0x5003c: {
        trace.info(sActivateMultipleCoreDump);
        FILE *file = fopen(coreDumpFile, sWt);
        if (file) {
            trace.info(sTheFileCouldBeOpened);
            fprintf(file, coreDumpHeader);
            fprintf(file, multipleCoreDump);
            fclose(file);
            m_listener->responseWriteString(1, key, ENG_OK);
        } else {
            trace.warning(sRequestWriteStringTheFileCouldNotBeOpened, coreDumpFile);
            m_listener->responseWriteString(1, key, 6);
        }
        break;
    }
    case 0x5003d: {
        trace.info(sDeactivateMultipleCoreDump);
        FILE *file = fopen(coreDumpFile, sWt);
        if (file) {
            trace.info(sTheFileCouldBeOpened);
            fprintf(file, coreDumpHeader);
            fprintf(file, singleCoreDump);
            fclose(file);
            m_listener->responseWriteString(1, key, ENG_OK);
        } else {
            trace.warning(sRequestWriteStringTheFileCouldNotBeOpened, coreDumpFile);
            m_listener->responseWriteString(1, key, 6);
        }
        break;
    }
    case 0x50037:
        trace.info(sResetTimerValues);
        mSPHOnOffProxyPtr->requestResetTimer(0);
        m_listener->responseWriteString(1, key, ENG_OK);
        break;
    case 0x50041:
        trace.info(sResetTimerTest);
        mSPHOnOffProxyPtr->requestResetTimer(1);
        m_listener->responseWriteString(1, key, ENG_OK);
        break;
    case 0x5003a:
        trace.info(sEraseIfsEmg);
        system(sUsrBinFlashctlPDevFs0E);
        reboot();
        return;
    case 0x5003e:
        trace.info(sMSplashScreenProxyPtrRequestCheckSetSplashscreen);
        m_event = ((EngKey)(int)mSPHSplashscreenCtrlProxyPtr << 32) + writeStringSplashscreenId;
        m_request.key = key;
        m_request.type = ENG_WRITE_STRING;
        m_pending.insert(m_event, m_request);
        mSPHSplashscreenCtrlProxyPtr->requestCheckSetSplashscreen();
        return;
    default:
        trace.info(sRequestWriteStringInvalidKey);
        m_listener->responseWriteString(1, key, ENG_INVALID_KEY);
        break;
    }
}
