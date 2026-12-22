/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CRequestInfo;
class CParameterInfo;
typedef void (*RequestHandler)();

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void requestInfoInit(CRequestInfo *info, RequestHandler handler, const char *trace, const char *name) __asm__("FUN_0807c028");
void requestInfoFini(CRequestInfo *info) __asm__("FUN_0807c174");
void parameterInfoInit(CParameterInfo *info, CRequestInfo *request, const char *name, int direction) __asm__("FUN_0807b720");
void parameterInfoFini(CParameterInfo *info) __asm__("FUN_0807b794");

extern const CHBTraceInfo traceCPersistencePresCtrlRequestWriteInt __asm__("d_09d02f54");
extern const char textCPersistencePresCtrlRequestWriteInt[] __asm__("s_096b1e90");
extern const CHBTraceInfo traceCPersistencePresCtrlRequestReadInt __asm__("d_09d02f48");
extern const char textCPersistencePresCtrlRequestReadInt[] __asm__("s_096b1edc");
extern const CHBTraceInfo traceCPersistencePresCtrlRequestWriteBuffer __asm__("d_09d02f3c");
extern const char textCPersistencePresCtrlRequestWriteBuffer[] __asm__("s_096b1f28");
extern const CHBTraceInfo traceCPersistencePresCtrlRequestReadBuffer __asm__("d_09d02f30");
extern const char textCPersistencePresCtrlRequestReadBuffer[] __asm__("s_096b1f78");
extern const CHBTraceInfo traceCPersistencePresCtrlRequestWriteString __asm__("d_09d02f24");
extern const char textCPersistencePresCtrlRequestWriteString[] __asm__("s_096b1fc4");
extern const CHBTraceInfo traceCPersistencePresCtrlRequestReadString __asm__("d_09d02f18");
extern const char textCPersistencePresCtrlRequestReadString[] __asm__("s_096b2014");
extern const CHBTraceInfo traceCPersistencePresCtrlRequestWriteArray __asm__("d_09d02f0c");
extern const char textCPersistencePresCtrlRequestWriteArray[] __asm__("s_096b2060");
extern const CHBTraceInfo traceCPersistencePresCtrlRequestReadArray __asm__("d_09d02f00");
extern const char textCPersistencePresCtrlRequestReadArray[] __asm__("s_096b20ac");
extern const CHBTraceInfo traceCPersistencePresCtrlRequestWriteIntSet __asm__("d_09d02ef4");
extern const char textCPersistencePresCtrlRequestWriteIntSet[] __asm__("s_096b20f8");
extern const CHBTraceInfo traceCPersistencePresCtrlRequestReadIntSet __asm__("d_09d02ee8");
extern const char textCPersistencePresCtrlRequestReadIntSet[] __asm__("s_096b2148");
extern const CHBTraceInfo traceCPersistencePresCtrlRequestWriteStringSet __asm__("d_09d02edc");
extern const char textCPersistencePresCtrlRequestWriteStringSet[] __asm__("s_096b2194");
extern const CHBTraceInfo traceCPersistencePresCtrlRequestReadStringSet __asm__("d_09d02ed0");
extern const char textCPersistencePresCtrlRequestReadStringSet[] __asm__("s_096b21e4");
extern const CHBTraceInfo traceCPersistencePresCtrlRequestAddNotification __asm__("d_09d02ec4");
extern const char textCPersistencePresCtrlRequestAddNotification[] __asm__("s_096b2234");
extern const CHBTraceInfo traceCPersistencePresCtrlRequestRemoveNotification __asm__("d_09d02eb8");
extern const char textCPersistencePresCtrlRequestRemoveNotification[] __asm__("s_096b2288");
extern const CHBTraceInfo traceCPersistencePresCtrlRequestIocDiagBus __asm__("d_09d02eac");
extern const char textCPersistencePresCtrlRequestIocDiagBus[] __asm__("s_096b22dc");
extern const CHBTraceInfo traceCPersistencePresCtrlRequestEnterEngineeringSession __asm__("d_09d02ea0");
extern const char textCPersistencePresCtrlRequestEnterEngineeringSession[] __asm__("s_096b2328");
extern const CHBTraceInfo traceCPersistencePresCtrlRequestExitEngineeringSession __asm__("d_09d02e94");
extern const char textCPersistencePresCtrlRequestExitEngineeringSession[] __asm__("s_096b2384");
extern const CHBTraceInfo traceCPersistencePresCtrlGetVisibleSystemLanguages __asm__("d_09d02e88");
extern const char textCPersistencePresCtrlGetVisibleSystemLanguages[] __asm__("s_096b23dc");
extern const CHBTraceInfo traceCPersistencePresCtrlProcessEventPersistence __asm__("d_09d02e7c");
extern const char textCPersistencePresCtrlProcessEventPersistence[] __asm__("s_096b2430");
extern const CHBTraceInfo traceCPersistenceNotificationConsumerProcessEventExternal __asm__("d_09d02e70");
extern const char textCPersistenceNotificationConsumerProcessEventExternal[] __asm__("s_096b2484");
extern const CHBTraceInfo traceCPersistenceNotificationConsumerProcessEventInternal __asm__("d_09d02e64");
extern const char textCPersistenceNotificationConsumerProcessEventInternal[] __asm__("s_096b24e0");
void handleRequestReadInt() __asm__("FUN_088f2d10");
extern CRequestInfo infoRequestReadInt __asm__("d_09d02e48");
extern const char traceTextReadInt[] __asm__("s_096b253c");
extern const char textRequestReadInt[] __asm__("s_096b256c");
extern CParameterInfo infoRequestReadIntParamNameSpace0 __asm__("d_09d02e38");
extern const char textParamNameSpace0[] __asm__("s_096b257c");
extern CParameterInfo infoRequestReadIntParamNameSpace1 __asm__("d_09d02e28");
extern const char textParamNameSpace1[] __asm__("s_096b258c");
extern CParameterInfo infoRequestReadIntParamSisID0 __asm__("d_09d02e18");
extern const char textParamSisID0[] __asm__("s_096b259c");
extern CParameterInfo infoRequestReadIntParamSisID1 __asm__("d_09d02e08");
extern const char textParamSisID1[] __asm__("s_096b25a8");
extern CParameterInfo infoRequestReadIntParamSisID2 __asm__("d_09d02df8");
extern const char textParamSisID2[] __asm__("s_096b25b4");
extern CParameterInfo infoRequestReadIntParamSisID3 __asm__("d_09d02de8");
extern const char textParamSisID3[] __asm__("s_096b25c0");
void handleRequestWriteInt() __asm__("FUN_088f2e1c");
extern CRequestInfo infoRequestWriteInt __asm__("d_09d02dcc");
extern const char traceTextWriteInt[] __asm__("s_096b25cc");
extern const char textRequestWriteInt[] __asm__("s_096b25fc");
extern CParameterInfo infoRequestWriteIntParamNameSpace0 __asm__("d_09d02dbc");
extern CParameterInfo infoRequestWriteIntParamNameSpace1 __asm__("d_09d02dac");
extern CParameterInfo infoRequestWriteIntParamSisID0 __asm__("d_09d02d9c");
extern CParameterInfo infoRequestWriteIntParamSisID1 __asm__("d_09d02d8c");
extern CParameterInfo infoRequestWriteIntParamSisID2 __asm__("d_09d02d7c");
extern CParameterInfo infoRequestWriteIntParamSisID3 __asm__("d_09d02d6c");
extern CParameterInfo infoRequestWriteIntParamValue __asm__("d_09d02d5c");
extern const char textParamValue[] __asm__("s_096b260c");
void handleRequestReadBuffer() __asm__("FUN_088f2f44");
extern CRequestInfo infoRequestReadBuffer __asm__("d_09d02d40");
extern const char traceTextReadBuffer[] __asm__("s_096b2618");
extern const char textRequestReadBuffer[] __asm__("s_096b2648");
extern CParameterInfo infoRequestReadBufferParamNameSpace0 __asm__("d_09d02d30");
extern CParameterInfo infoRequestReadBufferParamNameSpace1 __asm__("d_09d02d20");
extern CParameterInfo infoRequestReadBufferParamSisID0 __asm__("d_09d02d10");
extern CParameterInfo infoRequestReadBufferParamSisID1 __asm__("d_09d02d00");
extern CParameterInfo infoRequestReadBufferParamSisID2 __asm__("d_09d02cf0");
extern CParameterInfo infoRequestReadBufferParamSisID3 __asm__("d_09d02ce0");
void handleRequestWriteBuffer() __asm__("FUN_088f4810");
extern CRequestInfo infoRequestWriteBuffer __asm__("d_09d02cc4");
extern const char traceTextWriteBuffer[] __asm__("s_096b265c");
extern const char textRequestWriteBuffer[] __asm__("s_096b2690");
extern CParameterInfo infoRequestWriteBufferParamNameSpace0 __asm__("d_09d02cb4");
extern CParameterInfo infoRequestWriteBufferParamNameSpace1 __asm__("d_09d02ca4");
extern CParameterInfo infoRequestWriteBufferParamSisID0 __asm__("d_09d02c94");
extern CParameterInfo infoRequestWriteBufferParamSisID1 __asm__("d_09d02c84");
extern CParameterInfo infoRequestWriteBufferParamSisID2 __asm__("d_09d02c74");
extern CParameterInfo infoRequestWriteBufferParamSisID3 __asm__("d_09d02c64");
extern CParameterInfo infoRequestWriteBufferParamByteString __asm__("d_09d02c54");
extern const char textParamByteString[] __asm__("s_096b26a4");
void handleRequestReadArray() __asm__("FUN_088f3050");
extern CRequestInfo infoRequestReadArray __asm__("d_09d02c38");
extern const char traceTextReadArray[] __asm__("s_096b26b4");
extern const char textRequestReadArray[] __asm__("s_096b26e4");
extern CParameterInfo infoRequestReadArrayParamNameSpace0 __asm__("d_09d02c28");
extern CParameterInfo infoRequestReadArrayParamNameSpace1 __asm__("d_09d02c18");
extern CParameterInfo infoRequestReadArrayParamSisID0 __asm__("d_09d02c08");
extern CParameterInfo infoRequestReadArrayParamSisID1 __asm__("d_09d02bf8");
extern CParameterInfo infoRequestReadArrayParamSisID2 __asm__("d_09d02be8");
extern CParameterInfo infoRequestReadArrayParamSisID3 __asm__("d_09d02bd8");
void handleRequestWriteArray() __asm__("FUN_088f4684");
extern CRequestInfo infoRequestWriteArray __asm__("d_09d02bbc");
extern const char traceTextWriteArray[] __asm__("s_096b26f8");
extern const char textRequestWriteArray[] __asm__("s_096b2728");
extern CParameterInfo infoRequestWriteArrayParamNameSpace0 __asm__("d_09d02bac");
extern CParameterInfo infoRequestWriteArrayParamNameSpace1 __asm__("d_09d02b9c");
extern CParameterInfo infoRequestWriteArrayParamSisID0 __asm__("d_09d02b8c");
extern CParameterInfo infoRequestWriteArrayParamSisID1 __asm__("d_09d02b7c");
extern CParameterInfo infoRequestWriteArrayParamSisID2 __asm__("d_09d02b6c");
extern CParameterInfo infoRequestWriteArrayParamSisID3 __asm__("d_09d02b5c");
extern CParameterInfo infoRequestWriteArrayParamByteString __asm__("d_09d02b4c");
void handleRequestReadString() __asm__("FUN_088f315c");
extern CRequestInfo infoRequestReadString __asm__("d_09d02b30");
extern const char traceTextReadString[] __asm__("s_096b273c");
extern const char textRequestReadString[] __asm__("s_096b276c");
extern CParameterInfo infoRequestReadStringParamNameSpace0 __asm__("d_09d02b20");
extern CParameterInfo infoRequestReadStringParamNameSpace1 __asm__("d_09d02b10");
extern CParameterInfo infoRequestReadStringParamSisID0 __asm__("d_09d02b00");
extern CParameterInfo infoRequestReadStringParamSisID1 __asm__("d_09d02af0");
extern CParameterInfo infoRequestReadStringParamSisID2 __asm__("d_09d02ae0");
extern CParameterInfo infoRequestReadStringParamSisID3 __asm__("d_09d02ad0");
void handleRequestWriteString() __asm__("FUN_088f3268");
extern CRequestInfo infoRequestWriteString __asm__("d_09d02ab4");
extern const char traceTextWriteString[] __asm__("s_096b2780");
extern const char textRequestWriteString[] __asm__("s_096b27b4");
extern CParameterInfo infoRequestWriteStringParamNameSpace0 __asm__("d_09d02aa4");
extern CParameterInfo infoRequestWriteStringParamNameSpace1 __asm__("d_09d02a94");
extern CParameterInfo infoRequestWriteStringParamSisID0 __asm__("d_09d02a84");
extern CParameterInfo infoRequestWriteStringParamSisID1 __asm__("d_09d02a74");
extern CParameterInfo infoRequestWriteStringParamSisID2 __asm__("d_09d02a64");
extern CParameterInfo infoRequestWriteStringParamSisID3 __asm__("d_09d02a54");
extern CParameterInfo infoRequestWriteStringParamByteString __asm__("d_09d02a44");
void handleRequestReadIntSet() __asm__("FUN_088f33a0");
extern CRequestInfo infoRequestReadIntSet __asm__("d_09d02a28");
extern const char traceTextReadIntSet[] __asm__("s_096b27c8");
extern const char textRequestReadIntSet[] __asm__("s_096b27f8");
extern CParameterInfo infoRequestReadIntSetParamNameSpace0 __asm__("d_09d02a18");
extern CParameterInfo infoRequestReadIntSetParamNameSpace1 __asm__("d_09d02a08");
extern CParameterInfo infoRequestReadIntSetParamSisID0 __asm__("d_09d029f8");
extern CParameterInfo infoRequestReadIntSetParamSisID1 __asm__("d_09d029e8");
extern CParameterInfo infoRequestReadIntSetParamSisID2 __asm__("d_09d029d8");
extern CParameterInfo infoRequestReadIntSetParamSisID3 __asm__("d_09d029c8");
extern CParameterInfo infoRequestReadIntSetParamCount __asm__("d_09d029b8");
extern const char textParamCount[] __asm__("s_096b280c");
void handleRequestWriteIntSet() __asm__("FUN_088f44c0");
extern CRequestInfo infoRequestWriteIntSet __asm__("d_09d0299c");
extern const char traceTextWriteIntSet[] __asm__("s_096b2818");
extern const char textRequestWriteIntSet[] __asm__("s_096b284c");
extern CParameterInfo infoRequestWriteIntSetParamNameSpace0 __asm__("d_09d0298c");
extern CParameterInfo infoRequestWriteIntSetParamNameSpace1 __asm__("d_09d0297c");
extern CParameterInfo infoRequestWriteIntSetParamSisID0 __asm__("d_09d0296c");
extern CParameterInfo infoRequestWriteIntSetParamSisID1 __asm__("d_09d0295c");
extern CParameterInfo infoRequestWriteIntSetParamSisID2 __asm__("d_09d0294c");
extern CParameterInfo infoRequestWriteIntSetParamSisID3 __asm__("d_09d0293c");
extern CParameterInfo infoRequestWriteIntSetParamCount __asm__("d_09d0292c");
extern CParameterInfo infoRequestWriteIntSetParamInt0 __asm__("d_09d0291c");
extern const char textParamInt0[] __asm__("s_096b2860");
extern CParameterInfo infoRequestWriteIntSetParamInt1 __asm__("d_09d0290c");
extern const char textParamInt1[] __asm__("s_096b286c");
extern CParameterInfo infoRequestWriteIntSetParamInt2 __asm__("d_09d028fc");
extern const char textParamInt2[] __asm__("s_096b2878");
extern CParameterInfo infoRequestWriteIntSetParamInt3 __asm__("d_09d028ec");
extern const char textParamInt3[] __asm__("s_096b2884");
void handleRequestReadStringSet() __asm__("FUN_088f34c8");
extern CRequestInfo infoRequestReadStringSet __asm__("d_09d028d0");
extern const char traceTextReadStringSet[] __asm__("s_096b2890");
extern const char textRequestReadStringSet[] __asm__("s_096b28c4");
extern CParameterInfo infoRequestReadStringSetParamNameSpace0 __asm__("d_09d028c0");
extern CParameterInfo infoRequestReadStringSetParamNameSpace1 __asm__("d_09d028b0");
extern CParameterInfo infoRequestReadStringSetParamSisID0 __asm__("d_09d028a0");
extern CParameterInfo infoRequestReadStringSetParamSisID1 __asm__("d_09d02890");
extern CParameterInfo infoRequestReadStringSetParamSisID2 __asm__("d_09d02880");
extern CParameterInfo infoRequestReadStringSetParamSisID3 __asm__("d_09d02870");
extern CParameterInfo infoRequestReadStringSetParamCount __asm__("d_09d02860");
void handleRequestWriteStringSet() __asm__("FUN_088f4c90");
extern CRequestInfo infoRequestWriteStringSet __asm__("d_09d02844");
extern const char traceTextWriteStringSet[] __asm__("s_096b28dc");
extern const char textRequestWriteStringSet[] __asm__("s_096b2910");
extern CParameterInfo infoRequestWriteStringSetParamNameSpace0 __asm__("d_09d02834");
extern CParameterInfo infoRequestWriteStringSetParamNameSpace1 __asm__("d_09d02824");
extern CParameterInfo infoRequestWriteStringSetParamSisID0 __asm__("d_09d02814");
extern CParameterInfo infoRequestWriteStringSetParamSisID1 __asm__("d_09d02804");
extern CParameterInfo infoRequestWriteStringSetParamSisID2 __asm__("d_09d027f4");
extern CParameterInfo infoRequestWriteStringSetParamSisID3 __asm__("d_09d027e4");
extern CParameterInfo infoRequestWriteStringSetParamCount __asm__("d_09d027d4");
extern CParameterInfo infoRequestWriteStringSetParamByteString0 __asm__("d_09d027c4");
extern const char textParamByteString0[] __asm__("s_096b2928");
extern CParameterInfo infoRequestWriteStringSetParamByteString1 __asm__("d_09d027b4");
extern const char textParamByteString1[] __asm__("s_096b293c");
extern CParameterInfo infoRequestWriteStringSetParamByteString2 __asm__("d_09d027a4");
extern const char textParamByteString2[] __asm__("s_096b2950");
extern CParameterInfo infoRequestWriteStringSetParamByteString3 __asm__("d_09d02794");
extern const char textParamByteString3[] __asm__("s_096b2964");
void handleGetVisibleSystemLanguages() __asm__("FUN_088f35f0");
extern CRequestInfo infoGetVisibleSystemLanguages __asm__("d_09d02778");
extern const char traceTextGetVisibleSystemLanguages[] __asm__("s_096b2978");
extern const char textGetVisibleSystemLanguages[] __asm__("s_096b29b8");
void handleRequestIocDiagBus() __asm__("FUN_088f3644");
extern CRequestInfo infoRequestIocDiagBus __asm__("d_09d0275c");
extern const char traceTextIocDiagBus[] __asm__("s_096b29d4");
extern const char textRequestIocDiagBus[] __asm__("s_096b2a04");
extern CParameterInfo infoRequestIocDiagBusParamKey0 __asm__("d_09d0274c");
extern const char textParamKey0[] __asm__("s_096b2a18");
extern CParameterInfo infoRequestIocDiagBusParamKey1 __asm__("d_09d0273c");
extern const char textParamKey1[] __asm__("s_096b2a24");
extern CParameterInfo infoRequestIocDiagBusParamByteString __asm__("d_09d0272c");
void handleRequestEnterEngineeringSession() __asm__("FUN_088f3810");
extern CRequestInfo infoRequestEnterEngineeringSession __asm__("d_09d02710");
extern const char traceTextEnterEngineeringSession[] __asm__("s_096b2a30");
extern const char textRequestEnterEngineeringSession[] __asm__("s_096b2a70");
extern CParameterInfo infoRequestEnterEngineeringSessionParamHost __asm__("d_09d02700");
extern const char textParamHost[] __asm__("s_096b2a90");
void handleRequestExitEngineeringSession() __asm__("FUN_088f3864");
extern CRequestInfo infoRequestExitEngineeringSession __asm__("d_09d026e4");
extern const char traceTextExitEngineeringSession[] __asm__("s_096b2a9c");
extern const char textRequestExitEngineeringSession[] __asm__("s_096b2ad8");
extern CParameterInfo infoRequestExitEngineeringSessionParamHost __asm__("d_09d026d4");

