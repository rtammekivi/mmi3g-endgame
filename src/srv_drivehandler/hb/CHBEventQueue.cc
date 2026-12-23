/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "CHBEventQueue.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
extern const char eventQueueFile[] __asm__("s_08077fa0");

int CHBEventQueue::append(CHBQueuedEvent *const event)
{
    if (*m_last)
        hbAssertFailed(60, eventQueueFile);
    event->m_next = *m_last;
    *m_last = event;
    m_last = &event->m_next;
    return ++m_count;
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
