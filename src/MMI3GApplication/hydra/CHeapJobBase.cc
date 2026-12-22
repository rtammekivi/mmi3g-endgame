/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
#include "CHeapJobBase.h"
#include "CMutex.h"
#include "CGnTrace.h"

extern CMutex jobWaiterMutex __asm__("d_09a6c190");
extern int jobWaiterCount __asm__("d_09a6c1b0");
extern CHeapAbstractJobWaiter *jobWaiters[] __asm__("d_09a6c1b4");
extern const CGnTraceContext traceFreeJob __asm__("d_093df39c");
extern const CGnTraceContext traceWaitJob __asm__("d_093df3a8");
extern const char s_notFree[] __asm__("s_093df2d8");
extern const char s_alreadyFree[] __asm__("s_093df2e4");
extern const char s_false[] __asm__("s_093df368");
extern const char s_noJobWaiter[] __asm__("s_093df370");

void CHeapJobBase::freeJob()
{
    CGnTraceScope trace(&traceFreeJob);
    if (m_isFree)
        GN_ASSERT(&traceFreeJob, GnError, 75, s_notFree, (s_alreadyFree));
    m_isFree = 1;
}

bool CHeapJobBase::waitJob(CMutex *unlockBefore)
{
    CGnTraceScope trace(&traceWaitJob);
    int threadId = getHeapThreadId();
    jobWaiterMutex.lock();
    int i;
    for (i = 0; i < jobWaiterCount; i++) {
        if (jobWaiters[i]->m_threadId == threadId)
            break;
    }
    jobWaiterMutex.unlock();
    if (i < jobWaiterCount && m_waiterAmount < CHeapAbstractJobWaiter::MaximumWaiterAmount) {
        m_waiters[m_waiterAmount++] = jobWaiters[i];
        return jobWaiters[i]->wait(m_jobId, unlockBefore);
    }
    GN_ASSERT(&traceWaitJob, GnError, 67, s_false, (s_noJobWaiter));
    if (unlockBefore)
        unlockBefore->unlock();
    return false;
}

void CHeapJobBase::finish(int error)
{
    for (int i = 0; i < m_waiterAmount; i++)
        m_waiters[i]->finish(m_jobId, error);
}
