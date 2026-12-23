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
    void clear() __asm__("FUN_0805d3f6");
    int append(CHBQueuedEvent *event) __asm__("FUN_0805d42c");
    CHBQueuedEvent *takeFirst() __asm__("FUN_0805d474");
    void swap(CHBEventQueue &other) __asm__("FUN_0805d49a");
    void removeFor(const void *receiver) __asm__("FUN_0805d4cc");
    void removeMatching(const void *receiver, const CHBEventFilter &filter, const void *argument);

private:
    CHBQueuedEvent *m_first;
    CHBQueuedEvent **m_last;
    int m_count;
};

#endif
