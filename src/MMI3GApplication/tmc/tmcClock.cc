/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin-labs */
/* asmtree-syms: labs=0x08049574 */
#include "tmcSystem.h"
#include "tmcTrace.h"

extern const char textTime[] __asm__("s_09431df8");

class CTmcClock {
public:
    int read() __asm__("FUN_0826ec50");
    int restore() __asm__("FUN_0826eb8c");
    int isStale() __asm__("FUN_0826ed04");

    int offset() const { return m_offset; }
    int readTime() const { return m_readTime; }

private:
    int m_offset;
    int m_readTime;
    int m_guessed;
    int m_minimum;
};

CTmcClock *tmcClock() __asm__("FUN_0826ec1c");
int tmcIsMainProcess() __asm__("FUN_08261254");
bool tmcInitClock() __asm__("FUN_08261dac");
int tmcTime() __asm__("FUN_08261dd4");
int tmcDay() __asm__("FUN_08261eb4");
int navStartTime() __asm__("FUN_08e84004");
int navLastTime() __asm__("FUN_0824fc7c");
extern "C" long labs(long value);

bool tmcInitClock()
{
    if (tmcClock()->read() >= 0)
        return true;
    return false;
}

int tmcTime()
{
    CTmcClock *clock = tmcClock();
    int offset = clock->offset();
    int now = navTime();
    if (tmcIsMainProcess()) {
        if (offset < 0) {
            offset = clock->read();
            now = navTime();
        } else {
            int interval = clock->isStale() ? 3000 : 100;
            if (now - clock->readTime() > interval) {
                offset = clock->read();
                now = navTime();
            }
        }
    }
    return now / 100 + offset;
}

int tmcDay()
{
    int start = 946684800;
    return (tmcTime() - start) / 86400;
}

int CTmcClock::restore()
{
    int isRestored = 0;
    int start = navStartTime();
    int last = navLastTime();
    if (start >= 0) {
        m_offset = start;
        isRestored = 1;
    }
    if (last && last > m_offset) {
        navTrace(&tmcInfo, textTime, last, m_offset);
        m_offset = last;
        m_guessed = 1;
        isRestored = 1;
    }
    return isRestored;
}

int CTmcClock::read()
{
    if (m_offset < 0 && !restore())
        return -1;
    int before = navTime();
    int time = navStartTime();
    if (time < 0)
        return m_offset;
    int now = navTime();
    if (now > m_minimum || time > m_offset) {
        m_readTime = now;
        int offset = time - (before + now) / 200;
        if (labs(offset - m_offset) > 10 || m_guessed) {
            m_offset = offset;
            m_guessed = 0;
        }
    }
    return m_offset;
}
