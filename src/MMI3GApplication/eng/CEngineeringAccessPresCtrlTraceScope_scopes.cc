/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN30CEngineeringAccessPresCtrlBaseC2EP26CEngineeringAccessListener=0x08953b10 fputc=0x0804c2f4 fscanf=0x0804976c strcat=0x0804a8ec strcpy=0x08048cd0 _ZTV36CEngineeringAccessPresCtrlTraceScope=0x096dc41c _ZN36CEngineeringAccessPresCtrlTraceScopeC1EP26CEngineeringAccessListener=0x0893ad90 */
#include "CEngineeringAccessPresCtrlTraceScope.h"

extern const CHBTraceInfo traceRequestWriteString __asm__("d_09d04918");
extern const char sRt[] __asm__("s_096dc4dc");
extern const char sWt[] __asm__("s_096dc4e0");
extern const char sFormat[] __asm__("s_096dc4e4");
extern const char sDefaultScope[] __asm__("s_096dc798");
extern const char sAudioManagementScopes[] __asm__("s_096dc7a8");
extern const char sDataDisplayScopes[] __asm__("s_096dc7c0");
extern const char sOnOffScopes[] __asm__("s_096dc7d4");
extern const char sTVScopes[] __asm__("s_096dc7e0");
extern const char sSWDLScopes[] __asm__("s_096dc7ec");
extern const char sAdbScopes[] __asm__("s_096dc7f8");
extern const char sTelephonyScopes[] __asm__("s_096dc804");
extern const char sSDSScopes[] __asm__("s_096dc814");
extern const char sSPHNavigation[] __asm__("s_096dc820");
extern const char sNaviAudioScopes[] __asm__("s_096dc830");
extern const char sMapViewerScopes[] __asm__("s_096dc840");
extern const char sTmcTraceScope[] __asm__("s_096dc850");
extern const char sPersistenceScopes[] __asm__("s_096dc860");
extern const char sMediaScopes[] __asm__("s_096dc874");
extern const char sAMFMTunerScopes[] __asm__("s_096dc880");
extern const char sDABTunerScopes[] __asm__("s_096dc890");
extern const char sSDARSTunerScopes[] __asm__("s_096dc8a0");
extern const char sTIMTunerScopes[] __asm__("s_096dc8b4");
extern const char sTunerAnnouncementScopes[] __asm__("s_096dc8c4");
extern const char sKlang[] __asm__("s_096dc8dc");
extern const char sCarMenues[] __asm__("s_096dc8e4");
extern const char sEventHandling[] __asm__("s_096dc8f0");
extern const char sGraphicTopics[] __asm__("s_096dc900");
extern const char sUserDefined1[] __asm__("s_096dc910");
extern const char sMapRoute[] __asm__("s_096dc920");
extern const char sBrowser[] __asm__("s_096dc92c");
extern const char sRequestWriteStringKey[] __asm__("s_096dc934");
extern const char sHBpersistencePersistTraceMMI3GApplicationBin[] __asm__("s_096dc978");
extern const char sHBpersistencePersistTracej9Bin[] __asm__("s_096dc9a8");
extern const char sHBpersistencePersistTracesrvDrivehandlerBin[] __asm__("s_096dc9cc");
extern const char sFileName[] __asm__("s_096dc9fc");
extern const char sCopyWasOk[] __asm__("s_096dca0c");
extern const char sCopyAppWasNotOk[] __asm__("s_096dca18");
extern const char sCopyJ9WasNotOk[] __asm__("s_096dca2c");
extern const char sNotInTheSwitch[] __asm__("s_096dc6e4");

extern "C" void *fopen(const char *name, const char *mode) __asm__("FUN_0804b778");
extern "C" int fclose(void *file) __asm__("FUN_0804b98c");
extern "C" int fputc(int c, void *file) __asm__("FUN_0804c2f4");
extern "C" int fscanf(void *file, const char *format, ...) __asm__("FUN_0804976c");
extern "C" char *strcpy(char *to, const char *from) __asm__("FUN_08048cd0");
extern "C" char *strcat(char *to, const char *from) __asm__("FUN_0804a8ec");
extern const char *sScopeFile __asm__("d_09a50388");
extern const char *sJ9Suffix __asm__("d_09a5038c");
extern const char *sAppSuffix __asm__("d_09a50390");
extern const char *sScopeDir __asm__("d_09a50394");
extern const char *sJ9Target __asm__("d_09a503a0");
extern const char *sAppTarget __asm__("d_09a503a4");
int hbRemoveFile(const char *name) __asm__("FUN_085d0c80");
bool hbCopyFile(const char *from, const char *to) __asm__("FUN_09078718");

