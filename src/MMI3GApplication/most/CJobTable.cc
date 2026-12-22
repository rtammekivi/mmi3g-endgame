/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CGRPMJobListC1Ev=0x09033e24 _ZN12CGRPMJobListD1Ev=0x0805f374 */
#include "CJobTable.h"

unsigned CJobTable::quantityOf(CGRPMJob *job, int effective)
{
    unsigned quantity = 0;
    if (job->state()) {
        quantity = job->source()->quantity();
        if (!quantity)
            quantity = m_available;
        if (effective && m_shadowMode && job->state() == 4) {
            if (!job->isPrincipal())
                quantity = 0;
        }
        if (job->isShadow())
            quantity = 0;
    }
    return quantity;
}

void CJobTable::returnToQueue(CGRPMJob *job)
{
    EJobState state = (EJobState)job->state();
    int next = state;
    switch (state) {
    case 10:
        next = 5;
        break;
    case 11:
        next = 8;
        break;
    case 12:
        next = 9;
        break;
    }
    if (next != state)
        job->setState(next);
}

int CJobTable::positionOf(CGRPMJob *job)
{
    int i = 0;
    unsigned priority = job->priority();
    if (m_order == 1) {
        while (i != m_jobs.count() && m_jobs.at(i)->priority() > priority)
            i++;
    } else {
        while (i != m_jobs.count() && m_jobs.at(i)->priority() >= priority)
            i++;
    }
    return i;
}

unsigned CJobTable::revokingQuantity()
{
    int total = 0;
    for (int i = 0; i < m_jobs.count(); i++) {
        if (m_jobs[i]->state() == 7)
            total += quantityOf(m_jobs[i], 1);
    }
    return total;
}

unsigned CJobTable::allocatedQuantity()
{
    int total = 0;
    for (int i = 0; i < m_jobs.count(); i++) {
        if (m_jobs[i]->isAllocated())
            total += quantityOf(m_jobs[i], 1);
    }
    return total;
}

unsigned CJobTable::totalQuantity()
{
    int total = 0;
    for (int i = 0; i < m_jobs.count(); i++)
        total += quantityOf(m_jobs[i], 1);
    return total;
}

int insertPosition(CGRPMJob *job, CGRPMJobList &jobs, CJobPriorityCompare &compare)
{
    int position = 0;
    int count = jobs.count();
    while (count > 0) {
        int half = count / 2;
        int middle = position + half;
        if (compare.isLess(job, jobs[middle])) {
            position = middle + 1;
            count = count - half - 1;
        } else {
            count = half;
        }
    }
    return position;
}

CGRPMJobList CJobTable::activeJobs()
{
    CGRPMJobList result;
    for (int i = 0; i < m_jobs.count(); i++) {
        if (m_jobs.at(i)->state() == 1 || m_jobs.at(i)->state() == 2 || m_jobs.at(i)->state() == 3 || m_jobs.at(i)->state() == 5 || m_jobs.at(i)->state() == 4 || m_jobs.at(i)->state() == 10 || m_jobs.at(i)->state() == 6)
            result.push((CGRPMJob *)m_jobs.at(i));
    }
    return result;
}

CGRPMJobList CJobTable::deallocations(int count)
{
    CGRPMJobList result;
    for (int i = m_jobs.count() - 1; i != -1 && count > result.count(); i--) {
        if (m_jobs.at(i)->state() == 8) {
            m_jobs.at(i)->setState(11);
            result.push((CGRPMJob *)m_jobs.at(i));
        }
        if (m_jobs.at(i)->state() == 9) {
            m_jobs.at(i)->setState(12);
            result.push((CGRPMJob *)m_jobs.at(i));
        }
    }
    return result;
}

CGRPMJobList CJobTable::allocations(int count)
{
    CGRPMJobList result;
    for (int i = 0; m_jobs.count() != i && count > result.count(); i++) {
        if (m_jobs.at(i)->state() == 5) {
            m_jobs.at(i)->setState(10);
            result.push((CGRPMJob *)m_jobs.at(i));
        }
    }
    return result;
}

void CJobTable::reset()
{
    m_reserved = 0;
    m_revoking = 0;
    m_passed = 0;
    for (int i = 0; i < m_jobs.count(); i++)
        m_jobs.at(i)->setState(0);
    m_jobs.resize(0, 0);
}
