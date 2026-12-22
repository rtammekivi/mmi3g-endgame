/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 strcmp=0x0804bcd4 system=0x085d08d4 _ZN14CSpeechIntListC1Ev=0x08073e7c _ZN14CSpeechIntListD1Ev=0x0804d504 */
#include "CHBTrace.h"
#include "CDiagnoseSpeechApi.h"

extern const CHBTraceInfo tiStopAudioRecord __asm__("d_09ce2f68");
extern const CHBTraceInfo tiStartAudioRecord __asm__("d_09ce2f74");

extern const char sCDiagnoseSpeechApiStopAudioRecordInvalidERec[] __asm__("s_095a1f00");
extern const char sDebugOptions[] __asm__("s_095a1f40");
extern const char sCDiagnoseSpeechApiStopAudioRecordErrorCannot[] __asm__("s_095a1f50");
extern const char sSAIP[] __asm__("s_095a00a4");
extern const char sStopAudioRecordSetSAIPDebugMode[] __asm__("s_095a1f94");
extern const char sSAIPDebug[] __asm__("s_095a1fbc");
extern const char sDebugMode[] __asm__("s_095a1fc8");
extern const char sSAIPNODEBUG[] __asm__("s_095a1fd4");
extern const char sDebugData[] __asm__("s_095a1fe4");
extern const char sFalse[] __asm__("s_095a1ff0");
extern const char sCDiagnoseSpeechApiStopAudioRecordNotAbleToAd[] __asm__("s_095a1ff8");
extern const char sCDiagnoseSpeechApiStopAudioRecordExecuteSSSC[] __asm__("s_095a2040");
extern const char sCDiagnoseSpeechApiStopAudioRecordNotAbleToFr[] __asm__("s_095a2080");
extern const char sAudioRecording[] __asm__("s_095a20c4");
extern const char sPcm[] __asm__("s_095a20d4");
extern const char sStopAudioRecordStopLogToFile[] __asm__("s_095a20dc");
extern const char sMonitorStopLogToFile[] __asm__("s_095a20fc");
extern const char sFileName[] __asm__("s_095a2114");
extern const char sCDiagnoseSpeechApiStopAudioRecordNoCorrespon[] __asm__("s_095a2120");
extern const char sCDiagnoseSpeechApiStartAudioRecordErrorCanno[] __asm__("s_095a216c");
extern const char sCDiagnoseSpeechApiStartAudioRecordErrorAudio[] __asm__("s_095a21b0");
extern const char sCDiagnoseSpeechApiStartAudioRecordInvalidERe[] __asm__("s_095a21f0");
extern const char sCDiagnoseSpeechApiStartAudioRecordCreateDire[] __asm__("s_095a2230");
extern const char sIfTestNFMkdir[] __asm__("s_095a2280");
extern const char sStartAudioRecordStartLogToFile[] __asm__("s_095a229c");
extern const char sMonitorStartLogToFile[] __asm__("s_095a22c0");
extern const char sMaxFileSize[] __asm__("s_095a22d8");
extern const char sMainIdName[] __asm__("s_095a22e8");
extern const char sSubIdName[] __asm__("s_095a22f8");
extern const char sLogMode[] __asm__("s_095a2304");
extern const char sMONITORLOGMODEDATA[] __asm__("s_095a2310");
extern const char sCDiagnoseSpeechApiStartAudioRecordNotAbleToA[] __asm__("s_095a2328");
extern const char sCDiagnoseSpeechApiStartAudioRecordExecuteSSS[] __asm__("s_095a2370");
extern const char sCDiagnoseSpeechApiStartAudioRecordNotAbleToF[] __asm__("s_095a23b0");
extern const char sCDiagnoseSpeechApiStartAudioRecordNoSAIP[] __asm__("s_095a23f4");
extern const char sCDiagnoseSpeechApiStartAudioRecordErrorCanno2[] __asm__("s_095a2424");
extern const char sStartAudioRecordSetSAIPDebugMode[] __asm__("s_095a2468");
extern const char sSAIPDEVICEDEBUG[] __asm__("s_095a2490");
extern const char sTrue[] __asm__("s_095a24a4");

