/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

struct CHBMutex;
struct CDSIExceptionMap;

extern const CHBTraceInfo s_constructorTrace __asm__("d_09cf5f38");
extern const char s_constructor[] __asm__("s_095d4428");
extern const CHBTraceInfo s_addCurrentThreadTrace __asm__("d_09cf5f2c");
extern const char s_addCurrentThread[] __asm__("s_095d4454");
extern const CHBTraceInfo s_identifierTrace __asm__("d_09cf5f20");
extern const char s_identifier[] __asm__("s_095d4484");
extern const CHBTraceInfo s_removeCurrentThreadTrace __asm__("d_09cf5f14");
extern const char s_removeCurrentThread[] __asm__("s_095d44bc");
extern const CHBTraceInfo s_exceptionTrace __asm__("d_09cf5f08");
extern const char s_exception[] __asm__("s_095d44f0");
extern const CHBTraceInfo s_setExceptionTrace __asm__("d_09cf5efc");
extern const char s_setException[] __asm__("s_095d4528");
extern const CHBTraceInfo s_clearExceptionTrace __asm__("d_09cf5ef0");
extern const char s_clearException[] __asm__("s_095d4560");
extern const CHBTraceInfo s_threadInfoIndexTrace __asm__("d_09cf5ee4");
extern const char s_threadInfoIndex[] __asm__("s_095d459c");
extern const CHBTraceInfo s_dumpTrace __asm__("d_09cf5ed8");
extern const char s_dump[] __asm__("s_095d45cc");
extern const CHBTraceInfo s_errorCodeTextTrace __asm__("d_09cf5ecc");
extern const char s_errorCodeText[] __asm__("s_095d45f0");
extern CDSIExceptionMap s_exceptionMap __asm__("d_09cf5e04");
extern CHBMutex s_mapMutex __asm__("d_09cf5dfc");

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void createExceptionMap(CDSIExceptionMap *map) __asm__("FUN_086fb584");
void createMutex(CHBMutex *mutex) __asm__("FUN_08081b74");
void destroyMutex(CHBMutex *mutex) __asm__("FUN_08081b8c");
void initExceptionMap(int initialize, int priority) __asm__("FUN_086fb9b0");

void initExceptionMap(int initialize, int priority)
{
    int k = 0xffff;
    int isActive;
    int isLast;
    isActive = priority == k && initialize == 1;
    if (int c = isActive)
        traceInfoInit(&s_constructorTrace, s_constructor);
    if (int c = isActive)
        traceInfoInit(&s_addCurrentThreadTrace, s_addCurrentThread);
    if (int c = isActive)
        traceInfoInit(&s_identifierTrace, s_identifier);
    if (int c = isActive)
        traceInfoInit(&s_removeCurrentThreadTrace, s_removeCurrentThread);
    if (int c = isActive)
        traceInfoInit(&s_exceptionTrace, s_exception);
    if (int c = isActive)
        traceInfoInit(&s_setExceptionTrace, s_setException);
    if (int c = isActive)
        traceInfoInit(&s_clearExceptionTrace, s_clearException);
    if (int c = isActive)
        traceInfoInit(&s_threadInfoIndexTrace, s_threadInfoIndex);
    if (int c = isActive)
        traceInfoInit(&s_dumpTrace, s_dump);
    if (int c = isActive)
        traceInfoInit(&s_errorCodeTextTrace, s_errorCodeText);
    isActive = priority == k && initialize == 1;
    if (int c = isActive)
        createExceptionMap(&s_exceptionMap);
    if (int c = isActive)
        createMutex(&s_mapMutex);
    isActive = priority == k && initialize == 0;
    if (int c = isActive)
        destroyMutex(&s_mapMutex);
    if (int c = isActive)
        traceInfoFini(&s_errorCodeTextTrace);
    if (int c = isActive)
        traceInfoFini(&s_dumpTrace);
    if (int c = isActive)
        traceInfoFini(&s_threadInfoIndexTrace);
    if (int c = isActive)
        traceInfoFini(&s_clearExceptionTrace);
    if (int c = isActive)
        traceInfoFini(&s_setExceptionTrace);
    if (int c = isActive)
        traceInfoFini(&s_exceptionTrace);
    if (int c = isActive)
        traceInfoFini(&s_removeCurrentThreadTrace);
    isLast = priority == k && initialize == 0;
    if (int c = isLast)
        traceInfoFini(&s_identifierTrace);
    if (int c = isLast)
        traceInfoFini(&s_addCurrentThreadTrace);
    isActive = priority == k && initialize == 0;
    if (int c = isActive)
        traceInfoFini(&s_constructorTrace);
}
