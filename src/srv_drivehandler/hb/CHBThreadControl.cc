/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBEventD1Ev=0x0805ae70 _ZN8CHBMutexC1Ev=0x080583ac _ZN8CHBMutexD1Ev=0x080583c4 _ZN17CHBThreadIdentityC1ERK17CHBThreadSettingst=0x080597e8 _ZN15CHBCleanupStackD1Ev=0x0805b188 _ZN23CHBThreadWatchdogClientD1Ev=0x0805e354 _ZN7CHBWDogD1Ev=0x0805ea64 _ZN9CHBThreadD1Ev=0x08059b2c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c _ZN16CHBThreadManagerC1EP9CHBThreadPKciiP10CHBChanneliiP16CHBThreadFactory=0x0805e76c _ZN16CHBThreadManagerD1Ev=0x0805e7b0 _ZdlPv=0x08054dcc _ZN8CHBEventC1Eii=0x0805ae2c _ZN15CHBCleanupStackC1Ev=0x0805b0e8 _ZN23CHBThreadWatchdogClientC1EP9CHBThreadi=0x0805e320 _ZN7CHBWDogC1EP10CHBChanneliP23CHBThreadWatchdogClientij=0x0805e9c8 _ZN9CHBThreadC1EPKcRK17CHBThreadSettingsiP10CHBChannelRKiijit=0x080599d0 */
#include "CHBThread.h"
#include "CHBTrace.h"
#include "CHBThreadInfoVector.h"

extern "C" {
void *memcpy(void *to, const void *from, unsigned size);
void *memset(void *data, int value, unsigned size);
char *strncpy(char *to, const char *from, unsigned size);
}
int hbStartWatchdogs(int configuration) __asm__("FUN_0805e9a8");
int hbStopWatchdogs() __asm__("FUN_0805e9b8");
void hbDetachThread(int thread) __asm__("FUN_08057988");
void hbLogError(int channel, int level, int error, const char *text) __asm__("FUN_080564c0");

extern const char *const s_threadTag __asm__("d_0807fad4");
extern const CHBTraceInfo runThreadTrace __asm__("d_0808072c");
extern const char threadFile[] __asm__("s_08077aac");
extern const char messageStarting[] __asm__("s_08077abc");
extern const char messageSetCurrent[] __asm__("s_08077ad8");
extern const char unknownProcessName[] __asm__("s_08077b1c");

int hbSetThreadPriority(int priority, unsigned short id) __asm__("FUN_08059f8c");
int hbStartThreads(const CHBThreadStartup *startup) __asm__("FUN_0805a078");
int hbStopThreads() __asm__("FUN_0805a21c");
void hbRunThread(CHBThreadStart *start) __asm__("FUN_0805a33c");
int hbGetThreadInfos(CHBThreadInfo *infos, int count) __asm__("FUN_0805a5a8");
int hbGetThreadInfo(unsigned short id, CHBThreadInfo &info) __asm__("FUN_0805a628");

inline int remaining(void **slot, void **end, CHBThreadLocalBase *local)
{
    int result = slot != end && local != 0;
    return result;
}

CHBThreadIdentity::CHBThreadIdentity(const CHBThreadSettings &settings, unsigned short id)
    : m_id(id), m_watchdogTime(settings.m_watchdogTime), m_priority(settings.m_priority), m_stackSize(settings.m_stackSize),
      m_16(settings.m_12), m_18(settings.m_14)
{
}

CHBThread::CHBThread(const char *name, const CHBThreadSettings &settings, int pulse, CHBChannel *const channel, const int &action,
                     int watched, unsigned percent, int processId, unsigned short id)
    : m_next(0), m_exit(0, 0), m_started(0), m_tid(0), m_processId(hbGetPid()), m_nodeId(processId),
      m_creatorId(INVALID_THREAD_ID), m_finished(0), m_pulse(pulse), m_channel(channel), m_runnable(0),
      m_identity(settings, id), m_id(id), m_settings(settings), m_watchdogClient(this, action),
      m_watchdog(channel, pulse, &m_watchdogClient, watched ? settings.m_watchdogTime : 0, percent), m_hasPriority(0)
{
    memcpy(m_tag, s_threadTag, sizeof m_tag);
    memset(m_name, 0, sizeof m_name);
    strncpy(m_name, name, sizeof m_name - 1);
    CHBThread *creator = hbCurrentThread();
    if (creator != 0)
        m_creatorId = creator->m_id;
}

CHBThread::~CHBThread()
{
    if (m_tid != 0)
        hbDetachThread(m_tid);
    if (m_pulse != 0 && !hbCancelTimer(m_channel, m_pulse))
        hbLogSystem(0, 4, messageDestroyTimer);
    m_channel = 0;
}

int hbSetThreadPriority(int priority, unsigned short id)
{
    int result = 0;
    CHBThreadManager *manager = g_threadManager;
    if (manager != 0) {
        id = hbResolveThreadId(id);
        manager->m_lock.lock();
        CHBThread *thread = manager->find(id);
        if (thread != 0) {
            result = thread->setPriority(priority);
            if (result != 0)
                thread->m_hasPriority = 0;
        }
        manager->m_lock.unlock();
    }
    return result;
}

