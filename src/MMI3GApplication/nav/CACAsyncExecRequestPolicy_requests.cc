/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CJobIteratorC1ERKS_=0x08227dc8 */
#include "CJobList.h"

extern const char s_request[] __asm__("s_09423410");
extern const char s_cancelAll[] __asm__("s_0942344c");
extern const char s_cancel[] __asm__("s_09423494");
extern const char s_cancelDelete[] __asm__("s_094234d4");
extern int s_trace __asm__("d_09b9e6cc");

void traceInfo(int *trace, const char *format, ...) __asm__("FUN_08e832b0");
void yieldTask() __asm__("FUN_08e880ac");

class CJobMutex {
public:
    int acquire() __asm__("FUN_081fd0fc");
    int release() __asm__("FUN_081fd138");

    bool enter()
    {
        if (acquire() == 1)
            return true;
        return false;
    }
    void leave() { release(); }

private:
    int m_values[5];
};

class CJobSemaphore {
public:
    void post() __asm__("FUN_08e85ad8");

private:
    int m_values[2];
};

void waitSemaphore(short timeout, CJobSemaphore *semaphore) __asm__("FUN_08e85a60");

class CACAsyncExecRequestPolicy {
public:
    void execute() __asm__("FUN_08227b98");
    void request(IJob *job) __asm__("FUN_08227c94");
    void requestCancelAll() __asm__("FUN_08228014");
    void requestCancel(unsigned long id) __asm__("FUN_08228110");

private:
    void *m_vtable;
    CJobSemaphore m_semaphore;
    short m_timeout;
    CJobMutex m_mutex;
    CJobList m_jobs;
    IJob *m_current;
    int m_stopped;
};

void CACAsyncExecRequestPolicy::execute()
{
    while (!m_stopped) {
        if (!m_jobs.isEmpty()) {
            if (m_mutex.enter()) {
                if (!m_jobs.isEmpty())
                    m_current = m_jobs.popFront();
                m_mutex.leave();
            }
        } else {
            waitSemaphore(m_timeout, &m_semaphore);
        }
        if (m_current) {
            m_current->start();
            if (m_mutex.enter()) {
                switch (m_current->execute()) {
                case 3:
                case 4:
                    m_current->finish();
                    if (m_current)
                        m_current->release();
                    m_current = 0;
                    break;
                case 1:
                    m_jobs.insert(m_current);
                    m_current = 0;
                    break;
                }
                m_mutex.leave();
            }
            yieldTask();
        }
    }
}

void CACAsyncExecRequestPolicy::request(IJob *job)
{
    if (job) {
        int action = 0;
        if (__builtin_expect(m_mutex.acquire() == 1, 1)) {
            action = 1;
            bool preempt = m_current && job;
            if (preempt && m_current->getPriority() < job->getPriority()) {
                m_current->suspend();
                action = 2;
            }
            m_jobs.insert(job);
            m_mutex.release();
        }
        traceInfo(&s_trace, s_request, job ? job->getJobId() : 0, action);
        m_semaphore.post();
    }
}

void CACAsyncExecRequestPolicy::requestCancelAll()
{
    if (m_mutex.enter()) {
        if (m_current)
            m_current->cancel();
        m_mutex.leave();
    }
    while (!m_jobs.isEmpty()) {
        IJob *job = 0;
        if (m_mutex.enter()) {
            if (!m_jobs.isEmpty()) {
                CJobIterator position = m_jobs.begin();
                job = *position;
                m_jobs.erase(position);
            }
            m_mutex.leave();
            if (job) {
                traceInfo(&s_trace, s_cancelAll, this, job->getJobId());
                job->cancel();
                job->finish();
                job->release();
            }
        }
    }
}

void CACAsyncExecRequestPolicy::requestCancel(unsigned long id)
{
    int action = 0;
    IJob *job = 0;
    if (m_mutex.enter()) {
        if (m_current && id == m_current->getJobId()) {
            action = 1;
            m_current->cancel();
        } else if (!m_jobs.isEmpty()) {
            for (CJobIterator position = m_jobs.begin(); position != m_jobs.end(); ++position) {
                if (id == position->getJobId()) {
                    job = *position;
                    m_jobs.erase(position);
                    action = 2;
                    break;
                }
            }
        } else {
            action = 3;
        }
        m_mutex.leave();
    }
    traceInfo(&s_trace, s_cancel, id, action);
    if (job) {
        traceInfo(&s_trace, s_cancelDelete, id, this, job->getJobId());
        job->cancel();
        job->finish();
        job->release();
    }
}
