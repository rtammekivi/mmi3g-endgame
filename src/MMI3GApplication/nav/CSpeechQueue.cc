/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN12CSecJobQueueC1EP7CSecJobj=0x082f2ab4 _ZN12CSpeechQueueC1EP19CSpeechAnnouncementj=0x082f2adc memmove=0x0804929c */
#include "CSpeechQueue.h"

CSecJobQueue::CSecJobQueue(CSecJob *jobs, unsigned size)
{
    m_jobs = jobs;
    m_capacity = size / sizeof(CSecJob);
    m_count = 0;
    m_16 = 0;
}

CSpeechQueue::CSpeechQueue(CSpeechAnnouncement *announcements, unsigned size)
{
    m_announcements = announcements;
    m_capacity = size / sizeof(CSpeechAnnouncement);
    m_count = 0;
    m_16 = 0;
}

int CSecJobQueue::remove(int index)
{
    int isOutside;
    if (!m_count || (isOutside = index >= m_count || index < 0))
        return 0;
    if (index < m_count - 1)
        memmove(&m_jobs[index], &m_jobs[index + 1], (m_count - index - 1) * sizeof(CSecJob));
    m_count--;
    return 1;
}

void CSecJobQueue::removeFirst()
{
    if (isEmpty())
        return;
    if (m_count == 1) {
        m_count = 0;
        return;
    }
    memmove(m_jobs, m_jobs + 1, --m_count * sizeof(CSecJob));
}

void CSpeechQueue::removeFirst()
{
    if (isEmpty())
        return;
    if (m_count == 1) {
        m_count = 0;
        return;
    }
    memmove(m_announcements, m_announcements + 1, --m_count * sizeof(CSpeechAnnouncement));
}
