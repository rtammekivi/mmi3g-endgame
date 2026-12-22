/* cflags: -gcc=3.3 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __udivdi3_i4=0x0804c428 */
#include "CHBThread.h"

struct CHBSystemPage {
    char m_0[32];
    unsigned short m_timeOffset;
};

union CHBClock {
    unsigned long long m_nanoseconds;
    int m_words[2];
};

struct CHBSystemTime {
    int m_0[4];
    CHBClock m_clock;
};

enum { WATCHDOG_EXPIRED = 1, WATCHDOG_WARNING = 2, NANOSECONDS_PER_MILLISECOND = 1000000 };

typedef void (CHBThreadWatchdogClient::*CHBWatchdogAction)(CHBWDog *watchdog);

extern const CHBSystemPage *const g_systemPage __asm__("d_09a610f4");
extern const CHBWatchdogAction expireAction __asm__("d_093d7fe0");
extern const CHBWatchdogAction warnAction __asm__("d_093d7fe8");
void hbWatchdogExpiredHook() __asm__("FUN_0807fa54");
void hbWatchdogWarningHook() __asm__("FUN_0807fa24");

static inline const CHBSystemPage *systemPage()
{
    return *(const CHBSystemPage *const volatile *)&g_systemPage;
}

static inline void readClock(unsigned long long *time)
{
    const CHBSystemPage *page = systemPage();
    const volatile CHBClock *clock = &((const CHBSystemTime *)((const char *)page + page->m_timeOffset))->m_clock;
    do
        *time = clock->m_nanoseconds;
    while (clock->m_words[1] != ((CHBClock *)time)->m_words[1]);
}

int CHBWDog::check()
{
    int expired = m_expired;
    CHBWatchdogAction action = 0;
    int interval = -1;
    int stopped = 1;
    if (m_suspended) {
        expired = 0;
    } else {
        int current = m_current;
        unsigned long long now = 0;
        readClock(&now);
        now -= m_times[current & 1];
        unsigned elapsed = now / NANOSECONDS_PER_MILLISECOND;
        if (elapsed >= (unsigned)m_interval) {
            if (expired != WATCHDOG_WARNING) {
                action = expireAction;
                hbWatchdogExpiredHook();
                expired = WATCHDOG_WARNING;
            }
        } else if (elapsed >= (unsigned)m_warningInterval) {
            if (expired != WATCHDOG_EXPIRED) {
                expired = WATCHDOG_EXPIRED;
                interval = m_interval - elapsed;
                action = warnAction;
                hbWatchdogWarningHook();
            }
        } else {
            interval = m_warningInterval - elapsed;
            stopped = 0;
        }
    }
    m_lock.lock();
    if (m_suspended) {
        expired = 0;
        action = 0;
        interval = -1;
    }
    m_expired = expired;
    m_stopped = stopped;
    m_lock.unlock();
    if (action)
        (m_client->*action)(this);
    return interval;
}
