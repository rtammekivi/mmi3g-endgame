/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _ZN22CHeapAbstractJobWaiterC2Ei=0x080b8a14 _ZTV22CHeapAbstractJobWaiter=0x093df810 */
#include "CHeapAbstractJobWaiter.h"
#include "CHeapLock.h"
#include "CGnTrace.h"

extern CMutex jobWaiterMutex __asm__("d_09a6c190");
extern int jobWaiterCount __asm__("d_09a6c1b0");
extern CHeapAbstractJobWaiter *jobWaiters[] __asm__("d_09a6c1b4");
extern const CGnTraceContext traceWait __asm__("d_093df904");
extern const char s_waitJobAmountInRange[] __asm__("s_093df8b0");
extern const char s_tooManyJobs[] __asm__("s_093df8d0");

int CHeapAbstractJobWaiter::registerWaiter()
{
    CHeapLock lock(jobWaiterMutex);
    if (jobWaiterCount >= MaximumWaiterAmount)
        return -2;
    int threadId = getHeapThreadId();
    if (!threadId)
        return -100;
    for (int i = 0; i < jobWaiterCount; i++) {
        if (threadId == jobWaiters[i]->m_threadId)
            return -1;
    }
    jobWaiters[jobWaiterCount++] = this;
    return 0;
}

bool CHeapAbstractJobWaiter::unregisterWaiter()
{
    jobWaiterMutex.lock();
    for (int i = 0; i < jobWaiterCount; i++) {
        if (jobWaiters[i] == this) {
            jobWaiterCount--;
            for (; i < jobWaiterCount; i++)
                jobWaiters[i] = jobWaiters[i + 1];
            jobWaiters[i] = 0;
            jobWaiterMutex.unlock();
            return true;
        }
    }
    jobWaiterMutex.unlock();
    return false;
}

CHeapAbstractJobWaiter::CHeapAbstractJobWaiter(int threadId) : m_error(0), m_threadId(threadId), m_jobAmount(0)
{
    for (int i = 0; i < MaximumJobAmount; i++)
        m_jobs[i] = 0;
}

bool CHeapAbstractJobWaiter::isWaiting(unsigned jobId) const
{
    for (int i = 0; i < m_jobAmount; i++) {
        if (m_jobs[i] == jobId)
            return true;
    }
    return false;
}

bool CHeapAbstractJobWaiter::wait(unsigned jobId, CMutex *unlockBefore)
{
    CGnTraceScope trace(&traceWait);
    if (m_jobAmount >= MaximumJobAmount) {
        GN_ASSERT(&traceWait, GnError, 43, s_waitJobAmountInRange, (s_tooManyJobs, m_jobAmount, MaximumJobAmount));
        return false;
    }
    m_jobs[m_jobAmount++] = jobId;
    if (unlockBefore)
        unlockBefore->unlock();
    do {
        if (!waitSignal(jobId))
            return false;
    } while (isWaiting(jobId));
    return true;
}

void CHeapAbstractJobWaiter::finish(unsigned jobId, int error)
{
    m_error = error;
    for (int i = 0; i < m_jobAmount; i++) {
        if (m_jobs[i] == jobId) {
            m_jobAmount--;
            int j;
            for (j = i; j < m_jobAmount; j++)
                m_jobs[j] = m_jobs[j + 1];
            m_jobs[j] = 0;
            break;
        }
    }
    signal(jobId);
}
