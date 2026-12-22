/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN6CMutexC1EPKc=0x080b63fc _ZN6CMutexD1Ev=0x080b6618 _ZN6CMutexD0Ev=0x080b66b4 _ZTV6CMutex=0x093de87c _ZdlPv=0x0807e414 */
#include "CMutex.h"
#include "CGnSystem.h"
#include "CGnTrace.h"

enum { InvalidThread = -1, MutexTableSize = 256 };

struct CGnMutexAttributes {
    int m_0[8];
};

extern "C" int pthread_mutexattr_init(CGnMutexAttributes *attributes) __asm__("FUN_0804c444");
extern "C" int pthread_mutexattr_setrecursive(CGnMutexAttributes *attributes, int recursive) __asm__("FUN_0804c4ec");
extern "C" int pthread_mutexattr_destroy(CGnMutexAttributes *attributes) __asm__("FUN_08049a0c");
extern "C" int pthread_mutex_init(CGnNativeMutex *mutex, const CGnMutexAttributes *attributes) __asm__("FUN_0804cbb4");
extern "C" int pthread_mutex_destroy(CGnNativeMutex *mutex) __asm__("FUN_0804c6c8");
extern "C" int pthread_mutex_lock(CGnNativeMutex *mutex) __asm__("FUN_0804c770");
extern "C" int pthread_mutex_unlock(CGnNativeMutex *mutex) __asm__("FUN_0804bd28");

extern volatile unsigned mutexTableLock __asm__("d_09a318e8");
extern int mutexTableCount __asm__("d_09a318e4");
extern CMutex *mutexTable[MutexTableSize] __asm__("d_09a6bd10");

extern const CGnTraceContext traceCreate __asm__("d_093deb64");
extern const CGnTraceContext traceAttributeInitialized __asm__("d_093deb70");
extern const CGnTraceContext traceRecursive __asm__("d_093deb7c");
extern const CGnTraceContext traceInitialized __asm__("d_093deb88");
extern const CGnTraceContext traceAttributeDestroyed __asm__("d_093deb94");
extern const CGnTraceContext traceDestroy __asm__("d_093deba0");
extern const CGnTraceContext traceLockName __asm__("d_093debac");
extern const CGnTraceContext traceLocked __asm__("d_093debb8");
extern const CGnTraceContext traceLockThread __asm__("d_093debc4");
extern const CGnTraceContext traceUnlockName __asm__("d_093debd0");
extern const CGnTraceContext traceUnlockThread __asm__("d_093debdc");
extern const CGnTraceContext traceUnlockCounter __asm__("d_093debe8");
extern const char s_create[] __asm__("s_093de8ec");
extern const char s_statusOk[] __asm__("s_093de904");
extern const char s_attributeFailed[] __asm__("s_093de914");
extern const char s_recursiveFailed[] __asm__("s_093de944");
extern const char s_initializationFailed[] __asm__("s_093de964");
extern const char s_finalizationFailed[] __asm__("s_093de988");
extern const char s_destroy[] __asm__("s_093de9c4");
extern const char s_nameUnchanged[] __asm__("s_093de9dc");
extern const char s_nameRubbish[] __asm__("s_093de9f4");
extern const char s_notLocked[] __asm__("s_093dea20");
extern const char s_threadValid[] __asm__("s_093dea54");
extern const char s_falseLock[] __asm__("s_093dea88");
extern const char s_threadCurrent[] __asm__("s_093deadc");
extern const char s_falseUnlock[] __asm__("s_093deafc");
extern const char s_counterValid[] __asm__("s_093deb2c");
extern const char s_moreUnlocks[] __asm__("s_093deb40");

CMutex::CMutex(const char *name) : m_name(name), m_threadId(InvalidThread), m_lockCounter(0), m_copyOfName(name)
{
    CGnTraceScope trace(&traceCreate);
    GN_TRACE(&traceCreate, GnInfo, (s_create, name, this));
    CGnMutexAttributes attributes;
    int status = pthread_mutexattr_init(&attributes);
    GN_LIGHT_ASSERT(status == 0, &traceAttributeInitialized, GnFatal, 104, s_statusOk, (s_attributeFailed, m_name, status));
    status = pthread_mutexattr_setrecursive(&attributes, 2);
    GN_LIGHT_ASSERT(status == 0, &traceRecursive, GnFatal, 111, s_statusOk, (s_recursiveFailed, m_name, status));
    status = pthread_mutex_init(&m_mutex, &attributes);
    GN_LIGHT_ASSERT(status == 0, &traceInitialized, GnFatal, 118, s_statusOk, (s_initializationFailed, m_name, status));
    status = pthread_mutexattr_destroy(&attributes);
    GN_LIGHT_ASSERT(status == 0, &traceAttributeDestroyed, GnFatal, 125, s_statusOk,
                 (s_finalizationFailed, m_name, status));
    lockSpin(&mutexTableLock);
    m_index = mutexTableCount++ & (MutexTableSize - 1);
    mutexTable[m_index] = this;
    unlockSpin(&mutexTableLock);
}

CMutex::~CMutex()
{
    CGnTraceScope trace(&traceDestroy);
    GN_TRACE(&traceDestroy, GnInfo, (s_destroy, m_name, this));
    pthread_mutex_destroy(&m_mutex);
    m_threadId = InvalidThread;
    m_lockCounter = 0;
    lockSpin(&mutexTableLock);
    if (mutexTable[m_index] == this)
        mutexTable[m_index] = 0;
    unlockSpin(&mutexTableLock);
}

void CMutex::lock()
{
    int thread = getThreadId();
    GN_LIGHT_ASSERT(m_name == m_copyOfName, &traceLockName, GnFatal, 200, s_nameUnchanged,
                 (s_nameRubbish, this, m_name, m_copyOfName));
    int status = pthread_mutex_lock(&m_mutex);
    GN_LIGHT_ASSERT(status == 0, &traceLocked, GnFatal, 236, s_statusOk, (s_notLocked, m_name, thread, status));
    if (!(m_threadId == InvalidThread || m_threadId == thread))
        GN_LIGHT_ASSERT(m_threadId == InvalidThread || m_threadId == thread, &traceLockThread, GnFatal, 282, s_threadValid,
                     (s_falseLock, m_name, thread, m_threadId));
    m_threadId = thread;
    m_lockCounter++;
}

void CMutex::unlock()
{
    int thread = getThreadId();
    GN_LIGHT_ASSERT(m_name == m_copyOfName, &traceUnlockName, GnFatal, 321, s_nameUnchanged,
                 (s_nameRubbish, this, m_name, m_copyOfName));
    GN_LIGHT_ASSERT(m_threadId == thread, &traceUnlockThread, GnError, 333, s_threadCurrent,
                 (s_falseUnlock, m_name, thread, m_threadId));
    if (--m_lockCounter < 0) {
        GN_LIGHT_ASSERT(m_lockCounter >= 0, &traceUnlockCounter, GnError, 340, s_counterValid, (s_moreUnlocks, m_name));
        m_lockCounter = 0;
    }
    if (m_lockCounter == 0)
        m_threadId = InvalidThread;
    pthread_mutex_unlock(&m_mutex);
}
