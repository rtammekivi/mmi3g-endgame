#ifndef CSPEECHQUEUE_H
#define CSPEECHQUEUE_H

#pragma interface

#include "CSpeechAnnouncement.h"

extern "C" void *memmove(void *target, const void *source, unsigned size);

struct CSecJob {
    char m_data[392];
};

class CSecJobQueue {
public:
    CSecJobQueue(CSecJob *jobs, unsigned size);
    int isEmpty() const __asm__("FUN_082f1fcc");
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
    void removeFirst() __asm__("FUN_082f4eb0");

private:
    int m_0;
    CSpeechAnnouncement *m_announcements;
    int m_count;
    int m_capacity;
    int m_16;
};

#endif
