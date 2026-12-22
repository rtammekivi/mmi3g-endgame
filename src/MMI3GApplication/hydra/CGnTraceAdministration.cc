/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN22CGnTraceAdministrationC2Ev=0x080b5860 _ZTV22CGnTraceAdministration=0x093de580 memcpy=0x08049910 memset=0x0804b7cc _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#include "CGnTrace.h"
#include "CGnSystem.h"

enum { InvalidKey = 0xffffffff };

struct CGnThreadStorage {
    int m_0[10];
    unsigned m_keyAmount;
    void **m_keyData;
};

extern "C" CGnThreadStorage *getThreadStorage() __asm__("FUN_0804a908");
extern "C" int pthread_key_create(unsigned *key, void (*destructor)(void *)) __asm__("FUN_0804ac50");
extern "C" int pthread_setspecific(unsigned key, const void *value) __asm__("FUN_0804d244");

extern volatile unsigned traceLock __asm__("d_09a318dc");
extern int traceUsers __asm__("d_09a318d8");
extern unsigned threadInfoKey __asm__("d_09a318d0");

CGnTraceAdministration *getLogTraceAdministration() __asm__("FUN_080b60e4");

void openTrace()
{
    lockSpin(&traceLock);
    if (traceUsers == 0) {
        openClock();
        gnTrace = getLogTraceAdministration();
    }
    traceUsers++;
    unlockSpin(&traceLock);
}

void closeTrace()
{
    lockSpin(&traceLock);
    if (--traceUsers == 0) {
        delete gnTrace;
        gnTrace = 0;
        closeClock();
    }
    unlockSpin(&traceLock);
}

inline void createThreadInfoKey()
{
    if (threadInfoKey == InvalidKey) {
        unsigned key;
        threadInfoKey = pthread_key_create(&key, 0) == 0 ? key : (unsigned)InvalidKey;
        if (threadInfoKey == InvalidKey)
            suspendProcess(-1);
    }
}

CGnTraceAdministration::CGnTraceAdministration()
{
    createThreadInfoKey();
}

CGnThreadInfo *createThreadInfo() __asm__("FUN_080b5930");

CGnThreadInfo *createThreadInfo()
{
    createThreadInfoKey();
    CGnThreadInfo *info = new CGnThreadInfo();
    info->m_processId = getProcessId();
    info->m_threadId = getThreadId();
    info->m_clock = getThreadClock();
    info->m_c = 0;
    info->m_10 = 0;
    if (pthread_setspecific(threadInfoKey, info) != 0) {
        delete info;
        suspendProcess(-1);
    }
    return info;
}


inline CGnThreadInfo *getThreadInfo()
{
    unsigned key = threadInfoKey;
    CGnThreadStorage *storage = getThreadStorage();
    void *info;
    if (key < storage->m_keyAmount && (info = storage->m_keyData[key]) != 0)
        return (CGnThreadInfo *)info;
    return createThreadInfo();
}

void printMessage(const CGnTraceMessage &message, const char *format, __builtin_va_list arguments)
    __asm__("FUN_080b59e0");
void printAssert(const CGnTraceAssert &assertion, const char *format, __builtin_va_list arguments)
    __asm__("FUN_080b5a78");

void printMessage(const CGnTraceMessage &message, const char *format, __builtin_va_list arguments)
{
    if (gnTrace) {
        double time = getSeconds();
        CGnThreadInfo *info = getThreadInfo();
        gnTrace->trace(time, message, info, format, arguments);
    }
}

void printAssert(const CGnTraceAssert &assertion, const char *format, __builtin_va_list arguments)
{
    if (gnTrace) {
        double time = getSeconds();
        CGnThreadInfo *info = getThreadInfo();
        gnTrace->traceAssert(time, assertion, info, format, arguments);
    }
    if (assertion.m_level & GnFatal)
        suspendProcess(-1);
}

void CGnTraceMessage::print(const char *format, ...) const
{
    __builtin_va_list arguments;
    __builtin_va_start(arguments, format);
    printMessage(*this, format, arguments);
}

void CGnTraceAssert::print(const char *format, ...) const
{
    __builtin_va_list arguments;
    __builtin_va_start(arguments, format);
    printAssert(*this, format, arguments);
}