void staticInitPersistencePresCtrl(int initialize, int priority) __asm__("FUN_088f4fcc");

void staticInitPersistencePresCtrl(int initialize, int priority)
{
    int k = 0xffff;
    int first = priority == k;
    int starting = initialize == 1;
    int g = first & starting;
    if (int c = g)
        traceInfoInit(&traceCPersistencePresCtrlRequestWriteInt, textCPersistencePresCtrlRequestWriteInt);
    if (int c = g)
        traceInfoInit(&traceCPersistencePresCtrlRequestReadInt, textCPersistencePresCtrlRequestReadInt);
    if (int c = g)
        traceInfoInit(&traceCPersistencePresCtrlRequestWriteBuffer, textCPersistencePresCtrlRequestWriteBuffer);
    if (int c = g)
        traceInfoInit(&traceCPersistencePresCtrlRequestReadBuffer, textCPersistencePresCtrlRequestReadBuffer);
    if (int c = g)
        traceInfoInit(&traceCPersistencePresCtrlRequestWriteString, textCPersistencePresCtrlRequestWriteString);
    if (int c = g)
        traceInfoInit(&traceCPersistencePresCtrlRequestReadString, textCPersistencePresCtrlRequestReadString);
    if (int c = g)
        traceInfoInit(&traceCPersistencePresCtrlRequestWriteArray, textCPersistencePresCtrlRequestWriteArray);
    if (int c = g)
        traceInfoInit(&traceCPersistencePresCtrlRequestReadArray, textCPersistencePresCtrlRequestReadArray);
    if (int c = g)
        traceInfoInit(&traceCPersistencePresCtrlRequestWriteIntSet, textCPersistencePresCtrlRequestWriteIntSet);
    if (int c = g)
        traceInfoInit(&traceCPersistencePresCtrlRequestReadIntSet, textCPersistencePresCtrlRequestReadIntSet);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceCPersistencePresCtrlRequestWriteStringSet, textCPersistencePresCtrlRequestWriteStringSet);
    if (int c = g)
        traceInfoInit(&traceCPersistencePresCtrlRequestReadStringSet, textCPersistencePresCtrlRequestReadStringSet);
    if (int c = g)
        traceInfoInit(&traceCPersistencePresCtrlRequestAddNotification, textCPersistencePresCtrlRequestAddNotification);
    if (int c = g)
        traceInfoInit(&traceCPersistencePresCtrlRequestRemoveNotification, textCPersistencePresCtrlRequestRemoveNotification);
    if (int c = g)
        traceInfoInit(&traceCPersistencePresCtrlRequestIocDiagBus, textCPersistencePresCtrlRequestIocDiagBus);
    if (int c = g)
        traceInfoInit(&traceCPersistencePresCtrlRequestEnterEngineeringSession, textCPersistencePresCtrlRequestEnterEngineeringSession);
    if (int c = g)
        traceInfoInit(&traceCPersistencePresCtrlRequestExitEngineeringSession, textCPersistencePresCtrlRequestExitEngineeringSession);
    if (int c = g)
        traceInfoInit(&traceCPersistencePresCtrlGetVisibleSystemLanguages, textCPersistencePresCtrlGetVisibleSystemLanguages);
    if (int c = g)
        traceInfoInit(&traceCPersistencePresCtrlProcessEventPersistence, textCPersistencePresCtrlProcessEventPersistence);
    if (int c = g)
        traceInfoInit(&traceCPersistenceNotificationConsumerProcessEventExternal, textCPersistenceNotificationConsumerProcessEventExternal);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceCPersistenceNotificationConsumerProcessEventInternal, textCPersistenceNotificationConsumerProcessEventInternal);
    if (int c = g)
        requestInfoInit(&infoRequestReadInt, handleRequestReadInt, traceTextReadInt, textRequestReadInt);
    if (int c = g)
        parameterInfoInit(&infoRequestReadIntParamNameSpace0, &infoRequestReadInt, textParamNameSpace0, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadIntParamNameSpace1, &infoRequestReadInt, textParamNameSpace1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadIntParamSisID0, &infoRequestReadInt, textParamSisID0, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadIntParamSisID1, &infoRequestReadInt, textParamSisID1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadIntParamSisID2, &infoRequestReadInt, textParamSisID2, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadIntParamSisID3, &infoRequestReadInt, textParamSisID3, 1);
    if (int c = g)
        requestInfoInit(&infoRequestWriteInt, handleRequestWriteInt, traceTextWriteInt, textRequestWriteInt);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteIntParamNameSpace0, &infoRequestWriteInt, textParamNameSpace0, 1);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        parameterInfoInit(&infoRequestWriteIntParamNameSpace1, &infoRequestWriteInt, textParamNameSpace1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteIntParamSisID0, &infoRequestWriteInt, textParamSisID0, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteIntParamSisID1, &infoRequestWriteInt, textParamSisID1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteIntParamSisID2, &infoRequestWriteInt, textParamSisID2, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteIntParamSisID3, &infoRequestWriteInt, textParamSisID3, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteIntParamValue, &infoRequestWriteInt, textParamValue, 1);
    if (int c = g)
        requestInfoInit(&infoRequestReadBuffer, handleRequestReadBuffer, traceTextReadBuffer, textRequestReadBuffer);
    if (int c = g)
        parameterInfoInit(&infoRequestReadBufferParamNameSpace0, &infoRequestReadBuffer, textParamNameSpace0, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadBufferParamNameSpace1, &infoRequestReadBuffer, textParamNameSpace1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadBufferParamSisID0, &infoRequestReadBuffer, textParamSisID0, 1);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        parameterInfoInit(&infoRequestReadBufferParamSisID1, &infoRequestReadBuffer, textParamSisID1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadBufferParamSisID2, &infoRequestReadBuffer, textParamSisID2, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadBufferParamSisID3, &infoRequestReadBuffer, textParamSisID3, 1);
    if (int c = g)
        requestInfoInit(&infoRequestWriteBuffer, handleRequestWriteBuffer, traceTextWriteBuffer, textRequestWriteBuffer);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteBufferParamNameSpace0, &infoRequestWriteBuffer, textParamNameSpace0, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteBufferParamNameSpace1, &infoRequestWriteBuffer, textParamNameSpace1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteBufferParamSisID0, &infoRequestWriteBuffer, textParamSisID0, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteBufferParamSisID1, &infoRequestWriteBuffer, textParamSisID1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteBufferParamSisID2, &infoRequestWriteBuffer, textParamSisID2, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteBufferParamSisID3, &infoRequestWriteBuffer, textParamSisID3, 1);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        parameterInfoInit(&infoRequestWriteBufferParamByteString, &infoRequestWriteBuffer, textParamByteString, 2);
    if (int c = g)
        requestInfoInit(&infoRequestReadArray, handleRequestReadArray, traceTextReadArray, textRequestReadArray);
    if (int c = g)
        parameterInfoInit(&infoRequestReadArrayParamNameSpace0, &infoRequestReadArray, textParamNameSpace0, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadArrayParamNameSpace1, &infoRequestReadArray, textParamNameSpace1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadArrayParamSisID0, &infoRequestReadArray, textParamSisID0, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadArrayParamSisID1, &infoRequestReadArray, textParamSisID1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadArrayParamSisID2, &infoRequestReadArray, textParamSisID2, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadArrayParamSisID3, &infoRequestReadArray, textParamSisID3, 1);
    if (int c = g)
        requestInfoInit(&infoRequestWriteArray, handleRequestWriteArray, traceTextWriteArray, textRequestWriteArray);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteArrayParamNameSpace0, &infoRequestWriteArray, textParamNameSpace0, 1);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        parameterInfoInit(&infoRequestWriteArrayParamNameSpace1, &infoRequestWriteArray, textParamNameSpace1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteArrayParamSisID0, &infoRequestWriteArray, textParamSisID0, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteArrayParamSisID1, &infoRequestWriteArray, textParamSisID1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteArrayParamSisID2, &infoRequestWriteArray, textParamSisID2, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteArrayParamSisID3, &infoRequestWriteArray, textParamSisID3, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteArrayParamByteString, &infoRequestWriteArray, textParamByteString, 2);
    if (int c = g)
        requestInfoInit(&infoRequestReadString, handleRequestReadString, traceTextReadString, textRequestReadString);
    if (int c = g)
        parameterInfoInit(&infoRequestReadStringParamNameSpace0, &infoRequestReadString, textParamNameSpace0, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadStringParamNameSpace1, &infoRequestReadString, textParamNameSpace1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadStringParamSisID0, &infoRequestReadString, textParamSisID0, 1);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        parameterInfoInit(&infoRequestReadStringParamSisID1, &infoRequestReadString, textParamSisID1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadStringParamSisID2, &infoRequestReadString, textParamSisID2, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadStringParamSisID3, &infoRequestReadString, textParamSisID3, 1);
    if (int c = g)
        requestInfoInit(&infoRequestWriteString, handleRequestWriteString, traceTextWriteString, textRequestWriteString);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteStringParamNameSpace0, &infoRequestWriteString, textParamNameSpace0, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteStringParamNameSpace1, &infoRequestWriteString, textParamNameSpace1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteStringParamSisID0, &infoRequestWriteString, textParamSisID0, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteStringParamSisID1, &infoRequestWriteString, textParamSisID1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteStringParamSisID2, &infoRequestWriteString, textParamSisID2, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteStringParamSisID3, &infoRequestWriteString, textParamSisID3, 1);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        parameterInfoInit(&infoRequestWriteStringParamByteString, &infoRequestWriteString, textParamByteString, 2);
    if (int c = g)
        requestInfoInit(&infoRequestReadIntSet, handleRequestReadIntSet, traceTextReadIntSet, textRequestReadIntSet);
    if (int c = g)
        parameterInfoInit(&infoRequestReadIntSetParamNameSpace0, &infoRequestReadIntSet, textParamNameSpace0, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadIntSetParamNameSpace1, &infoRequestReadIntSet, textParamNameSpace1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadIntSetParamSisID0, &infoRequestReadIntSet, textParamSisID0, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadIntSetParamSisID1, &infoRequestReadIntSet, textParamSisID1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadIntSetParamSisID2, &infoRequestReadIntSet, textParamSisID2, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadIntSetParamSisID3, &infoRequestReadIntSet, textParamSisID3, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadIntSetParamCount, &infoRequestReadIntSet, textParamCount, 1);
    if (int c = g)
        requestInfoInit(&infoRequestWriteIntSet, handleRequestWriteIntSet, traceTextWriteIntSet, textRequestWriteIntSet);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        parameterInfoInit(&infoRequestWriteIntSetParamNameSpace0, &infoRequestWriteIntSet, textParamNameSpace0, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteIntSetParamNameSpace1, &infoRequestWriteIntSet, textParamNameSpace1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteIntSetParamSisID0, &infoRequestWriteIntSet, textParamSisID0, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteIntSetParamSisID1, &infoRequestWriteIntSet, textParamSisID1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteIntSetParamSisID2, &infoRequestWriteIntSet, textParamSisID2, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteIntSetParamSisID3, &infoRequestWriteIntSet, textParamSisID3, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteIntSetParamCount, &infoRequestWriteIntSet, textParamCount, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteIntSetParamInt0, &infoRequestWriteIntSet, textParamInt0, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteIntSetParamInt1, &infoRequestWriteIntSet, textParamInt1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteIntSetParamInt2, &infoRequestWriteIntSet, textParamInt2, 1);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        parameterInfoInit(&infoRequestWriteIntSetParamInt3, &infoRequestWriteIntSet, textParamInt3, 1);
    if (int c = g)
        requestInfoInit(&infoRequestReadStringSet, handleRequestReadStringSet, traceTextReadStringSet, textRequestReadStringSet);
    if (int c = g)
        parameterInfoInit(&infoRequestReadStringSetParamNameSpace0, &infoRequestReadStringSet, textParamNameSpace0, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadStringSetParamNameSpace1, &infoRequestReadStringSet, textParamNameSpace1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadStringSetParamSisID0, &infoRequestReadStringSet, textParamSisID0, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadStringSetParamSisID1, &infoRequestReadStringSet, textParamSisID1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadStringSetParamSisID2, &infoRequestReadStringSet, textParamSisID2, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadStringSetParamSisID3, &infoRequestReadStringSet, textParamSisID3, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestReadStringSetParamCount, &infoRequestReadStringSet, textParamCount, 1);
    if (int c = g)
        requestInfoInit(&infoRequestWriteStringSet, handleRequestWriteStringSet, traceTextWriteStringSet, textRequestWriteStringSet);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        parameterInfoInit(&infoRequestWriteStringSetParamNameSpace0, &infoRequestWriteStringSet, textParamNameSpace0, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteStringSetParamNameSpace1, &infoRequestWriteStringSet, textParamNameSpace1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteStringSetParamSisID0, &infoRequestWriteStringSet, textParamSisID0, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteStringSetParamSisID1, &infoRequestWriteStringSet, textParamSisID1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteStringSetParamSisID2, &infoRequestWriteStringSet, textParamSisID2, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteStringSetParamSisID3, &infoRequestWriteStringSet, textParamSisID3, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteStringSetParamCount, &infoRequestWriteStringSet, textParamCount, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteStringSetParamByteString0, &infoRequestWriteStringSet, textParamByteString0, 2);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteStringSetParamByteString1, &infoRequestWriteStringSet, textParamByteString1, 2);
    if (int c = g)
        parameterInfoInit(&infoRequestWriteStringSetParamByteString2, &infoRequestWriteStringSet, textParamByteString2, 2);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        parameterInfoInit(&infoRequestWriteStringSetParamByteString3, &infoRequestWriteStringSet, textParamByteString3, 2);
    if (int c = g)
        requestInfoInit(&infoGetVisibleSystemLanguages, handleGetVisibleSystemLanguages, traceTextGetVisibleSystemLanguages, textGetVisibleSystemLanguages);
    if (int c = g)
        requestInfoInit(&infoRequestIocDiagBus, handleRequestIocDiagBus, traceTextIocDiagBus, textRequestIocDiagBus);
    if (int c = g)
        parameterInfoInit(&infoRequestIocDiagBusParamKey0, &infoRequestIocDiagBus, textParamKey0, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestIocDiagBusParamKey1, &infoRequestIocDiagBus, textParamKey1, 1);
    if (int c = g)
        parameterInfoInit(&infoRequestIocDiagBusParamByteString, &infoRequestIocDiagBus, textParamByteString, 2);
    if (int c = g)
        requestInfoInit(&infoRequestEnterEngineeringSession, handleRequestEnterEngineeringSession, traceTextEnterEngineeringSession, textRequestEnterEngineeringSession);
    if (int c = g)
        parameterInfoInit(&infoRequestEnterEngineeringSessionParamHost, &infoRequestEnterEngineeringSession, textParamHost, 1);
    if (int c = g)
        requestInfoInit(&infoRequestExitEngineeringSession, handleRequestExitEngineeringSession, traceTextExitEngineeringSession, textRequestExitEngineeringSession);
    if (int c = g)
        parameterInfoInit(&infoRequestExitEngineeringSessionParamHost, &infoRequestExitEngineeringSession, textParamHost, 1);
    first = priority == k;
    int stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        parameterInfoFini(&infoRequestExitEngineeringSessionParamHost);
    if (int c = g)
        requestInfoFini(&infoRequestExitEngineeringSession);
    if (int c = g)
        parameterInfoFini(&infoRequestEnterEngineeringSessionParamHost);
    if (int c = g)
        requestInfoFini(&infoRequestEnterEngineeringSession);
    if (int c = g)
        parameterInfoFini(&infoRequestIocDiagBusParamByteString);
    if (int c = g)
        parameterInfoFini(&infoRequestIocDiagBusParamKey1);
    if (int c = g)
        parameterInfoFini(&infoRequestIocDiagBusParamKey0);
    if (int c = g)
        requestInfoFini(&infoRequestIocDiagBus);
    if (int c = g)
        requestInfoFini(&infoGetVisibleSystemLanguages);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteStringSetParamByteString3);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        parameterInfoFini(&infoRequestWriteStringSetParamByteString2);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteStringSetParamByteString1);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteStringSetParamByteString0);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteStringSetParamCount);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteStringSetParamSisID3);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteStringSetParamSisID2);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteStringSetParamSisID1);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteStringSetParamSisID0);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteStringSetParamNameSpace1);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteStringSetParamNameSpace0);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        requestInfoFini(&infoRequestWriteStringSet);
    if (int c = g)
        parameterInfoFini(&infoRequestReadStringSetParamCount);
    if (int c = g)
        parameterInfoFini(&infoRequestReadStringSetParamSisID3);
    if (int c = g)
        parameterInfoFini(&infoRequestReadStringSetParamSisID2);
    if (int c = g)
        parameterInfoFini(&infoRequestReadStringSetParamSisID1);
    if (int c = g)
        parameterInfoFini(&infoRequestReadStringSetParamSisID0);
    if (int c = g)
        parameterInfoFini(&infoRequestReadStringSetParamNameSpace1);
    if (int c = g)
        parameterInfoFini(&infoRequestReadStringSetParamNameSpace0);
    if (int c = g)
        requestInfoFini(&infoRequestReadStringSet);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteIntSetParamInt3);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        parameterInfoFini(&infoRequestWriteIntSetParamInt2);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteIntSetParamInt1);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteIntSetParamInt0);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteIntSetParamCount);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteIntSetParamSisID3);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteIntSetParamSisID2);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteIntSetParamSisID1);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteIntSetParamSisID0);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteIntSetParamNameSpace1);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteIntSetParamNameSpace0);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        requestInfoFini(&infoRequestWriteIntSet);
    if (int c = g)
        parameterInfoFini(&infoRequestReadIntSetParamCount);
    if (int c = g)
        parameterInfoFini(&infoRequestReadIntSetParamSisID3);
    if (int c = g)
        parameterInfoFini(&infoRequestReadIntSetParamSisID2);
    if (int c = g)
        parameterInfoFini(&infoRequestReadIntSetParamSisID1);
    if (int c = g)
        parameterInfoFini(&infoRequestReadIntSetParamSisID0);
    if (int c = g)
        parameterInfoFini(&infoRequestReadIntSetParamNameSpace1);
    if (int c = g)
        parameterInfoFini(&infoRequestReadIntSetParamNameSpace0);
    if (int c = g)
        requestInfoFini(&infoRequestReadIntSet);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteStringParamByteString);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        parameterInfoFini(&infoRequestWriteStringParamSisID3);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteStringParamSisID2);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteStringParamSisID1);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteStringParamSisID0);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteStringParamNameSpace1);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteStringParamNameSpace0);
    if (int c = g)
        requestInfoFini(&infoRequestWriteString);
    if (int c = g)
        parameterInfoFini(&infoRequestReadStringParamSisID3);
    if (int c = g)
        parameterInfoFini(&infoRequestReadStringParamSisID2);
    if (int c = g)
        parameterInfoFini(&infoRequestReadStringParamSisID1);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        parameterInfoFini(&infoRequestReadStringParamSisID0);
    if (int c = g)
        parameterInfoFini(&infoRequestReadStringParamNameSpace1);
    if (int c = g)
        parameterInfoFini(&infoRequestReadStringParamNameSpace0);
    if (int c = g)
        requestInfoFini(&infoRequestReadString);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteArrayParamByteString);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteArrayParamSisID3);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteArrayParamSisID2);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteArrayParamSisID1);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteArrayParamSisID0);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteArrayParamNameSpace1);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        parameterInfoFini(&infoRequestWriteArrayParamNameSpace0);
    if (int c = g)
        requestInfoFini(&infoRequestWriteArray);
    if (int c = g)
        parameterInfoFini(&infoRequestReadArrayParamSisID3);
    if (int c = g)
        parameterInfoFini(&infoRequestReadArrayParamSisID2);
    if (int c = g)
        parameterInfoFini(&infoRequestReadArrayParamSisID1);
    if (int c = g)
        parameterInfoFini(&infoRequestReadArrayParamSisID0);
    if (int c = g)
        parameterInfoFini(&infoRequestReadArrayParamNameSpace1);
    if (int c = g)
        parameterInfoFini(&infoRequestReadArrayParamNameSpace0);
    if (int c = g)
        requestInfoFini(&infoRequestReadArray);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteBufferParamByteString);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        parameterInfoFini(&infoRequestWriteBufferParamSisID3);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteBufferParamSisID2);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteBufferParamSisID1);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteBufferParamSisID0);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteBufferParamNameSpace1);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteBufferParamNameSpace0);
    if (int c = g)
        requestInfoFini(&infoRequestWriteBuffer);
    if (int c = g)
        parameterInfoFini(&infoRequestReadBufferParamSisID3);
    if (int c = g)
        parameterInfoFini(&infoRequestReadBufferParamSisID2);
    if (int c = g)
        parameterInfoFini(&infoRequestReadBufferParamSisID1);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        parameterInfoFini(&infoRequestReadBufferParamSisID0);
    if (int c = g)
        parameterInfoFini(&infoRequestReadBufferParamNameSpace1);
    if (int c = g)
        parameterInfoFini(&infoRequestReadBufferParamNameSpace0);
    if (int c = g)
        requestInfoFini(&infoRequestReadBuffer);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteIntParamValue);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteIntParamSisID3);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteIntParamSisID2);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteIntParamSisID1);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteIntParamSisID0);
    if (int c = g)
        parameterInfoFini(&infoRequestWriteIntParamNameSpace1);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        parameterInfoFini(&infoRequestWriteIntParamNameSpace0);
    if (int c = g)
        requestInfoFini(&infoRequestWriteInt);
    if (int c = g)
        parameterInfoFini(&infoRequestReadIntParamSisID3);
    if (int c = g)
        parameterInfoFini(&infoRequestReadIntParamSisID2);
    if (int c = g)
        parameterInfoFini(&infoRequestReadIntParamSisID1);
    if (int c = g)
        parameterInfoFini(&infoRequestReadIntParamSisID0);
    if (int c = g)
        parameterInfoFini(&infoRequestReadIntParamNameSpace1);
    if (int c = g)
        parameterInfoFini(&infoRequestReadIntParamNameSpace0);
    if (int c = g)
        requestInfoFini(&infoRequestReadInt);
    if (int c = g)
        traceInfoFini(&traceCPersistenceNotificationConsumerProcessEventInternal);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceCPersistenceNotificationConsumerProcessEventExternal);
    if (int c = g)
        traceInfoFini(&traceCPersistencePresCtrlProcessEventPersistence);
    if (int c = g)
        traceInfoFini(&traceCPersistencePresCtrlGetVisibleSystemLanguages);
    if (int c = g)
        traceInfoFini(&traceCPersistencePresCtrlRequestExitEngineeringSession);
    if (int c = g)
        traceInfoFini(&traceCPersistencePresCtrlRequestEnterEngineeringSession);
    if (int c = g)
        traceInfoFini(&traceCPersistencePresCtrlRequestIocDiagBus);
    if (int c = g)
        traceInfoFini(&traceCPersistencePresCtrlRequestRemoveNotification);
    if (int c = g)
        traceInfoFini(&traceCPersistencePresCtrlRequestAddNotification);
    if (int c = g)
        traceInfoFini(&traceCPersistencePresCtrlRequestReadStringSet);
    if (int c = g)
        traceInfoFini(&traceCPersistencePresCtrlRequestWriteStringSet);
    first = priority == k;
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceCPersistencePresCtrlRequestReadIntSet);
    if (int c = g)
        traceInfoFini(&traceCPersistencePresCtrlRequestWriteIntSet);
    if (int c = g)
        traceInfoFini(&traceCPersistencePresCtrlRequestReadArray);
    if (int c = g)
        traceInfoFini(&traceCPersistencePresCtrlRequestWriteArray);
    if (int c = g)
        traceInfoFini(&traceCPersistencePresCtrlRequestReadString);
    if (int c = g)
        traceInfoFini(&traceCPersistencePresCtrlRequestWriteString);
    if (int c = g)
        traceInfoFini(&traceCPersistencePresCtrlRequestReadBuffer);
    if (int c = g)
        traceInfoFini(&traceCPersistencePresCtrlRequestWriteBuffer);
    if (int c = g)
        traceInfoFini(&traceCPersistencePresCtrlRequestReadInt);
    if (int c = g)
        traceInfoFini(&traceCPersistencePresCtrlRequestWriteInt);
}
