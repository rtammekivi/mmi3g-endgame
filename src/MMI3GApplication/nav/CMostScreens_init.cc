/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc strncpy=0x0804b1ac */
#include "CMostScreens.h"

extern "C" {
void *memset(void *target, int value, unsigned size);
char *strncpy(char *target, const char *source, unsigned size);
}

extern const char g_insufficientStack[] __asm__("s_09a1e9c4");
extern const char g_internal[] __asm__("s_09a1e9ec");

void CMostScreens::init(int context, int amount, const int *sizes, const SMostGlobalHandler *handlers,
    const SMostScreen *const *screens)
{
    char tracedAmount = amount;
    m_handleError = 0;
    if ((unsigned short)(amount - 1) > PageAmount - 1)
        warnScreen(&g_screenFailure, g_screenFile, 365, amount);
    m_pageAmount = amount;
    m_page = 0;
    if (!screens)
        warnScreen(&g_screenFailure, g_screenFile, 369, 0);
    m_screens = screens;
    m_handlers = handlers;
    m_eventAmount = 0;
    m_timerAmount = 0;
    m_idleTimer = 0;
    m_context = context;
    traceScreens(this, 0, StartTrace, &tracedAmount, 1);
    int used = 0;
    for (int i = 1; i <= amount; i++) {
        m_pages[i - 1].m_entry.m_page = i;
        if (used + sizes[i - 1] > HistorySize) {
            warnScreen(&g_screenError, g_insufficientStack);
            m_pages[i - 1].m_history.init(m_histories + used, HistorySize - used);
            used = HistorySize;
        } else {
            m_pages[i - 1].m_history.init(m_histories + used, sizes[i - 1]);
            used += sizes[i - 1];
        }
        SMostScreenEvent event;
        memset(&event, 0, sizeof event);
        event.m_kind = SMostScreenEvent::Start;
        event.m_page = i;
        strncpy(event.m_name.m_text, g_internal, SMostName::Size);
        handle(&event);
    }
}
