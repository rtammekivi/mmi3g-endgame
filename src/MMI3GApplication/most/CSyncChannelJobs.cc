/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CSyncJobListD1Ev=0x0805f374 */
#include "CGSyncSrcSRM.h"

extern const CHBTraceInfo managerInfo __asm__("d_09d7da2c");
extern const char unknownResultText[] __asm__("d_099822d4");
extern const char clearingText[] __asm__("d_0998230c");
extern const char fakingDeallocText[] __asm__("d_0998232c");
extern const char deallocText[] __asm__("d_0998235c");
extern const char fakingAllocText[] __asm__("d_09982378");
extern const char waitText[] __asm__("d_099823a8");
extern const char allocText[] __asm__("d_099823e0");
extern const char maxAllocsText[] __asm__("d_099823fc");
extern const char maxDeallocsText[] __asm__("d_09982428");
extern const char lockedText[] __asm__("d_09982458");
extern const char deallocDoneText[] __asm__("d_0998248c");
extern const char deallocDoneNoJobText[] __asm__("d_099824c8");
extern const char mustNotHappenText[] __asm__("d_09982500");
extern const char deallocFailedText[] __asm__("d_0998252c");
extern const char deallocFailedNoJobText[] __asm__("d_09982564");
extern const char deallocUnknownText[] __asm__("d_09982598");
extern const char allocDoneText[] __asm__("d_099825d0");
extern const char allocDoneNoJobText[] __asm__("d_09982608");
extern const char allocFaultyText[] __asm__("d_0998263c");
extern const char allocFaultyNoJobText[] __asm__("d_09982684");
extern const char allocFailedText[] __asm__("d_099826c4");
extern const char allocFailedNoJobText[] __asm__("d_099826f8");
extern const char allocUnknownText[] __asm__("d_09982728");

void CSyncChannelBase::notifyJobState(CSyncJob *job, unsigned result)
{
    CHBTrace trace(&managerInfo);
    switch (result) {
    case 2:
    case 3:
        m_16->failed(job);
        break;
    case 0:
    case 1:
        break;
    default:
        trace.error(unknownResultText);
        break;
    }
}

void CSyncChannelBase::reset()
{
    CHBTrace trace(&managerInfo);
    trace.info(clearingText);
    for (int i = 0; i != m_20.count(); i++)
        m_20.at(i)->reset();
    m_48 = 0;
}

void CSyncChannelBase::processJobs()
{
    CHBTrace trace(&managerInfo);
    if (m_state == 1) {
        int i;
        for (i = 0; i < m_20.count(); i++) {
            CSyncJobList jobs = m_20.at(i)->deallocations(m_56 - m_48);
            for (int j = 0; jobs.count() > j; j++) {
                if (jobs.at(j)->isSubJob()) {
                    trace.info(fakingDeallocText, jobs.at(j)->id());
                    CSyncJob *job = jobs.at(j);
                    m_16->deallocated(job);
                } else {
                    trace.info(deallocText);
                    m_48++;
                    CSyncJob *job = jobs.at(j);
                    startDeallocation(job);
                }
            }
            if (m_48 >= m_56) {
                trace.info(maxDeallocsText);
                break;
            }
        }
        for (i = 0; i != m_20.count(); i++) {
            CSyncJobList jobs = m_20.at(i)->allocations(m_56 - m_48);
            for (int j = 0; jobs.count() > j; j++) {
                int state = jobs.at(j)->principal()->state();
                if (jobs.at(j)->isSubJob() && state != 4) {
                    if (state == 6 || state == 7) {
                        trace.info(fakingAllocText, jobs.at(j)->id());
                        CSyncJob *job = jobs.at(j);
                        m_16->allocated(job);
                    } else {
                        trace.info(waitText);
                    }
                } else {
                    trace.info(allocText);
                    m_48++;
                    CSyncJob *job = jobs.at(j);
                    startAllocation(job);
                }
            }
            if (m_48 >= m_56) {
                trace.info(maxAllocsText);
                break;
            }
        }
    } else {
        trace.warning(lockedText);
    }
}

void CSyncChannelBase::notifyDeAllocRes(CSyncJob *job, unsigned result)
{
    CHBTrace trace(&managerInfo);
    if (m_48 > 0)
        m_48--;
    switch (result) {
    case 0:
        if (job)
            trace.info(deallocDoneText, job->id());
        else
            trace.info(deallocDoneNoJobText);
        unlock();
        m_16->deallocated(job);
        break;
    case 1:
        trace.error(mustNotHappenText);
        break;
    case 2:
    case 3:
        if (job)
            trace.warning(deallocFailedText, job->id());
        else
            trace.warning(deallocFailedNoJobText);
        unlock();
        m_16->deallocationFailed(job);
        break;
    case 4:
        break;
    default:
        trace.error(deallocUnknownText);
        break;
    }
}

void CSyncChannelBase::notifyAllocRes(CSyncJob *job, unsigned result)
{
    CHBTrace trace(&managerInfo);
    if (m_48 > 0)
        m_48--;
    switch (result) {
    case 0:
        if (job)
            trace.info(allocDoneText, job->id());
        else
            trace.info(allocDoneNoJobText);
        unlock();
        m_16->allocated(job);
        break;
    case 1:
        if (job)
            trace.warning(allocFaultyText, job->id());
        else
            trace.warning(allocFaultyNoJobText);
        unlock();
        m_16->allocationFaulty(job);
        break;
    case 2:
    case 3:
        if (job)
            trace.warning(allocFailedText, job->id());
        else
            trace.warning(allocFailedNoJobText);
        unlock();
        m_16->allocationFailed(job);
        break;
    case 5:
        unlock();
        break;
    case 4:
        break;
    default:
        trace.error(allocUnknownText);
        break;
    }
}
