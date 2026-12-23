/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-omit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop */
/* asmtree-syms: ClockTime=0x0804aa74 ClockId=0x0804ca2c __udivdi3_i4=0x0804c428 _ZN19CHBPerformanceCheckC1Ei=0x09244b14 */
#include "CHBPerformanceCheck.h"

extern "C" int ClockTime(int id, const unsigned long long *now, unsigned long long *before);
extern "C" int ClockId(int pid, int tid);
int cpuClockId(int pid, int *clock) __asm__("FUN_0804b270");
int hbThreadId() __asm__("FUN_08083014");
int hbProcessId() __asm__("FUN_0808085c");
int systemThreadId(int thread) __asm__("FUN_0808403c");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sCHBPerformanceCheckCpp[] __asm__("s_099f05e8");
extern const char sCHBPerformanceCheckQNXCpp[] __asm__("s_099f065c");

struct qtime_entry {
    unsigned long long m_cyclesPerSecond;
    unsigned long long m_boot;
    unsigned long long m_nanoseconds;
};
struct syspage_entry {
    int m_0[8];
    unsigned short m_qtimeOffset;
};
extern syspage_entry *_syspage_ptr __asm__("d_09a610f4");

CHBPerformanceCheck::CHBPerformanceCheck(int thread)
    : m_process(0), m_thread(0), m_kind(THREAD_TIME), m_state(IDLE), m_start(0), m_total(0), m_limit(0), m_clock(0)
{
    if (thread == 0xffff)
        thread = hbThreadId();
    m_process = hbProcessId();
    m_thread = systemThreadId(thread);
    openClock();
}

void CHBPerformanceCheck::start()
{
    if ((m_state != IDLE && m_state != STOPPED) + 0)
        hbAssertFailed(121, sCHBPerformanceCheckCpp);
    m_state = RUNNING;
    m_total = 0;
    switch (m_kind) {
    case REAL_TIME:
        m_start = realTime();
        break;
    case THREAD_TIME:
        m_start = threadTime();
        break;
    case PROCESS_TIME:
        m_start = processTime();
        break;
    default:
        hbAssertFailed(136, sCHBPerformanceCheckCpp);
        break;
    }
}

unsigned long long CHBPerformanceCheck::stop()
{
    if ((m_state != RUNNING && m_state != RESUMED) + 0) {
        if (m_state != PAUSED)
            hbAssertFailed(190, sCHBPerformanceCheckCpp);
    }
    m_state = STOPPED;
    unsigned long long now = 0;
    switch (m_kind) {
    case REAL_TIME:
        now = realTime();
        break;
    case THREAD_TIME:
        now = threadTime();
        break;
    case PROCESS_TIME:
        now = processTime();
        break;
    default:
        hbAssertFailed(205, sCHBPerformanceCheckCpp);
        break;
    }
    m_total = m_total + (now - m_start);
    return m_total;
}

void CHBPerformanceCheck::openClock()
{
    if (m_kind) {
        if (m_kind == THREAD_TIME) {
            m_clock = ClockId(m_process, m_thread);
            if (m_clock == -1)
                hbAssertFailed(42, sCHBPerformanceCheckQNXCpp);
        } else if (m_kind == PROCESS_TIME) {
            if (cpuClockId(m_process, &m_clock) != 0)
                hbAssertFailed(47, sCHBPerformanceCheckQNXCpp);
        }
    }
}

unsigned long long CHBPerformanceCheck::threadTime()
{
    unsigned long long now;
    if (ClockTime(m_clock, 0, &now) != -1)
        return now;
    hbAssertFailed(55, sCHBPerformanceCheckQNXCpp);
    return 0;
}

unsigned long long CHBPerformanceCheck::processTime()
{
    unsigned long long now;
    if (ClockTime(m_clock, 0, &now) != -1)
        return now;
    hbAssertFailed(61, sCHBPerformanceCheckQNXCpp);
    return 0;
}

unsigned long long CHBPerformanceCheck::realTime()
{
    return ((const qtime_entry *)((const char *)_syspage_ptr + _syspage_ptr->m_qtimeOffset))->m_nanoseconds;
}

CHBTimeSpan splitTime(unsigned long long nanoseconds) __asm__("FUN_09244a4c");

CHBTimeSpan splitTime(unsigned long long nanoseconds)
{
    CHBTimeSpan span;
    span.m_seconds = nanoseconds / 1000000000;
    unsigned rest = nanoseconds - (unsigned long long)span.m_seconds * 1000000000;
    span.m_milliseconds = rest / 1000000;
    rest -= span.m_milliseconds * 1000000;
    span.m_microseconds = rest / 1000;
    rest -= span.m_microseconds * 1000;
    span.m_nanoseconds = rest;
    return span;
}
