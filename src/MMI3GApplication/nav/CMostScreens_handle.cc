/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 strncmp=0x0804b0cc .rodata=0x09a1e77c */
#include "CMostScreens.h"

extern "C" {
void *memcpy(void *target, const void *source, unsigned size);
int strncmp(const char *first, const char *second, unsigned size);
}

enum { IsPageHandled = 1, IsGloballyHandled = 2 };

int CMostScreens::handle(const SMostScreenEvent *event)
{
    const char *kind = "unknown";
    int result = -1;
    SMostPage *page = 0;
    unsigned handled = 0;
    switch (event->m_kind) {
    case 0:
        kind = "Tabellenende (should never happen)";
        break;
    case SMostScreenEvent::Start:
        kind = "Systemstart";
        break;
    case SMostScreenEvent::PageEnter:
        kind = "Page Enter";
        break;
    case SMostScreenEvent::PageReturn:
        kind = "ESCAPE/RET";
        break;
    case SMostScreenEvent::PageLeave:
        kind = "Page Leave";
        break;
    case 5:
        kind = "Seite in Ordnung";
        break;
    case 6:
        kind = "Seite nicht darstellbar";
        break;
    case SMostScreenEvent::Timer:
        kind = "Timer hat zugeschlagen";
        break;
    case 15:
        kind = "DBM-Ereignis";
        break;
    case 19:
        kind = "New MOST-Order";
        break;
    case SMostScreenEvent::Key:
        kind = "Taste";
        break;
    case 8:
        kind = "Element best\344tigt";
        break;
    case 9:
        kind = "Element vorgew\344hlt";
        break;
    case 10:
        kind = "Zeiochen der Texteingabe";
        break;
    case 11:
        kind = "Backspace in Texteingabe ";
        break;
    case 12:
        kind = "FBB LIST";
        break;
    case 13:
        kind = "Option Select(was auch immer das ist)";
        break;
    }
    if (event->m_kind != SMostScreenEvent::Timer)
        warnScreen(&g_screenEvent, "NSH: Event %d(%s) PAGE= %s, ITEM=%s L1=0x%lX L2=0x%lX\n", event->m_kind, kind,
            event->m_owner.m_text, event->m_name.m_text, event->m_time, event->m_value);
    if (event->m_page > 0 && event->m_page <= m_pageAmount) {
        page = &m_pages[event->m_page - 1];
        const SMostHandler *handler = findHandler(page, event);
        if (!handler && event->m_kind == SMostScreenEvent::PageReturn) {
            SMostScreenEvent enterEvent;
            memcpy(&enterEvent, event, sizeof enterEvent);
            warnScreen(&g_screenTrace, "no handler for 'back to page' -> try 'enter page'");
            enterEvent.m_kind = SMostScreenEvent::PageEnter;
            handler = findHandler(page, &enterEvent);
        }
        if (handler) {
            handled = IsPageHandled;
            if (handler->m_handle) {
                result = handler->m_handle(this, page, event);
                if (result < 0) {
                    if (m_handleError)
                        m_handleError(this, event, result);
                    else
                        warnScreen(&g_screenError, "local handler returns error");
                } else if (result == 1) {
                    handled = 0;
                }
            }
            if (handler->m_nextPage.m_text[0])
                showPage(event->m_page, &handler->m_nextPage, 0);
            if (result == 0)
                return handled;
        }
    }
    const SMostGlobalHandler *handler = findGlobalHandler(event);
    if (handler) {
        int shownPage = handler->m_shownPage;
        handled |= IsGloballyHandled;
        if (handler->m_handle) {
            result = handler->m_handle(this, page, event);
            if (result < 0) {
                if (m_handleError)
                    m_handleError(this, event, result);
                else
                    warnScreen(&g_screenError, "global handler returns error");
            } else if (result == 1) {
                handled &= ~IsGloballyHandled;
            }
        }
        if (shownPage && m_page != shownPage)
            selectPage(shownPage);
        else
            shownPage = handler->m_page;
        if (handler->m_nextPage.m_text[0])
            showPage(shownPage, &handler->m_nextPage, 0);
        if (result == 0)
            return handled;
    }
    if (event->m_kind == SMostScreenEvent::Key && strncmp(event->m_name.m_text, "BACK", SMostName::Size) == 0
        && !m_pages[m_page - 1].m_history.showPrevious(this, 0))
        warnScreen(&g_screenWarning, "vdms_handle_event: no return possible\n");
    if (!handled)
        warnScreen(&g_screenTrace, "Event not handled\n");
    return handled;
}
