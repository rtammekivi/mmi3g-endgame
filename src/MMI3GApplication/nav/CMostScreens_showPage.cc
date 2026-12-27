/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc */
#include "CMostScreens.h"

extern "C" {
void *memcpy(void *target, const void *source, unsigned size);
void *memset(void *target, int value, unsigned size);
}

struct SMostRequest {
    enum { IsFinished = 1, IsStopped = 4 };

    int m_0;
    SMostPage *m_page;
    int m_8[29];
    int m_state;
    int m_128;
};

struct SMostRequests {
    SMostRequest m_requests[20];
    int m_amount;
};

extern SMostRequests g_requests __asm__("d_09d94d18");
extern const char g_nextPage[] __asm__("s_09a1e73c");

int stopRequest(SMostRequests *requests, SMostPage *page, void *request) __asm__("FUN_09390974");

static inline int isValid(const SMostScreen *screen) { return screen ? 1 : 0; }

void CMostScreens::showPage(int number, const SMostName *name, const SMostHistoryEntry *entry)
{
    SMostPage *page = &m_pages[number - 1];
    const SMostScreen *screen;
    SMostScreenEvent event;
    SMostScreenEvent leaveEvent;
    if (name) {
        warnScreen(&g_screenTrace, g_nextPage, name);
        const SMostScreen *const *screens = m_screens;
        const SMostScreen *cur;
        while (isValid(cur = *screens) & 1) {
            const SMostName *found = &cur->m_name;
            if (found->m_words[1] == name->m_words[1] && found->m_words[2] == name->m_words[2]
                && found->m_words[0] == name->m_words[0] && found->m_words[3] == name->m_words[3])
                goto matched;
            screens++;
        }
        goto fail;
    matched:
        screen = cur;
        if (screen)
            goto ready;
    fail:
        warnScreen(&g_screenFailure, g_screenFile, 1019, 0);
        return;
    ready:;
    } else {
        screen = page->m_screen;
    }
    if (page->m_screen) {
        memset(&leaveEvent, 0, sizeof leaveEvent);
        leaveEvent.m_kind = SMostScreenEvent::PageLeave;
        leaveEvent.m_page = number;
        memcpy(&leaveEvent.m_name, name, sizeof leaveEvent.m_name);
        handle(&leaveEvent);
        int i = 0;
        int left = 0;
        for (; i < m_timerAmount; i++) {
            SMostTimer *timer = &m_timers[i];
            if (!timer->m_isKept) {
                if (left != i)
                    memcpy(&m_timers[left], timer, sizeof *timer);
                left++;
            }
        }
        m_timerAmount = left;
        for (i = 0; i < g_requests.m_amount; i++) {
            if (g_requests.m_requests[i].m_page == page && !(g_requests.m_requests[i].m_state & SMostRequest::IsFinished)) {
                g_requests.m_requests[i].m_state |= SMostRequest::IsStopped;
                stopRequest(&g_requests, page, g_requests.m_requests[i].m_8);
            }
        }
        i = 0;
        left = 0;
        for (; i < m_eventAmount; i++) {
            SMostScreenEvent *waitingEvent = &m_events[i];
            if (!waitingEvent->m_owner.m_text[0]) {
                if (left != i)
                    memcpy(&m_events[left], waitingEvent, sizeof *waitingEvent);
                left++;
            }
        }
        m_eventAmount = left;
    }
    if (!entry && number == m_page && page->m_screen)
        page->m_history.add(page);
    memset(&event, 0, sizeof event);
    if (page->m_screen)
        memcpy(&event.m_name, page->m_screen, sizeof event.m_name);
    event.m_page = number;
    page->m_screen = screen;
    memset(&page->m_entry, 0, sizeof page->m_entry);
    if (entry) {
        if (entry->m_page != number)
            warnScreen(&g_screenFailure, g_screenFile, 1104, entry->m_page);
        if (entry->m_size > SMostPage::DataSize)
            warnScreen(&g_screenFailure, g_screenFile, 1105, entry->m_size);
        memcpy(&page->m_entry.m_name, &entry->m_name, sizeof entry->m_name);
        page->m_entry.m_page = entry->m_page;
        page->m_entry.m_size = entry->m_size;
        memcpy(page->m_entry.m_data, entry->m_data, entry->m_size);
        event.m_kind = SMostScreenEvent::PageReturn;
        handle(&event);
    } else {
        memcpy(&page->m_entry.m_name, name, sizeof page->m_entry.m_name);
        page->m_entry.m_page = number;
        page->m_entry.m_size = 0;
        event.m_kind = SMostScreenEvent::PageEnter;
        handle(&event);
    }
    traceScreens(this, number, PageTrace, 0, 0);
}
