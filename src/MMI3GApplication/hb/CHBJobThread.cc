/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN8CHBMutexC1Ev=0x08081b74 _ZN11CHBJobQueueC1Ev=0x08c77db0 _ZN11CHBJobQueueD1Ev=0x08c77de0 _ZN12CHBJobThreadC1EPKci=0x08c77d14 */
#include "CHBJobThread.h"

int hbCancelThread(unsigned short id) __asm__("FUN_080836a4");
void hbWakeThread(unsigned short id) __asm__("FUN_08083dcc");
unsigned short startJobThread(CHBJobThread *const &thread, const char *name) __asm__("FUN_08c77be4");
extern const CHBJobId noJob __asm__("d_09d0ad54");

class CHBJobThreadArgument {
public:
    CHBJobThreadArgument(CHBJobThread *thread) : m_thread(thread) {}
    ~CHBJobThreadArgument() { m_thread = 0; }

    CHBJobThread *m_thread;
};

inline int operator==(const CHBJobId &a, const CHBJobId &b)
{
    return a.m_queue == b.m_queue && a.m_number == b.m_number;
}

inline int countEqual(const CHBJobId &a, const CHBJobId &b)
{
    int count = 0;
    if (a.m_queue == b.m_queue && a.m_number == b.m_number)
        count = 1;
    return count;
}

inline int isDifferent(const CHBJobId &a, const CHBJobId &b)
{
    return countEqual(a, b) <= 0;
}

int CHBJobThread::join()
{
    int result = 1;
    if (m_threadId != 32767) {
        result = hbCancelThread(m_threadId);
        if (result) {
            m_threadId = 32767;
            m_state = IDLE;
        }
    } else
        m_state = IDLE;
    return result;
}

int CHBJobThread::isDone(const CHBJobId &id)
{
    int found = 0;
    m_mutex.lock();
    if ((m_job && m_job->m_id == id) || m_queue.contains(id))
        found = 1;
    m_mutex.unlock();
    return found ^ 1;
}

int CHBJobThread::cancel(const CHBJobId &id)
{
    int result = 0;
    m_mutex.lock();
    if (m_job && m_job->m_id == id) {
        m_job->stop();
        result = 1;
    } else {
        CHBJob *job = m_queue.take(id);
        if (job) {
            job->release();
            result = 1;
        }
    }
    m_mutex.unlock();
    return result;
}

int CHBJobThread::next()
{
    m_mutex.lock();
    if (m_job)
        m_job->release();
    m_job = m_queue.takeFirst();
    m_mutex.unlock();
    return m_job != 0;
}

int CHBJobThread::start()
{
    if (m_state == IDLE) {
        m_state = RUNNING;
        CHBJobThreadArgument argument(this);
        m_threadId = startJobThread(argument.m_thread, m_name.c_str());
        if (m_threadId == 32767)
            m_state = FAILED;
    }
    return m_state != FAILED;
}

CHBJobId CHBJobThread::add(CHBJob *job, unsigned priority)
{
    CHBJobId id;
    if (start()) {
        m_mutex.lock();
        id = m_queue.insert(job, priority);
        m_mutex.unlock();
        if (isDifferent(id, noJob))
            hbWakeThread(m_threadId);
    } else if (job)
        job->release();
    return id;
}

CHBJobThread::CHBJobThread(const char *name, int suspended)
    : m_name(name), m_state(IDLE), m_threadId(32767), m_job(0)
{
    if (!suspended)
        start();
}

CHBJobQueue::~CHBJobQueue()
{
    CHBJob *job = m_first;
    while (job) {
        CHBJob *next = job->m_next;
        job->m_queue = 0;
        job->release();
        job = next;
    }
    m_last = 0;
    m_first = 0;
}

CHBJobId CHBJobQueue::insert(CHBJob *job, unsigned priority)
{
    unsigned id = 0;
    unsigned number = 0;
    if (job && !job->m_queue) {
        CHBJob *next = 0;
        CHBJob *previous = m_last;
        if (previous && previous->m_priority < priority) {
            previous = 0;
            next = m_first;
            while (next && next->m_priority >= priority) {
                previous = next;
                next = next->m_next;
            }
        }
        job->m_next = next;
        job->m_previous = previous;
        if (!next)
            m_last = job;
        else
            next->m_previous = job;
        if (!previous)
            m_first = job;
        else
            previous->m_next = job;
        job->m_id.m_queue = m_id;
        id = job->m_id.m_queue;
        number = ++m_number;
        job->m_id.m_number = number;
        job->m_queue = this;
        job->m_priority = priority;
    }
    return CHBJobId(id, number);
}

CHBJob *CHBJobQueue::takeFirst()
{
    CHBJob *job = m_first;
    if (job) {
        m_first = job->m_next;
        if (m_first)
            m_first->m_previous = 0;
        else
            m_last = 0;
        job->m_previous = 0;
        job->m_next = 0;
        job->m_queue = 0;
    }
    return job;
}

CHBJob *CHBJobQueue::take(const CHBJobId &id)
{
    CHBJob *result = 0;
    if (id.m_queue == m_id) {
        CHBJob *job = m_first;
        while (job) {
            if (job->m_id.m_number == id.m_number) {
                if (job == m_last) {
                    m_last = job->m_previous;
                    if (m_last)
                        m_last->m_next = 0;
                } else
                    job->m_next->m_previous = job->m_previous;
                if (job == m_first) {
                    m_first = job->m_next;
                    if (m_first)
                        m_first->m_previous = 0;
                } else
                    job->m_previous->m_next = job->m_next;
                job->m_previous = 0;
                job->m_next = 0;
                job->m_queue = 0;
                result = job;
                break;
            }
            job = job->m_next;
        }
    }
    return result;
}

int compareJobs(const CHBJobId &a, const CHBJobId &b)
{
    unsigned long long left = (unsigned long long)a.m_queue << 32 | a.m_number;
    unsigned long long right = (unsigned long long)b.m_queue << 32 | b.m_number;
    if (left > right)
        return -1;
    return left < right;
}
