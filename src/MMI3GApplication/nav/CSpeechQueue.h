#ifndef CSPEECHQUEUE_H
#define CSPEECHQUEUE_H

#pragma interface

#include "CSpeechAnnouncement.h"

extern "C" void *memmove(void *target, const void *source, unsigned size);

struct CSecJob {
    enum { TEXT_SIZE = 384 };
    enum State {
        IDLE = 0,
        READY = 1,
        WAIT_FOR_BEGIN = 2,
        SPEAKING_START = 3,
        WAIT_FOR_END = 4,
        ENDING = 5
    };

    CSecJob();
    int state() const __asm__("FUN_082f1ed4");
    const char *text() const __asm__("FUN_082f1ef4");
    int priority() const __asm__("FUN_082f1f16");
    const char *stateName() const __asm__("FUN_082f3618");
    void setState(int state) __asm__("FUN_082f1ee4");
    void setPriority(int priority) __asm__("FUN_082f1f06");
    void setText(const char *text, int length) __asm__("FUN_082f35d4");

    int m_state;
    int m_priority;
    char m_text[TEXT_SIZE];
};

class CSecJobQueue {
public:
    CSecJobQueue(CSecJob *jobs, unsigned size);
    int isEmpty() const __asm__("FUN_082f1fcc");
    int count() const __asm__("FUN_082f1fe0");
    int isFull() const __asm__("FUN_082f1ff0");
    CSecJob *first() const __asm__("FUN_082f2008");
    CSecJob *at(int index) const __asm__("FUN_082f202c");
    int add(const CSecJob &job) __asm__("FUN_082f20c8");
    int remove(int index) __asm__("FUN_082f210c");
    void removeFirst() __asm__("FUN_082f2170");

private:
    int m_0;
    CSecJob *m_jobs;
    int m_count;
    int m_capacity;
    int m_16;
};

class CSpeechQueue {
public:
    CSpeechQueue(CSpeechAnnouncement *announcements, unsigned size);
    int isEmpty() const __asm__("FUN_082f3fb2");
    int count() const __asm__("FUN_082f3f8c");
    int isFull() const __asm__("FUN_082f3f9c");
    CSpeechAnnouncement *first() const __asm__("FUN_082f3fc8");
    int add(const CSpeechAnnouncement &announcement) __asm__("FUN_082f4d34");
    void removeFirst() __asm__("FUN_082f4eb0");

private:
    int m_0;
    CSpeechAnnouncement *m_announcements;
    int m_count;
    int m_capacity;
    int m_16;
};

class CSecLock {
public:
    void initialize() __asm__("FUN_082f2a30");
    void lock() __asm__("FUN_082f1e98");
    void unlock() __asm__("FUN_082f1eac");
};

extern CSecJobQueue secJobs __asm__("d_09cd83f4");
extern CSpeechQueue speechQueue __asm__("d_09cd7ab0");
extern CSecLock secJobLock __asm__("d_09cd8414");
extern CSecLock speechLock __asm__("d_09cd840c");

#endif
