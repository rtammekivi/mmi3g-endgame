#ifndef CHBPERFORMANCECHECK_H
#define CHBPERFORMANCECHECK_H

#pragma interface

struct CHBTimeSpan {
    CHBTimeSpan() {}
    CHBTimeSpan(const CHBTimeSpan &other)
        : m_seconds(other.m_seconds), m_milliseconds(other.m_milliseconds), m_microseconds(other.m_microseconds),
          m_nanoseconds(other.m_nanoseconds)
    {
    }

    unsigned m_seconds;
    unsigned m_milliseconds;
    unsigned m_microseconds;
    unsigned m_nanoseconds;
};

class CHBPerformanceCheck {
public:
    enum { REAL_TIME = 0, THREAD_TIME = 1, PROCESS_TIME = 2 };
    enum { IDLE = 0, RUNNING = 1, PAUSED = 2, RESUMED = 3, STOPPED = 4 };

    CHBPerformanceCheck();
    CHBPerformanceCheck(int thread);
    ~CHBPerformanceCheck();
    void start() __asm__("FUN_09244bb0");
    unsigned long long stop() __asm__("FUN_09244c4c");

private:
    void openClock() __asm__("FUN_092454c0");
    unsigned long long threadTime() __asm__("FUN_09245530");
    unsigned long long processTime() __asm__("FUN_09245570");
    unsigned long long realTime() __asm__("FUN_092455b0");

    int m_process;
    int m_thread;
    int m_kind;
    int m_state;
    unsigned long long m_start;
    unsigned long long m_total;
    unsigned long long m_limit;
    int m_clock;
};

#endif