extern "C" int strcmp(const char *a, const char *b);
extern "C" int formatText(char *s, const char *format, ...) __asm__("FUN_0804bf58");
extern "C" int system(const char *command);
int createList(void **list, const char *name) __asm__("FUN_0804c08c");
int appendToList(void *list, int value) __asm__("FUN_0804c9bc");
int addString(CSssStruct *call, const char *name, const char *value) __asm__("FUN_08048c60");
int addInteger(CSssStruct *call, const char *name, int value) __asm__("FUN_08049964");
int addEnumeration(CSssStruct *call, const char *name, const char *value) __asm__("FUN_0804ac34");
int addList(CSssStruct *call, void *list) __asm__("FUN_08049b78");
int freeCall(CSssStruct *call) __asm__("FUN_0804ad68");

struct CRecordMode {
    const char *m_name;
    const char *m_mainId;
    const char *m_subId;
    unsigned char m_debugOption;
};

extern const CRecordMode recordModes[12] __asm__("d_095a31f4");

void CDiagnoseSpeechApi::stopAudioRecord(const CSpeechIntList &modes, const CHBString &path)
{
    void *options = 0;
    CHBString file;
    CHBTrace trace(&tiStopAudioRecord);
    unsigned mode;
    unsigned count = modes.count();
    for (unsigned i = 0; i < count; i++) {
        mode = (unsigned char)modes[i];
        if (mode > 11) {
            trace.error(sCDiagnoseSpeechApiStopAudioRecordInvalidERec);
        } else if (createList(&options, sDebugOptions)) {
            trace.error(sCDiagnoseSpeechApiStopAudioRecordErrorCannot);
        } else {
            if (appendToList(options, recordModes[mode].m_debugOption))
                trace.error(sCDiagnoseSpeechApiStopAudioRecordErrorCannot);
            if (strcmp(recordModes[mode].m_mainId, sSAIP) == 0) {
                trace.info(sStopAudioRecordSetSAIPDebugMode);
                CSssStruct *call = createCall(sSAIPDebug);
                if (!call || addEnumeration(call, sDebugMode, sSAIPNODEBUG) || addList(call, options)
                    || addEnumeration(call, sDebugData, sFalse)) {
                    trace.error(sCDiagnoseSpeechApiStopAudioRecordNotAbleToAd);
                } else {
                    if (!executeCall(call, 0))
                        trace.info(sCDiagnoseSpeechApiStopAudioRecordExecuteSSSC);
                    if (freeCall(call))
                        trace.info(sCDiagnoseSpeechApiStopAudioRecordNotAbleToFr);
                }
            }
            file = path + CHBString(sAudioRecording) + CHBString(recordModes[mode].m_name) + CHBString(sPcm);
            trace.info(sStopAudioRecordStopLogToFile);
            CSssStruct *call = createCall(sMonitorStopLogToFile);
            if (!call || addString(call, sFileName, file.c_str())) {
                trace.error(sCDiagnoseSpeechApiStopAudioRecordNotAbleToAd);
            } else {
                if (!executeCall(call, 0))
                    trace.info(sCDiagnoseSpeechApiStopAudioRecordExecuteSSSC);
                if (freeCall(call))
                    trace.info(sCDiagnoseSpeechApiStopAudioRecordNotAbleToFr);
            }
        }
        int index = m_activeModes.indexOf(mode);
        if (index != -1)
            m_activeModes.remove(index, index);
        else
            trace.error(sCDiagnoseSpeechApiStopAudioRecordNoCorrespon);
    }
}

