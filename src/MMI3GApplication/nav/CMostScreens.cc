/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 strncpy=0x0804b1ac */
#include "../navcore/acbs/debprot.h"

extern "C" {
void *memcpy(void *target, const void *source, unsigned size);
char *strncpy(char *target, const char *source, unsigned size);
}

extern const SDebprot g_screenError __asm__("d_09d2aa68");
extern const SDebprot g_screenFailure __asm__("d_09d2aa88");
extern const char g_screenFile[] __asm__("s_09a1e680");

void warnScreen(const SDebprot *config, const char *format, int line, ...) __asm__("FUN_08e832b0");
int getMilliseconds() __asm__("FUN_08e882c4");

enum { NameSize = 16 };

struct SMostTimer {
    char m_name[NameSize];
    short m_page;
    char m_isRepeated;
    int m_period;
    int m_time;
};

struct SMostScreenEvent {
    enum { Timer = 14 };

    short m_kind;
    short m_page;
    char m_owner[NameSize];
    char m_name[NameSize];
    int m_time;
    int m_value;
};

class CMostScreens;

class CMostHistory {
public:
    void *showPrevious(CMostScreens *screens, const char *name) __asm__("FUN_0938d614");

private:
    int m_0;
    int m_size;
    char *m_entries;
};

struct SMostPage {
    const char *m_owner;
    int m_4[1255];
    CMostHistory m_history;
};

class CMostScreens {
public:
    int limit(int amount) __asm__("FUN_0938dd34");
    int goBack(unsigned page, const char *name) __asm__("FUN_0938df10");
    int goBackTo(unsigned page, const char *name) __asm__("FUN_0938df84");

private:
    enum { PageAmount = 5, TimerAmount = 9, EventAmount = 20 };

    SMostPage *getPage(unsigned page)
    {
        SMostPage *pages = m_pages;
        if (page)
            return pages + (short)page - 1;
        return pages + m_page - 1;
    }

    static int isEventLeft(int left, int amount) { return left > 0 && amount < EventAmount; }

    int handleEvents() __asm__("FUN_0938dc68");
    int handleTimers() __asm__("FUN_0938db48");
    int handleIdle() __asm__("FUN_0938da34");
    int handle(const SMostScreenEvent *event) __asm__("FUN_0938d6f0");
    int removeTimer(SMostPage *page, SMostTimer *timer) __asm__("FUN_0938d0a4");

    int m_0[2];
    SMostPage m_pages[PageAmount];
    short m_25188;
    short m_page;
    SMostTimer m_timers[TimerAmount];
    int m_25444[7];
    int m_timerAmount;
    SMostTimer *m_idleTimer;
    SMostScreenEvent m_events[EventAmount];
    int m_eventAmount;
};

int CMostScreens::handleIdle()
{
    int i = 0;
    int result = -1;
    if (!m_idleTimer) {
        for (; i < m_timerAmount; i++) {
            SMostTimer *timer = &m_timers[i];
            if (timer->m_period <= 0) {
                if (!m_idleTimer || timer->m_time < m_idleTimer->m_time)
                    m_idleTimer = timer;
                if (timer->m_time == 0)
                    timer->m_time = timer->m_period - 1;
            }
        }
    }
    if (m_idleTimer) {
        SMostScreenEvent event;
        result = 0;
        event.m_kind = SMostScreenEvent::Timer;
        event.m_page = m_idleTimer->m_page;
        memcpy(event.m_owner, m_pages[m_idleTimer->m_page - 1].m_owner, NameSize);
        memcpy(event.m_name, m_idleTimer->m_name, NameSize);
        event.m_time = m_idleTimer->m_time;
        event.m_value = m_idleTimer->m_period;
        if (handle(&event) > 0)
            result = 1;
        if (m_idleTimer) {
            if (m_idleTimer->m_time < 0)
                m_idleTimer->m_time++;
            if (!m_idleTimer->m_isRepeated)
                removeTimer(&m_pages[m_idleTimer->m_page - 1], m_idleTimer);
        }
    }
    return result;
}

int CMostScreens::handleEvents()
{
    int amount = 0;
    while (isEventLeft(m_eventAmount, amount)) {
        SMostScreenEvent event;
        memcpy(&event, &m_events[0], sizeof event);
        for (int i = 0; i < m_eventAmount - 1; i++)
            memcpy(&m_events[i], &m_events[i + 1], sizeof event);
        m_eventAmount--;
        int result = handle(&event);
        if (result < 0) {
            warnScreen(&g_screenError, g_screenFile, 669, result);
            return -1;
        }
        amount++;
    }
    return m_eventAmount;
}

int CMostScreens::handleTimers()
{
    int now = getMilliseconds();
    int left = 1000;
    m_idleTimer = 0;
    for (int i = 0; i < m_timerAmount; i++) {
        SMostTimer *timer = &m_timers[i];
        if (timer->m_period > 0) {
            int wait = timer->m_time - now;
            if (wait <= 0) {
                SMostScreenEvent event;
                event.m_kind = SMostScreenEvent::Timer;
                event.m_page = timer->m_page;
                memcpy(event.m_owner, m_pages[timer->m_page - 1].m_owner, NameSize);
                memcpy(event.m_name, timer->m_name, NameSize);
                event.m_time = timer->m_time;
                event.m_value = now;
                handle(&event);
                if (timer->m_isRepeated)
                    timer->m_time = getMilliseconds() + timer->m_period;
                else
                    removeTimer(&m_pages[timer->m_page - 1], timer);
                left = 0;
            } else if (wait < left) {
                left = wait;
            }
        } else {
            if (!m_idleTimer || timer->m_time < m_idleTimer->m_time)
                m_idleTimer = timer;
            if (timer->m_time == 0)
                timer->m_time = timer->m_period - 1;
        }
    }
    return left;
}

int CMostScreens::limit(int amount)
{
    m_idleTimer = 0;
    if (handleEvents() > 0)
        amount = 0;
    int available = handleTimers();
    if (available < amount)
        amount = available;
    if (amount) {
        if (handleIdle() > 0)
            amount = 0;
    }
    return amount;
}

int CMostScreens::goBack(unsigned page, const char *name)
{
    if (page > PageAmount) {
        warnScreen(&g_screenFailure, g_screenFile, 1144, page);
        return 0;
    }
    return getPage(page)->m_history.showPrevious(this, name) != 0;
}

int CMostScreens::goBackTo(unsigned page, const char *name)
{
    char text[NameSize];
    if (page > PageAmount) {
        warnScreen(&g_screenFailure, g_screenFile, 1153, page);
        return 0;
    }
    strncpy(text, name, NameSize);
    text[NameSize - 1] = 0;
    return getPage(page)->m_history.showPrevious(this, text) != 0;
}
