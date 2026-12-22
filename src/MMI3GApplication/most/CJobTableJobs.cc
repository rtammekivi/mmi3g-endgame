/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CGRPMJobListC1Ev=0x09033e24 _ZN12CPointerListD2Ev=0x0805f374 */
#include "CJobTable.h"

extern const CHBTraceInfo jobTableInfo __asm__("d_09d7da6c");
extern const char jobTableFile[] __asm__("d_09982958");
extern const char ownerText[] __asm__("d_09982b38");
extern const char notInTableText[] __asm__("d_09982c48");
extern const char jobNullText[] __asm__("d_09982c8c");
extern const char alreadyText[] __asm__("d_09982cb4");
extern const char releaseStateText[] __asm__("d_09982ce8");
extern const char principalText[] __asm__("d_09982d14");
extern const char candidateText[] __asm__("d_09982d58");
extern const char endText[] __asm__("d_09982d60");
extern const char newPrincipalText[] __asm__("d_09982d64");
extern const char lastText[] __asm__("d_09982d94");
extern const char releaseText[] __asm__("d_09982ddc");
extern const char noJobText[] __asm__("d_09982e00");

int CJobTable::changeJobOwner(CGRPMJob *job, unsigned short application, CPriorityManager *priorities, CGRPMJobList &changed)
{
    CHBTrace trace(&jobTableInfo);
    int result = 0;
    int index = m_jobs.indexOf((CGRPMJob *)job);
    int valid = index != -1 && job != 0;
    if (valid) {
        trace.info(ownerText, job->id());
        job->setApplication(application, 1);
        job->setPriority(priorities->priorityOf(job->application()));
        m_jobs.remove(index, index);
        m_jobs.insert(positionOf(job), job);
        result = checkForRevoc(changed);
        if (result)
            checkForReserv(changed);
    }
    return result;
}

int CJobTable::setJobState(CGRPMJob *job, int state, CGRPMJobList &changed)
{
    CHBTrace trace(&jobTableInfo);
    int result = 0;
    if (job) {
        int index = m_jobs.indexOf((CGRPMJob *)job);
        if (index != -1) {
            int oldState = job->state();
            if (oldState != state) {
                int waiting = m_shadowMode != 0 && oldState == 4;
                if (waiting) {
                    if (state != 0)
                        state = 1;
                }
                unsigned allocated = allocatedQuantity();
                if (doSetJobState(index, state)) {
                    result = 1;
                    if (allocatedQuantity() < allocated)
                        checkForReserv(changed);
                    if (state == 1)
                        checkAfterIns(index, changed);
                }
            }
        } else {
            trace.error(notInTableText, job->id());
        }
    } else {
        trace.error(jobNullText);
    }
    return result;
}

int CJobTable::insJob(CGRPMJob *job, CPriorityManager *priorities, CGRPMJobList &changed)
{
    CHBTrace trace(&jobTableInfo);
    int result = 0;
    if (m_jobs.indexOf((CGRPMJob *)job) != -1) {
        trace.error(alreadyText, job->id());
    } else {
        job->setPriority(priorities->priorityOf(job->application()));
        if (job->priority() > job->principal()->priority())
            job->becomePrincipal();
        int index = positionOf(job);
        m_jobs.insert(index, job);
        doSetJobState(index, 1);
        result = checkAfterIns(index, changed);
    }
    return result;
}

int CJobTable::relJob(CGRPMJob *job, CGRPMJobList &changed, int keep, int *revoked)
{
    CHBTrace trace(&jobTableInfo);
    int result = 0;
    if (job) {
        trace.info(releaseStateText, job->id(), job->state());
        int oldState = job->state();
        int state = oldState;
        switch (oldState) {
        case 6:
        case 7:
        case 10:
            state = keep ? 9 : 8;
            *revoked = 1;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            if (!keep)
                state = 0;
            break;
        case 9:
            if (!keep)
                state = 8;
            break;
        case 12:
            if (!keep)
                state = 11;
            break;
        }
        if (oldState != state) {
            if (job->isPrincipal()) {
                trace.info(principalText, job->id());
                int i;
                for (i = 0; i < m_jobs.count(); i++)
                    trace.info(candidateText, m_jobs.at(i)->id());
                trace.info(endText);
                for (i = 0; i < m_jobs.count() && (m_jobs.at(i) == job || m_jobs.at(i)->principal() != job); i++)
                    ;
                if (i != m_jobs.count()) {
                    trace.info(newPrincipalText, m_jobs.at(i)->id());
                    m_jobs.at(i)->becomePrincipal();
                    result = setJobState(job, state, changed);
                    CGRPMJobList sorted;
                    for (i = m_jobs.count(); i > 0;) {
                        i--;
                        int position = insertPosition(m_jobs.at(i), sorted, jobPriorityCompare);
                        sorted.insert(position, m_jobs.at(i));
                    }
                    if (sorted.count() != m_jobs.count())
                        hbAssertFailed(486, jobTableFile);
                    if (m_jobs.at(0)->priority() < m_jobs.at(m_jobs.count() - 1)->priority())
                        hbAssertFailed(487, jobTableFile);
                    m_jobs = sorted;
                    result = checkForRevoc(changed) || result;
                    if (result)
                        checkForReserv(changed);
                } else {
                    trace.info(lastText, job->id());
                    result = setJobState(job, state, changed);
                }
            } else {
                trace.info(releaseText, job->id());
                result = setJobState(job, state, changed);
            }
        }
    } else {
        trace.error(noJobText);
    }
    return result;
}
