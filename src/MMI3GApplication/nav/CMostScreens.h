#ifndef CMOSTSCREENS_H
#define CMOSTSCREENS_H

#include "../navcore/acbs/debprot.h"

extern const SDebprot g_screenEvent __asm__("d_09d2aa38");
extern const SDebprot g_screenTrace __asm__("d_09d2aa48");
extern const SDebprot g_screenWarning __asm__("d_09d2aa58");
extern const SDebprot g_screenError __asm__("d_09d2aa68");
extern const SDebprot g_screenFailure __asm__("d_09d2aa88");
extern const char g_screenFile[] __asm__("s_09a1e680");

void warnScreen(const SDebprot *config, const char *format, ...) __asm__("FUN_08e832b0");

class CMostScreens;
struct SMostPage;

union SMostName {
    enum { Size = 16 };

    char m_text[Size];
    int m_words[4];
};

static inline bool isSameName(const SMostName &first, const SMostName &second)
{
    return first.m_words[1] == second.m_words[1] && first.m_words[2] == second.m_words[2]
        && first.m_words[0] == second.m_words[0] && first.m_words[3] == second.m_words[3];
}

struct SMostScreenEvent {
    enum { Start = 1, PageEnter = 2, PageReturn = 3, PageLeave = 4, Key = 7, Timer = 14 };

    short m_kind;
    short m_page;
    SMostName m_owner;
    SMostName m_name;
    int m_time;
    int m_value;
};

typedef int (*FMostHandler)(CMostScreens *screens, SMostPage *page, const SMostScreenEvent *event);

struct SMostHandler {
    int m_kind;
    SMostName m_name;
    FMostHandler m_handle;
    SMostName m_nextPage;
};

struct SMostGlobalHandler {
    char m_page;
    int m_kind;
    SMostName m_name;
    SMostName m_owner;
    FMostHandler m_handle;
    char m_shownPage;
    SMostName m_nextPage;
};

struct SMostScreen {
    SMostName m_name;
    const SMostHandler *m_handlers;
};

struct SMostHistoryEntry {
    SMostName m_name;
    short m_page;
    unsigned short m_size;
    int m_data[1250];
};

class CMostHistory {
public:
    void init(char *entries, int capacity) __asm__("FUN_0938ce9c");
    void add(SMostPage *page) __asm__("FUN_0938ceb4");
    SMostPage *showPrevious(CMostScreens *screens, const SMostName *name) __asm__("FUN_0938d614");

private:
    int m_capacity;
    int m_size;
    char *m_entries;
};

struct SMostPage {
    enum { DataSize = 5000 };

    const SMostScreen *m_screen;
    SMostHistoryEntry m_entry;
    CMostHistory m_history;
};

struct SMostTimer {
    SMostName m_name;
    short m_page;
    char m_isRepeated;
    char m_isKept;
    int m_period;
    int m_time;
};

class CMostScreens {
public:
    void init(int context, int amount, const int *sizes, const SMostGlobalHandler *handlers,
        const SMostScreen *const *screens) __asm__("FUN_0938dd90");
    int handle(const SMostScreenEvent *event) __asm__("FUN_0938d6f0");
    void showPage(int page, const SMostName *name, const SMostHistoryEntry *entry) __asm__("FUN_0938d27c");

private:
    enum { PageAmount = 5, TimerAmount = 10, EventAmount = 20, HistorySize = 5000 };
    enum { StartTrace = 100, PageTrace = 102 };

    const SMostGlobalHandler *findGlobalHandler(const SMostScreenEvent *event) __asm__("FUN_0938cfb8");
    void selectPage(int page) __asm__("FUN_0938d07c");

    const SMostScreen *const *m_screens;
    const SMostGlobalHandler *m_handlers;
    SMostPage m_pages[PageAmount];
    short m_pageAmount;
    short m_page;
    SMostTimer m_timers[TimerAmount];
    int m_timerAmount;
    SMostTimer *m_idleTimer;
    SMostScreenEvent m_events[EventAmount];
    int m_eventAmount;
    int m_context;
    char m_histories[HistorySize];
    int m_31368;
    void (*m_handleError)(CMostScreens *screens, const SMostScreenEvent *event, int error);
};

const SMostHandler *findHandler(const SMostPage *page, const SMostScreenEvent *event) __asm__("FUN_0938cde8");
void traceScreens(CMostScreens *screens, int page, int kind, const void *data, int size) __asm__("FUN_09392b10");

#endif
