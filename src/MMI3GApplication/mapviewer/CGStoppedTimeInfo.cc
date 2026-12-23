/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -DCHBSTRING_INLINE_COMPARE_ASSIGN -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN19CHBPerformanceCheckC1Ei=0x09244b14 _ZN17CGStoppedTimeInfoC1EPKcS1_S1_it=0x0935af6c memcpy=0x08049910 memset=0x0804b7cc strcmp=0x0804bcd4 */
#include "CGStoppedTimeInfo.h"

extern "C" void *memset(void *data, int value, unsigned size);
int hbThreadId() __asm__("FUN_08083014");
const char *hbThreadName(unsigned short threadId) __asm__("FUN_0806b380");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
CHBTimeSpan splitTime(unsigned long long nanoseconds) __asm__("FUN_09244a4c");
extern const char s_CGStoppedTimeInfo_cpp[] __asm__("s_09a16008");

CGStoppedTimeInfo::CGStoppedTimeInfo(const char *name, const char *file, const char *test, int line,
                                     unsigned short threadId)
    : m_next(0), m_name(name), m_file(file), m_test(test), m_line(line), m_threadId(threadId),
      m_threadName(hbThreadName(threadId)), m_isRunning(0), m_32(0), m_isAnyThread(0), m_check(threadId), m_count(0)
{
    memset(&m_time, 0, sizeof m_time);
    m_isStopped = 0;
    m_time.m_seconds = 0;
    m_time.m_milliseconds = 0;
    m_time.m_microseconds = 0;
    m_time.m_nanoseconds = 0;
}

void CGStoppedTimeInfo::start()
{
    if (m_isRunning)
        m_check.stop();
    m_check.start();
    m_isRunning = 1;
    ++m_count;
}

unsigned long long CGStoppedTimeInfo::stop()
{
    if (!m_isStopped) {
        if (!m_isAnyThread && m_threadId != hbThreadId())
            hbAssertFailed(159, s_CGStoppedTimeInfo_cpp);
        m_isStopped = 1;
    }
    const unsigned long long elapsed = m_check.stop();
    m_isRunning = 0;
    m_time = splitTime(elapsed);
    return elapsed;
}

int CGStoppedTimeInfo::isSame(const CGStoppedTimeInfo &other) const
{
    if (m_isAnyThread || other.m_isAnyThread)
        return name() == other.name() && file() == other.file() && test() == other.test() && line() == other.line() &&
               m_isAnyThread == other.m_isAnyThread;
    return name() == other.name() && file() == other.file() && test() == other.test() && line() == other.line() &&
           threadId() == other.threadId() && threadName() == other.threadName();
}