int hbStartThreads(const CHBThreadStartup *startup)
{
    int result = 0;
    if (g_threadManager == 0 && startup->m_channel != 0 && startup->m_factory != 0) {
        if (hbCreateThreadKey() && hbInstallWatchdogSignal() && hbStartWatchdogs(startup->m_8)) {
            g_threadsStarted = 1;
            CHBThread *thread = hbCreateThreadObject(startup->m_name, startup->m_channel, -1, 0, 0, startup->m_processId,
                                                     startup->m_factory);
            if (thread != 0) {
                CHBThreadManager *manager = new CHBThreadManager(thread, startup->m_processName, startup->m_action,
                                                                 startup->m_percent, startup->m_channel, startup->m_watched,
                                                                 startup->m_processId, startup->m_factory);
                if (manager != 0) {
                    g_threadManager = manager;
                    thread->m_tid = hbThreadSelf();
                    hbSetThreadName(thread->m_name);
                    if (hbSetCurrentThread(thread) == 0) {
                        CHBThreadLocalBase *local = g_firstThreadLocal;
                        void **slot = thread->m_slots;
                        void **end = slot + g_threadSlots;
                        while (remaining(slot, end, local)) {
                            local->create(slot++);
                            local = local->m_next;
                        }
                        result = 1;
                    } else {
                        g_threadManager->~CHBThreadManager();
                        CHBThreadManager::operator delete(g_threadManager);
                        g_threadManager = 0;
                    }
                } else
                    delete thread;
            }
        }
    }
    if (!result) {
        hbSetThreadName(0);
        hbStopWatchdogs();
        hbRemoveWatchdogSignal();
        hbDeleteThreadKey();
        g_threadsStarted = 0;
    }
    return result;
}

int hbStopThreads()
{
    int result = 0;
    CHBThreadManager *manager = g_threadManager;
    g_threadManager = 0;
    if (manager != 0) {
        CHBThreadLocalBase *local = g_lastThreadLocal;
        void **begin = manager->m_main->m_slots;
        void **slot = begin + g_threadSlots;
        while (remaining(slot, begin, local)) {
            local->destroy(--slot);
            local = local->m_previous;
        }
        result = hbSetCurrentThread(0) == 0;
        delete manager;
        hbDeleteThreadKey();
        if (!hbStopWatchdogs())
            result = 0;
        if (!hbRemoveWatchdogSignal())
            result = 0;
    }
    hbSetThreadName(0);
    return result;
}

void hbRunThread(CHBThreadStart *start)
{
    CHBThread *thread;
    if (start == 0 || (thread = start->m_thread) == 0)
        hbAssertFailed(236, threadFile);
    else {
        int error = hbSetCurrentThread(thread);
        hbSetThreadName(thread->m_name);
        if (error == 0) {
            CHBThreadLocalBase *local = g_firstThreadLocal;
            void **slot = thread->m_slots;
            void **end = slot + g_threadSlots;
            while (remaining(slot, end, local)) {
                local->create(slot++);
                local = local->m_next;
            }
            if (slot != end)
                hbAssertFailed(258, threadFile);
            if (local != 0)
                hbAssertFailed(259, threadFile);
            CHBTrace trace(&runThreadTrace);
            trace.info(messageStarting, thread->name());
            start->m_entry(start->m_argument, thread);
            void **begin = thread->m_slots;
            slot = begin + g_threadSlots;
            local = g_lastThreadLocal;
            while (remaining(slot, begin, local)) {
                local->destroy(--slot);
                local = local->m_previous;
            }
            if (slot != begin)
                hbAssertFailed(281, threadFile);
            if (local != 0)
                hbAssertFailed(282, threadFile);
            thread->destroyTimer();
        } else {
            hbLogError(0, 1, error, messageSetCurrent);
            thread->terminate();
            hbExitThread();
        }
    }
}

void CHBThread::getInfo(CHBThreadInfo &info)
{
    info.m_id = m_id;
    info.m_nodeId = m_nodeId;
    info.m_threadId = m_tid;
    info.m_processId = m_processId;
    info.m_cpuTime = cpuTime();
    info.m_processName = unknownProcessName;
    memset(info.m_name, 0, 65);
    strncpy(info.m_name, m_name, 64);
}

int hbGetThreadInfos(CHBThreadInfo *infos, int count)
{
    int result = 0;
    CHBThreadManager *manager = g_threadManager;
    if (manager != 0) {
        manager->m_lock.lock();
        if (infos == 0)
            count = 0;
        else if (count != 0) {
            manager->m_main->getInfo(*infos);
            infos->m_processName = manager->m_processName;
            infos++;
            count--;
            result = 1;
        }
        result += manager->getInfos(infos, count);
        manager->m_lock.unlock();
    }
    return result;
}

int hbGetThreadInfo(unsigned short id, CHBThreadInfo &info)
{
    unsigned short resolved = hbResolveThreadId(id);
    CHBThreadManager *manager = g_threadManager;
    int result = 0;
    if (manager != 0) {
        manager->m_lock.lock();
        result = manager->getInfo(resolved, info);
        manager->m_lock.unlock();
    }
    return result;
}
