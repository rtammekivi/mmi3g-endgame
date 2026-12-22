/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CDiagnoseSpeechApi.h"

extern const CHBTraceInfo tiRegisterEvents __asm__("d_09ce2f98");

extern const char sMonitorSetMsgEvent[] __asm__("s_095a1424");
extern const char sMode[] __asm__("s_095a1354");
extern const char sMONITORMODESET[] __asm__("s_095a1438");
extern const char sMsgType[] __asm__("s_095a144c");
extern const char sMONITORMSGINFO[] __asm__("s_095a1458");
extern const char sMsgAddr[] __asm__("s_095a146c");
extern const char sSpeechService[] __asm__("s_095a1478");
extern const char sEvntDestAddr[] __asm__("s_095a13cc");
extern const char sCDiagnoseSpeechApiSendGetRegisterCallNotAble[] __asm__("s_095a1488");
extern const char sCDiagnoseSpeechApiSendGetRegisterCallExecute[] __asm__("s_095a12b8");
extern const char sCDiagnoseSpeechApiSendGetRegisterCallNotAble2[] __asm__("s_095a14d4");
extern const char sMONITORMSGCALL[] __asm__("s_095a151c");
extern const char sDSRStartRecog[] __asm__("s_095a1530");
extern const char sDSRSetInfoMessage[] __asm__("s_095a1540");
extern const char sLevel[] __asm__("s_095a1554");
extern const char sDetail[] __asm__("s_095a155c");
extern const char sParamId[] __asm__("s_095a1564");
extern const char sORTHO[] __asm__("s_095a1570");
extern const char sUTTERANCESCORE[] __asm__("s_095a1578");
extern const char sGDMRUN[] __asm__("s_095a1588");
extern const char sDSRCheckConsistency[] __asm__("s_095a1590");
extern const char sDSRGetFreePatternNr[] __asm__("s_095a15a8");
extern const char sDSRDeletePatterns[] __asm__("s_095a15c0");
extern const char sDSRAbortEnroll[] __asm__("s_095a15d4");

int addString(CSssStruct *call, const char *name, const char *value) __asm__("FUN_08048c60");
int addInteger(CSssStruct *call, const char *name, int value) __asm__("FUN_08049964");
int addEnumeration(CSssStruct *call, const char *name, const char *value) __asm__("FUN_0804ac34");
int freeCall(CSssStruct *call) __asm__("FUN_0804ad68");

