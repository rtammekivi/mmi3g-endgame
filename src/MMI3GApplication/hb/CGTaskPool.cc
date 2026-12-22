/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "CGHydraContainerServer.h"

int pthread_mutex_lock(int *mutex) __asm__("FUN_0804c770");
int pthread_mutex_unlock(int *mutex) __asm__("FUN_0804bd28");
int hbCancelThread(unsigned short id) __asm__("FUN_080836a4");
extern const CGTraceInfo traceAddTask __asm__("d_093dc6bc");
extern const CGTraceInfo traceStopThreads __asm__("d_093dc74c");
extern const char conditionTaskAmount[] __asm__("s_093db78c");
extern const char msgTooManyTasks[] __asm__("s_093db7ac");

class CGTask;

class CGTaskThread {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual int wakeup();
};

class CGTaskPool {
public:
    int add(CGTask *task) __asm__("FUN_080aee8c");

private:
    int m_0;
    int m_mutex[6];
    CGTaskThread *m_waiting[4];
    int m_waitingAmount;
    CGTask *m_tasks[256];
    unsigned m_taskAmount;
};

int CGTaskPool::add(CGTask *task)
{
    CGTraceScope scope(&traceAddTask);
    pthread_mutex_lock(m_mutex);
    if (m_taskAmount >= 256) {
        if (cgTraceLog && cgTraceLog->isEnabled(CGTRACE_WARNING)) {
            CGTraceCheck check(&traceAddTask, CGTRACE_WARNING, 413, conditionTaskAmount);
            check.log(msgTooManyTasks);
        }
        pthread_mutex_unlock(m_mutex);
        return 0;
    }
    m_tasks[m_taskAmount++] = task;
    if (m_waitingAmount) {
        m_waitingAmount--;
        m_waiting[m_waitingAmount]->wakeup();
        m_waiting[m_waitingAmount] = 0;
    }
    pthread_mutex_unlock(m_mutex);
    return 1;
}

class CGThreadGroup {
public:
    virtual ~CGThreadGroup();
    void stop() __asm__("FUN_080afed0");

private:
    int m_4[3];
    unsigned short m_threads[4];
    unsigned m_threadAmount;
};

void CGThreadGroup::stop()
{
    CGTraceScope scope(&traceStopThreads);
    for (unsigned i = 0; i < m_threadAmount; i++)
        hbCancelThread(m_threads[i]);
    delete this;
}
