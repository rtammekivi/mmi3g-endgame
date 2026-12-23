#ifndef CGSTOPPEDTIMEINFO_H
#define CGSTOPPEDTIMEINFO_H

#include "CHBPerformanceCheck.h"
#include "CHBString.h"

class CGStoppedTimeInfo {
public:
    CGStoppedTimeInfo(const char *name, const char *file, const char *test, int line, unsigned short threadId);
    CGStoppedTimeInfo(const char *name, const char *file, const char *test, int line);
    ~CGStoppedTimeInfo();
    void start() __asm__("FUN_0935b108");
    unsigned long long stop() __asm__("FUN_0935b148");
    int isSame(const CGStoppedTimeInfo &other) const __asm__("FUN_0935b1dc");
    CHBString name() const __asm__("FUN_0935aeb8");
    CHBString file() const __asm__("FUN_0935aedc");
    CHBString test() const __asm__("FUN_0935af00");
    int line() const __asm__("FUN_0935af24");
    int threadId() const __asm__("FUN_0935af34");
    CHBString threadName() const __asm__("FUN_0935af48");
    CGStoppedTimeInfo *next() const __asm__("FUN_0935b0f8");
    void setNext(CGStoppedTimeInfo *next) __asm__("FUN_0935b0e8");

private:
    CGStoppedTimeInfo *m_next;
    CHBString m_name;
    CHBString m_file;
    CHBString m_test;
    int m_line;
    unsigned short m_threadId;
    CHBString m_threadName;
    int m_isRunning;
    int m_32;
    int m_isAnyThread;
    CHBPerformanceCheck m_check;
    int m_count;
    CHBTimeSpan m_time;
    int m_isStopped;
};

#endif
