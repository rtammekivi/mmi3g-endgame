/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "CHBEventQueue.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char eventQueueFile[] __asm__("s_093d7bc8");

void CHBEventQueue::clear()
{
    for (CHBQueuedEvent *event = m_first; event; event = m_first) {
        m_first = event->m_next;
        delete event;
    }
    m_first = 0;
    m_last = 0;
}

int CHBEventQueue::append(CHBQueuedEvent *const event)
{
    if (*m_last)
        hbAssertFailed(60, eventQueueFile);
    event->m_next = *m_last;
    *m_last = event;
    m_last = &event->m_next;
    return ++m_count;
}

CHBQueuedEvent *CHBEventQueue::takeFirst()
{
    CHBQueuedEvent *event = m_first;
    if (event) {
        m_first = event->m_next;
        event->m_next = 0;
        if (--m_count == 0)
            m_last = &m_first;
    }
    return event;
}

void CHBEventQueue::swap(CHBEventQueue &other)
{
    CHBQueuedEvent *first = m_first;
    CHBQueuedEvent **last = m_last;
    int count = m_count;
    m_first = other.m_first;
    m_last = other.m_last;
    m_count = other.m_count;
    if (m_count == 0)
        m_last = &m_first;
    other.m_first = first;
    other.m_last = last;
    other.m_count = count;
    if (other.m_count == 0)
        other.m_last = &other.m_first;
}

void CHBEventQueue::removeFor(const void *receiver)
{
    CHBQueuedEvent **link = &m_first;
    for (CHBQueuedEvent *event = *link; event; event = *link) {
        if (event->m_receiver == receiver) {
            *link = event->m_next;
            if (m_last == &event->m_next)
                m_last = link;
            m_count--;
            delete event;
        } else {
            link = &event->m_next;
        }
    }
}

void CHBEventQueue::removeMatching(const void *receiver, const CHBEventFilter &filter, const void *argument)
{
    CHBQueuedEvent **link = &m_first;
    for (CHBQueuedEvent *event = *link; event; event = *link) {
        if (event->m_receiver == receiver && filter(event, argument)) {
            *link = event->m_next;
            if (m_last == &event->m_next)
                m_last = link;
            m_count--;
            delete event;
        } else {
            link = &event->m_next;
        }
    }
}
