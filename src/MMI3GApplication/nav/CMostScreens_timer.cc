/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: strcmp=0x0804bcd4 strncpy=0x0804b1ac */
#include "../navcore/acbs/debprot.h"

extern "C" {
int strcmp(const char *first, const char *second);
char *strncpy(char *target, const char *source, unsigned size);
}

extern const SDebprot g_screenError __asm__("d_09d2aa68");
extern const SDebprot g_screenFailure __asm__("d_09d2aa88");
extern const char g_screenFile[] __asm__("s_09a1e680");
extern const char g_wrongSlot[] __asm__("s_09a1e74c");

void warnScreen(const SDebprot *config, const char *format, ...) __asm__("FUN_08e832b0");
int getMilliseconds() __asm__("FUN_08e882c4");

enum { NameSize = 16 };

struct SMostTimer {
    char m_name[NameSize];
    short m_page;
    char m_isRepeated;
    char m_isVisible;
    int m_period;
    int m_time;
};

struct SMostPage {
    int m_0[5];
    short m_number;
    int m_24[1253];
};

class CMostScreens {
public:
    enum { MinimumPeriod = -16 };
    enum { IsSingle = 1, IsHidden = 2 };

    int startTimer(SMostPage *page, const char *name, int period, unsigned flags) __asm__("FUN_0938d140");
    void showPage(int page, const char *name, const void *entry) __asm__("FUN_0938d27c");

    SMostPage *getPage(short page) { return &m_pages[page - 1]; }

private:
    enum { PageAmount = 5, TimerAmount = 10 };

public:
    int m_0[2];
    SMostPage m_pages[PageAmount];
    short m_25188;
    short m_page;
    SMostTimer m_timers[TimerAmount - 1];
    int m_25444[7];
    int m_timerAmount;
    SMostTimer *m_idleTimer;
};

int CMostScreens::startTimer(SMostPage *page, const char *name, int period, unsigned flags)
{
    SMostTimer *timer = 0;
    if (period < MinimumPeriod) {
        warnScreen(&g_screenFailure, g_screenFile, 868, period);
        period = MinimumPeriod;
    }
    for (int i = 0; i < m_timerAmount; i++) {
        if (strcmp(m_timers[i].m_name, name) == 0) {
            timer = &m_timers[i];
            break;
        }
    }
    if (!timer) {
        if (m_timerAmount >= TimerAmount)
            return 0;
        timer = &m_timers[m_timerAmount++];
    }
    strncpy(timer->m_name, name, NameSize);
    timer->m_page = page->m_number;
    timer->m_period = period;
    timer->m_isRepeated = !(flags & IsSingle);
    timer->m_isVisible = !(flags & IsHidden);
    if (period > 0)
        timer->m_time = getMilliseconds() + period;
    else
        timer->m_time = period;
    return 1;
}

union SMostName {
    char m_text[NameSize];
    int m_words[4];
};

struct SMostHistoryEntry {
    SMostName m_name;
    short m_page;
};

class CMostHistory {
public:
    SMostPage *showPrevious(CMostScreens *screens, const SMostName *name) __asm__("FUN_0938d614");

private:
    enum { TailSize = 4 };

    static int isSameName(const SMostName &first, const SMostName &second)
    {
        return first.m_words[1] == second.m_words[1] && first.m_words[2] == second.m_words[2]
            && first.m_words[0] == second.m_words[0] && first.m_words[3] == second.m_words[3];
    }

    int m_0;
    int m_size;
    char *m_entries;
};

SMostPage *CMostHistory::showPrevious(CMostScreens *screens, const SMostName *name)
{
    int size = m_size;
    const SMostHistoryEntry *entry;
    const char *tail;
    if (name && name->m_text[0]) {
        do {
            if (size <= 0)
                return 0;
            tail = m_entries + size - TailSize;
            entry = (const SMostHistoryEntry *)(tail - *(const unsigned short *)tail);
            size = (const char *)entry - m_entries;
        } while (!isSameName(*name, entry->m_name));
    } else {
        if (size <= 0)
            return 0;
        tail = m_entries + size - TailSize;
        entry = (const SMostHistoryEntry *)(tail - *(const unsigned short *)tail);
    }
    m_size = (const char *)entry - m_entries;
    SMostPage *page = screens->getPage(entry->m_page);
    if (screens->m_page != entry->m_page)
        warnScreen(&g_screenError, g_wrongSlot);
    screens->showPage(entry->m_page, entry->m_name.m_text, entry);
    return page;
}
