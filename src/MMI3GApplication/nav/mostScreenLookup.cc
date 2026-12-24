/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: strncmp=0x0804b0cc memmove=0x0804929c */
#include "../navcore/acbs/debprot.h"

extern "C" {
int strncmp(const char *first, const char *second, unsigned size);
void *memmove(void *target, const void *source, unsigned size);
}

extern const SDebprot g_screenWarning __asm__("d_09d2aa58");
extern const char g_wrongPage[] __asm__("s_09a1e6ec");

void warnEvent(const SDebprot *config, const char *format, int kind, ...) __asm__("FUN_08e832b0");

union SMostName {
    char m_text[16];
    int m_words[4];
};

static inline int isSameName(const SMostName &first, const SMostName &second)
{
    return first.m_words[1] == second.m_words[1] && first.m_words[2] == second.m_words[2] && first.m_words[0] == second.m_words[0]
        && first.m_words[3] == second.m_words[3];
}

struct SMostScreenEvent {
    short m_kind;
    short m_page;
    SMostName m_owner;
    SMostName m_name;
};

struct SMostHandler {
    int m_kind;
    SMostName m_name;
    int m_20[5];
};

struct SMostScreen {
    SMostName m_name;
    const SMostHandler *m_handlers;
};

struct SMostGlobalHandler {
    short m_page;
    int m_kind;
    SMostName m_name;
    SMostName m_owner;
    int m_40[6];
};

struct SMostPage {
    const SMostScreen *m_screen;
    int m_4[4];
    short m_number;
    int m_24[1253];
};

struct SMostTimer {
    char m_name[16];
    short m_page;
    char m_isRepeated;
    int m_period;
    int m_time;
};

class CMostScreens {
public:
    const SMostGlobalHandler *findGlobalHandler(const SMostScreenEvent *event) __asm__("FUN_0938cfb8");
    int removeTimer(SMostPage *page, const char *name) __asm__("FUN_0938d0a4");

private:
    const SMostPage *getPage(short page) const { return &m_pages[page - 1]; }

    int m_0;
    const SMostGlobalHandler *m_handlers;
    SMostPage m_pages[5];
    int m_25188;
    SMostTimer m_timers[9];
    int m_25444[7];
    int m_timerAmount;
    SMostTimer *m_idleTimer;
};

const SMostHandler *findHandler(const SMostPage *page, const SMostScreenEvent *event) __asm__("FUN_0938cde8");

const SMostHandler *findHandler(const SMostPage *page, const SMostScreenEvent *event)
{
    const SMostScreen *screen = page->m_screen;
    if (!screen)
        return 0;
    if (event->m_owner.m_text[0] && !isSameName(event->m_owner, screen->m_name)) {
        warnEvent(&g_screenWarning, g_wrongPage, event->m_kind, page->m_screen, &event->m_owner);
        return 0;
    }
    for (const SMostHandler *handler = screen->m_handlers; handler && handler->m_kind; handler++) {
        if (handler->m_kind == event->m_kind) {
            if (!handler->m_name.m_text[0] || isSameName(handler->m_name, event->m_name))
                return handler;
        }
    }
    return 0;
}

const SMostGlobalHandler *CMostScreens::findGlobalHandler(const SMostScreenEvent *event)
{
    for (const SMostGlobalHandler *handler = m_handlers; handler && handler->m_kind; handler++) {
        const SMostScreen *screen;
        if (handler->m_kind == event->m_kind && (!handler->m_page || handler->m_page == event->m_page)
            && (!handler->m_name.m_text[0] || isSameName(handler->m_name, event->m_name))
            && (!handler->m_owner.m_text[0]
                || ((screen = getPage(event->m_page)->m_screen) && isSameName(handler->m_owner, screen->m_name))))
            return handler;
    }
    return 0;
}

int CMostScreens::removeTimer(SMostPage *page, const char *name)
{
    if (m_timerAmount > 0) {
        for (int i = 0; i < m_timerAmount; i++) {
            SMostTimer *timer = &m_timers[i];
            if (timer->m_page == page->m_number && strncmp(timer->m_name, name, sizeof timer->m_name) == 0) {
                if (m_idleTimer == timer)
                    m_idleTimer = 0;
                memmove(timer, timer + 1, (m_timerAmount - i - 1) * sizeof(SMostTimer));
                m_timerAmount--;
                return 1;
            }
        }
    }
    return 0;
}
