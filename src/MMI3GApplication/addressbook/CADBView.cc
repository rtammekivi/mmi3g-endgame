/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN19CAddressbookQueriesD1Ev=0x0887ec60 _ZN23CAddressbookListEntriesD1Ev=0x0887d570 _ZN23CHBDmsSqlClientListenerD2Ev=0x08f5b1f4 _ZN8CADBViewD0Ev=0x08886688 _ZN8CADBViewD1Ev=0x08886724 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBSqlRowC1Ev=0x08f5b518 _ZN9CHBSqlRowD1Ev=0x08f5b550 _ZN9CHBStringD1Ev=0x08077774 _ZTV8CADBView=0x0968414c _ZdlPv=0x0807e414 */
#include "CHBTrace.h"
#include "CADBView.h"

extern const CHBTraceInfo traceCADBViewViewSizeChanged __asm__("d_09cff748");
extern const CHBTraceInfo traceCADBViewWindowViewChanged __asm__("d_09cff754");
extern const CHBTraceInfo traceCADBViewViewLastIdxChanged __asm__("d_09cff73c");
extern const CHBTraceInfo traceCADBViewRequestViewWindow __asm__("d_09cff760");
extern const CHBTraceInfo traceCADBViewRequestStartView __asm__("d_09cff76c");
extern const char s_09684198[];
extern const char s_096841a8[];
extern const char s_096841bc[];
extern const char s_096841c0[];
extern const char s_096841c8[];
extern const char s_096841ec[];
extern const char s_096841f8[];
extern const char s_09684204[];
extern const char s_0968421c[];
extern const char s_09684230[];
extern const char s_09684248[];
extern const char s_0968426c[];
extern const char s_0968428c[];
extern const char s_096842a8[];

enum EMovement {
    MOVE_CURRENT_PAGE,
    MOVE_NEXT_PAGE,
    MOVE_PREVIOUS_PAGE,
    MOVE_CURRENT_PLUS_PREVIOUS_PAGE,
    MOVE_FIRST_PAGE,
    MOVE_LAST_PAGE,
    MOVE_TO_POSITION
};

void CADBView::viewSizeChanged()
{
    CHBTrace trace(&traceCADBViewViewSizeChanged);
    CHBVariant value;
    CHBSqlRow row;
    int size = 0;
    if (m_countView->state() == 2 && m_countView->status() == 1) {
        m_countView->fetchRow(0, &row);
        value = row.value(0);
        size = value.toUInt();
    }
    m_listener->viewSize(m_cta, 0, size);
    trace.info(s_09684198, size);
}

void CADBView::windowViewChanged()
{
    CHBTrace trace(&traceCADBViewWindowViewChanged);
    CHBString unused;
    CHBString id;
    unsigned i;
    if (m_windowView->state() == 2) {
        readListEntries(m_windowView, m_window);
        switch (m_movement) {
        case MOVE_NEXT_PAGE:
            if (m_window.count() > 0)
                m_window.remove(0, 0);
            break;
        case MOVE_PREVIOUS_PAGE: {
            unsigned count = m_window.count();
            bool found = false;
            for (i = 0; i < count; i++) {
                if (!found && m_window[i].id() == m_position)
                    found = true;
                if (found)
                    m_window.removeLast();
            }
            break;
        }
        }
        m_position = 0;
        m_busy = 0;
        m_listener->viewWindow(m_cta, 0, m_window);
        CHBString text;
        unsigned count = m_window.count();
        text.format(s_096841a8, count);
        for (i = 0; i < count; i++) {
            if (i != 0)
                text.append(s_096841bc);
            id.format(s_096841c0, m_window[i].id());
            text.append(id);
        }
        if (trace.isEnabled(64))
            trace.debug(text.c_str());
    } else {
        trace.error(s_096841c8, m_windowView->state());
        m_listener->viewWindow(m_cta, 1, m_window);
    }
}

CADBView::~CADBView()
{
    if (m_dms) {
        m_dms->disconnect(0, 0);
        m_dms = 0;
    }
    releaseView(m_countView);
    releaseView(m_windowView);
    releaseView(m_lastEntryView);
}

void CADBView::requestViewSize()
{
    if (m_countView)
        releaseView(m_countView);
    if (!m_countView && m_dms)
        m_countView = m_dms->createView(this, m_countQueries.valueAt(m_countQueries.find(m_viewType)), 0, -1, 0, 0, 0, -1);
}

void CADBView::viewLastIdxChanged()
{
    CHBTrace trace(&traceCADBViewViewLastIdxChanged);
    CHBVariant value;
    CHBSqlRow row;
    unsigned long long last = 0;
    if (m_lastEntryView->state() == 2 && m_lastEntryView->status() == 1) {
        m_lastEntryView->fetchRow(0, &row);
        value = row.value(0);
        last = value.toUInt64();
    }
    m_lastEntryView->release();
    m_lastEntryView = 0;
    requestWindow(last, 1 - m_windowSize, m_windowSize);
}

void CADBView::requestViewWindow(const long long &id, const int &movement)
{
    CHBTrace trace(&traceCADBViewRequestViewWindow);
    if (m_busy) {
        m_listener->viewWindow(m_cta, 3, m_window);
    } else {
        m_busy = 1;
        m_movement = movement;
        m_position = id;
        switch (movement) {
        case MOVE_FIRST_PAGE:
            requestWindow(-1, 0, m_windowSize);
            trace.info(s_096841ec);
            break;
        case MOVE_LAST_PAGE:
            if (!m_lastEntryView && m_dms)
                m_lastEntryView = m_dms->createView(this, m_lastEntryQueries.valueAt(m_lastEntryQueries.find(m_viewType)), 0, -1, 0, 0, 0, -1);
            trace.info(s_096841f8);
            break;
        case MOVE_CURRENT_PAGE:
            requestWindow(id, 0, m_windowSize);
            trace.info(s_09684204, id);
            break;
        case MOVE_NEXT_PAGE:
            requestWindow(id, 0, m_windowSize + 1);
            trace.info(s_0968421c, id);
            break;
        case MOVE_PREVIOUS_PAGE:
            requestWindow(id, -m_windowSize, m_windowSize + 1);
            trace.info(s_09684230, id);
            break;
        case MOVE_CURRENT_PLUS_PREVIOUS_PAGE:
            requestWindow(id, -m_windowSize, m_windowSize * 2);
            trace.info(s_09684248, id);
            break;
        case MOVE_TO_POSITION:
            requestWindow(-1, id, m_windowSize);
            trace.info(s_0968426c, id);
            break;
        default:
            trace.info(s_0968428c, id);
        }
    }
}

void CADBView::requestStartView(const EViewType &viewType, const int &windowSize)
{
    CHBTrace trace(&traceCADBViewRequestStartView);
    if (m_busy) {
        m_listener->viewWindow(m_cta, 3, m_window);
    } else {
        m_busy = 1;
        if (m_viewType != viewType) {
            releaseView(m_windowView);
            m_viewType = viewType;
            requestViewSize();
        }
        trace.info(s_096842a8, viewType, windowSize);
        m_windowSize = windowSize;
        m_movement = MOVE_FIRST_PAGE;
        requestWindow(-1, 0, windowSize);
    }
}