void CDiagnoseSpeechApi::registerEvents()
{
    CHBString service(m_service);
    CHBTrace trace(&tiRegisterEvents);
    CSssStruct *call = createCall(sMonitorSetMsgEvent);
    if (!call || addEnumeration(call, sMode, sMONITORMODESET) || addEnumeration(call, sMsgType, sMONITORMSGINFO)
        || addString(call, sMsgAddr, sSpeechService) || addString(call, sEvntDestAddr, service.c_str())) {
        trace.info(sCDiagnoseSpeechApiSendGetRegisterCallNotAble);
    } else {
        if (!executeCall(call, 0))
            trace.info(sCDiagnoseSpeechApiSendGetRegisterCallExecute);
        if (freeCall(call))
            trace.info(sCDiagnoseSpeechApiSendGetRegisterCallNotAble2);
    }
    call = createCall(sMonitorSetMsgEvent);
    if (!call || addEnumeration(call, sMode, sMONITORMODESET) || addEnumeration(call, sMsgType, sMONITORMSGCALL)
        || addString(call, sMsgAddr, sDSRStartRecog) || addString(call, sEvntDestAddr, service.c_str())) {
        trace.info(sCDiagnoseSpeechApiSendGetRegisterCallNotAble);
    } else {
        if (!executeCall(call, 0))
            trace.info(sCDiagnoseSpeechApiSendGetRegisterCallExecute);
        if (freeCall(call))
            trace.info(sCDiagnoseSpeechApiSendGetRegisterCallNotAble2);
    }
    call = createCall(sDSRSetInfoMessage);
    if (!call || addInteger(call, sLevel, 1) || addInteger(call, sDetail, 1) || addString(call, sParamId, sORTHO)) {
        trace.info(sCDiagnoseSpeechApiSendGetRegisterCallNotAble);
    } else {
        if (!executeCall(call, 0))
            trace.info(sCDiagnoseSpeechApiSendGetRegisterCallExecute);
        if (freeCall(call))
            trace.info(sCDiagnoseSpeechApiSendGetRegisterCallNotAble2);
    }
    call = createCall(sDSRSetInfoMessage);
    if (!call || addInteger(call, sLevel, 1) || addInteger(call, sDetail, 1) || addString(call, sParamId, sUTTERANCESCORE)) {
        trace.info(sCDiagnoseSpeechApiSendGetRegisterCallNotAble);
    } else {
        if (!executeCall(call, 0))
            trace.info(sCDiagnoseSpeechApiSendGetRegisterCallExecute);
        if (freeCall(call))
            trace.info(sCDiagnoseSpeechApiSendGetRegisterCallNotAble2);
    }
    call = createCall(sMonitorSetMsgEvent);
    if (!call || addEnumeration(call, sMode, sMONITORMODESET) || addEnumeration(call, sMsgType, sMONITORMSGCALL)
        || addString(call, sMsgAddr, sGDMRUN) || addString(call, sEvntDestAddr, service.c_str())) {
        trace.info(sCDiagnoseSpeechApiSendGetRegisterCallNotAble);
    } else {
        if (!executeCall(call, 0))
            trace.info(sCDiagnoseSpeechApiSendGetRegisterCallExecute);
        if (freeCall(call))
            trace.info(sCDiagnoseSpeechApiSendGetRegisterCallNotAble2);
    }
    call = createCall(sMonitorSetMsgEvent);
    if (!call || addEnumeration(call, sMode, sMONITORMODESET) || addEnumeration(call, sMsgType, sMONITORMSGCALL)
        || addString(call, sMsgAddr, sDSRCheckConsistency) || addString(call, sEvntDestAddr, service.c_str())) {
        trace.info(sCDiagnoseSpeechApiSendGetRegisterCallNotAble);
    } else {
        if (!executeCall(call, 0))
            trace.info(sCDiagnoseSpeechApiSendGetRegisterCallExecute);
        if (freeCall(call))
            trace.info(sCDiagnoseSpeechApiSendGetRegisterCallNotAble2);
    }
    call = createCall(sMonitorSetMsgEvent);
    if (!call || addEnumeration(call, sMode, sMONITORMODESET) || addEnumeration(call, sMsgType, sMONITORMSGCALL)
        || addString(call, sMsgAddr, sDSRGetFreePatternNr) || addString(call, sEvntDestAddr, service.c_str())) {
        trace.info(sCDiagnoseSpeechApiSendGetRegisterCallNotAble);
    } else {
        if (!executeCall(call, 0))
            trace.info(sCDiagnoseSpeechApiSendGetRegisterCallExecute);
        if (freeCall(call))
            trace.info(sCDiagnoseSpeechApiSendGetRegisterCallNotAble2);
    }
    call = createCall(sMonitorSetMsgEvent);
    if (!call || addEnumeration(call, sMode, sMONITORMODESET) || addEnumeration(call, sMsgType, sMONITORMSGCALL)
        || addString(call, sMsgAddr, sDSRDeletePatterns) || addString(call, sEvntDestAddr, service.c_str())) {
        trace.info(sCDiagnoseSpeechApiSendGetRegisterCallNotAble);
    } else {
        if (!executeCall(call, 0))
            trace.info(sCDiagnoseSpeechApiSendGetRegisterCallExecute);
        if (freeCall(call))
            trace.info(sCDiagnoseSpeechApiSendGetRegisterCallNotAble2);
    }
    call = createCall(sMonitorSetMsgEvent);
    if (!call || addEnumeration(call, sMode, sMONITORMODESET) || addEnumeration(call, sMsgType, sMONITORMSGCALL)
        || addString(call, sMsgAddr, sDSRAbortEnroll) || addString(call, sEvntDestAddr, service.c_str())) {
        trace.info(sCDiagnoseSpeechApiSendGetRegisterCallNotAble);
    } else {
        if (!executeCall(call, 0))
            trace.info(sCDiagnoseSpeechApiSendGetRegisterCallExecute);
        if (freeCall(call))
            trace.info(sCDiagnoseSpeechApiSendGetRegisterCallNotAble2);
    }
    registerSaipEvent();
}
