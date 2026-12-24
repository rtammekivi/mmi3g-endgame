/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CACAsyncJobList.h"

void CACAsyncJobList::releaseAll()
{
    IJob *job = m_first;
    while (job) {
        IJob *next = job->m_link.getNext();
        if (job)
            job->release();
        job = next;
    }
    m_first = 0;
    m_last = 0;
}

IJob *CACAsyncJobList::popFront()
{
    IJob *job = m_first;
    if (job) {
        m_count--;
        IJob *next = job->m_link.getNext();
        m_first->m_link.setNext(0);
        m_first->m_link.setPrevious(0);
        m_first = next;
        if (!next)
            m_last = 0;
        else
            next->m_link.setPrevious(0);
    }
    return job;
}

void CACAsyncJobList::insert(IJob *job)
{
    if (job) {
        if (!m_first) {
            m_last = job;
            m_first = job;
        } else if (m_first->isBefore(job)) {
            m_first->m_link.setPrevious(job);
            job->m_link.setNext(m_first);
            m_first = job;
        } else if (m_last && job->isBefore(m_last)) {
            m_last->m_link.setNext(job);
            job->m_link.setPrevious(m_last);
            m_last = job;
        } else if (m_last && m_last->isBefore(job)) {
            IJob *current = m_last;
            while (current->isBefore(job))
                current = current->m_link.getPrevious();
            job->m_link.setNext(current->m_link.getNext());
            current->m_link.setNext(job);
            job->m_link.getNext()->m_link.setPrevious(job);
            job->m_link.setPrevious(current);
        } else if (m_last) {
            m_last->m_link.setNext(job);
            job->m_link.setPrevious(m_last);
            m_last = job;
        }
        m_count++;
    }
}
