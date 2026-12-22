#ifndef CHBEVENTQUEUE_H
#define CHBEVENTQUEUE_H

#pragma interface

class CHBQueuedEvent {
public:
    virtual ~CHBQueuedEvent();

    const void *m_receiver;
    CHBQueuedEvent *m_next;
};

typedef int (*CHBEventFilter)(CHBQueuedEvent *event, const void *argument);

class CHBEventQueue {
public:
    void clear() __asm__("FUN_08094c6a");
    int append(CHBQueuedEvent *event) __asm__("FUN_08094ca0");
    CHBQueuedEvent *takeFirst() __asm__("FUN_08094ce8");
    void swap(CHBEventQueue &other) __asm__("FUN_08094d0e");
    void removeFor(const void *receiver) __asm__("FUN_08094d40");
    void removeMatching(const void *receiver, const CHBEventFilter &filter, const void *argument) __asm__("FUN_08094d9a");

private:
    CHBQueuedEvent *m_first;
    CHBQueuedEvent **m_last;
    int m_count;
};

#endif