void CDiagnoseSpeechApi::startAudioRecord(const CSpeechIntList &modes, const CHBString &path)
{
    CSssStruct *call = 0;
    void *options = 0;
    CHBString file;
    int isDebugNeeded = 0;
    int index = -1;
    CSpeechIntList debugOptions;
    CHBTrace trace(&tiStartAudioRecord);
    unsigned mode;
    unsigned i;
    if (createList(&options, sDebugOptions)) {
        trace.error(sCDiagnoseSpeechApiStartAudioRecordErrorCanno);
    } else if (path.c_str() == 0) {
        trace.error(sCDiagnoseSpeechApiStartAudioRecordErrorAudio);
    } else {
        unsigned count = modes.count();
        for (i = 0; i < count; i++) {
            mode = (unsigned char)modes[i];
            if (mode > 11) {
                trace.error(sCDiagnoseSpeechApiStartAudioRecordInvalidERe);
            } else {
                trace.info(sCDiagnoseSpeechApiStartAudioRecordCreateDire, path.c_str());
                char command[256];
                formatText(command, sIfTestNFMkdir, path.c_str(), path.c_str());
                system(command);
                file = path + CHBString(sAudioRecording) + CHBString(recordModes[mode].m_name) + CHBString(sPcm);
                trace.info(sStartAudioRecordStartLogToFile);
                call = createCall(sMonitorStartLogToFile);
                if (!call || addString(call, sFileName, file.c_str()) || addInteger(call, sMaxFileSize, -1)
                    || addString(call, sMainIdName, recordModes[mode].m_mainId)
                    || addString(call, sSubIdName, recordModes[mode].m_subId)
                    || addEnumeration(call, sLogMode, sMONITORLOGMODEDATA)) {
                    trace.info(sCDiagnoseSpeechApiStartAudioRecordNotAbleToA);
                } else {
                    if (!executeCall(call, 0))
                        trace.error(sCDiagnoseSpeechApiStartAudioRecordExecuteSSS);
                    if (freeCall(call))
                        trace.error(sCDiagnoseSpeechApiStartAudioRecordNotAbleToF);
                }
            }
        }
        for (int i = 0; i < modes.count(); i++)
            m_activeModes.append(modes[i]);
        unsigned activeCount = m_activeModes.count();
        for (i = 0; i < activeCount; i++) {
            mode = (unsigned char)m_activeModes[i];
            if (mode > 11) {
                trace.error(sCDiagnoseSpeechApiStartAudioRecordInvalidERe);
            } else if (strcmp(recordModes[mode].m_mainId, sSAIP) != 0) {
                trace.error(sCDiagnoseSpeechApiStartAudioRecordNoSAIP);
            } else {
                int option;
                if (debugOptions.count() > 0) {
                    option = recordModes[mode].m_debugOption;
                    index = debugOptions.indexOf(option);
                }
                if (index == -1) {
                    option = recordModes[mode].m_debugOption;
                    debugOptions.append(option);
                    if (appendToList(options, recordModes[mode].m_debugOption))
                        trace.error(sCDiagnoseSpeechApiStartAudioRecordErrorCanno2);
                    else
                        isDebugNeeded = 1;
                } else {
                    isDebugNeeded = 1;
                }
            }
        }
        if (isDebugNeeded) {
            trace.info(sStartAudioRecordSetSAIPDebugMode);
            call = createCall(sSAIPDebug);
            if (!call || addEnumeration(call, sDebugMode, sSAIPDEVICEDEBUG) || addList(call, options)
                || addEnumeration(call, sDebugData, sTrue)) {
                trace.error(sCDiagnoseSpeechApiStartAudioRecordNotAbleToA);
            } else {
                if (!executeCall(call, 0))
                    trace.info(sCDiagnoseSpeechApiStartAudioRecordExecuteSSS);
                if (freeCall(call))
                    trace.info(sCDiagnoseSpeechApiStartAudioRecordNotAbleToF);
            }
        }
    }
}