CEngineeringAccessPresCtrlTraceScope::CEngineeringAccessPresCtrlTraceScope(CEngineeringAccessListener *listener)
    : CEngineeringAccessPresCtrlBase(listener),
      m_scope(0)
{
    for (unsigned char i = 0; i <= 5; i++)
        m_levels[i] = 0;
    void *file = fopen(sScopeFile, sRt);
    if (file == 0) {
        file = fopen(sScopeFile, sWt);
        if (file) {
            for (unsigned char i = 0; i <= 5; i++) {
                fputc('0', file);
                if (i <= 4)
                    fputc(' ', file);
            }
            fputc(0, file);
        }
    } else {
        fscanf(file, sFormat, &m_levels[0], &m_levels[1], &m_levels[2], &m_levels[3], &m_levels[4], &m_levels[5]);
    }
    if (file)
        fclose(file);
}

const char *CEngineeringAccessPresCtrlTraceScope::scopeName()
{
    const char *name = sDefaultScope;
    switch (m_scope) {
    case 1:
        name = sAudioManagementScopes;
        break;
    case 2:
        name = sDataDisplayScopes;
        break;
    case 3:
        name = sOnOffScopes;
        break;
    case 4:
        name = sTVScopes;
        break;
    case 5:
        name = sSWDLScopes;
        break;
    case 6:
        name = sAdbScopes;
        break;
    case 7:
        name = sTelephonyScopes;
        break;
    case 8:
        name = sSDSScopes;
        break;
    case 9:
        name = sSPHNavigation;
        break;
    case 10:
        name = sNaviAudioScopes;
        break;
    case 11:
        name = sMapViewerScopes;
        break;
    case 12:
        name = sTmcTraceScope;
        break;
    case 13:
        name = sPersistenceScopes;
        break;
    case 14:
        name = sMediaScopes;
        break;
    case 15:
        name = sAMFMTunerScopes;
        break;
    case 16:
        name = sDABTunerScopes;
        break;
    case 17:
        name = sSDARSTunerScopes;
        break;
    case 18:
        name = sTIMTunerScopes;
        break;
    case 19:
        name = sTunerAnnouncementScopes;
        break;
    case 23:
        name = sKlang;
        break;
    case 24:
        name = sCarMenues;
        break;
    case 25:
        name = sEventHandling;
        break;
    case 26:
        name = sGraphicTopics;
        break;
    case 21:
        name = sUserDefined1;
        break;
    case 20:
        name = sMapRoute;
        break;
    case 22:
        name = sBrowser;
        break;
    }
    return name;
}

void CEngineeringAccessPresCtrlTraceScope::requestWriteString(const EngKey &key, const CHBString &value)
{
    CHBTrace trace(&traceRequestWriteString);
    trace.info(sRequestWriteStringKey, key);
    switch (key) {
    case 0xa0000: {
        char name[128];
        hbRemoveFile(sHBpersistencePersistTraceMMI3GApplicationBin);
        hbRemoveFile(sHBpersistencePersistTracej9Bin);
        hbRemoveFile(sHBpersistencePersistTracesrvDrivehandlerBin);
        strcpy(name, sScopeDir);
        if (m_scope <= 22) {
            strcat(name, scopeName());
        } else {
            int scope = m_scope;
            m_scope = 0;
            strcat(name, scopeName());
            m_scope = scope;
        }
        strcat(name, sAppSuffix);
        trace.info(sFileName, name);
        bool appResult = hbCopyFile(name, sAppTarget);
        strcpy(name, sScopeDir);
        strcat(name, scopeName());
        strcat(name, sJ9Suffix);
        trace.info(sFileName, name);
        bool j9Result = hbCopyFile(name, sJ9Target);
        if (appResult && j9Result) {
            trace.info(sCopyWasOk);
            m_listener->responseWriteString(1, key, ENG_OK);
        } else {
            if (!appResult)
                trace.info(sCopyAppWasNotOk);
            if (!j9Result)
                trace.info(sCopyJ9WasNotOk);
            m_listener->responseWriteString(1, key, ENG_TRANSACTION_FAILED);
        }
        break;
    }
    default:
        trace.info(sNotInTheSwitch);
        m_listener->responseWriteString(1, key, ENG_INVALID_KEY);
        break;
    }
}
