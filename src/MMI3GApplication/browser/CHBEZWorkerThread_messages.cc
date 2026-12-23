/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBEZWorkerThread.h"

extern const char s_file[] __asm__("s_094ece74");
extern const char s_true[] __asm__("s_094ecef4");
extern const char s_false[] __asm__("s_094ecefc");
extern const char s_speller[] __asm__("s_094ece90");
extern const char s_spellerDefault[] __asm__("s_094eceb4");
extern const char s_httpLogin[] __asm__("s_094ecf04");
extern const char s_httpLoginNoReply[] __asm__("s_094ecf38");
extern const char s_javaScriptPrompt[] __asm__("s_094ed020");
extern const char s_javaScriptNoReply[] __asm__("s_094ed068");
extern const char s_wmlPrompt[] __asm__("s_094ed0a8");
extern const char s_wmlNoReply[] __asm__("s_094ed0f0");
extern const char s_noScriptPrompt[] __asm__("s_094ed134");
extern const char s_resize[] __asm__("s_094ed174");
extern const char s_resized[] __asm__("s_094ed1a4");
extern const char s_focusHidden[] __asm__("s_094ed1b8");
extern const char s_noFocusElement[] __asm__("s_094ed204");
extern const char s_focusVisible[] __asm__("s_094ed224");
extern const char s_acceptCookie[] __asm__("s_094ed2c8");
extern const char s_acceptCookieNoReply[] __asm__("s_094ed304");
extern const char s_noAcceptCookie[] __asm__("s_094ed334");
extern const char s_load[] __asm__("s_094ed380");
extern const char s_doNotLoad[] __asm__("s_094ed388");
extern const char s_leaveSecure[] __asm__("s_094ed394");
extern const char s_leaveSecureNoReply[] __asm__("s_094ed3c4");
extern const char s_noLeaveSecure[] __asm__("s_094ed400");
extern const char s_highlightFailed[] __asm__("s_094ed448");
extern const char s_on[] __asm__("s_094ed4a0");
extern const char s_off[] __asm__("s_094ed4a4");
extern const char s_hidden[] __asm__("s_094ed4a8");
extern const char s_visible[] __asm__("s_094ed4b0");
extern const char s_horizontalBar[] __asm__("s_094ed4b8");
extern const char s_verticalBar[] __asm__("s_094ed4e4");
extern const char s_currentPanel[] __asm__("s_094ed50c");
extern const char s_elementInfoFailed[] __asm__("s_094ed5c8");
extern const char s_history[] __asm__("s_094ed614");
extern const char s_enter[] __asm__("s_094ed708");
extern const char s_pageUp[] __asm__("s_094ed714");
extern const char s_pageDown[] __asm__("s_094ed720");
extern const char s_left[] __asm__("s_094ed730");
extern const char s_right[] __asm__("s_094ed73c");
extern const char s_up[] __asm__("s_094ed748");
extern const char s_down[] __asm__("s_094ed750");
extern const char s_escape[] __asm__("s_094ed75c");
extern const char s_key[] __asm__("s_094ed768");

struct PageElementInfo {
    int m_flags;
    int m_4[6];
    int m_type;
    int m_32;
};

struct PageEventTarget {
    int m_kind;
    int m_4[4];
    int m_element;
    int m_24[29];
};

void resizePanel(int panel, int left, int top, int width, int height) __asm__("FUN_08a01d78");
int isFocusVisible(int panel) __asm__("FUN_08a0e4e4");
int findFocus(int panel, int direction, int visible) __asm__("FUN_08a0e91c");
void setFocus(int panel, int element) __asm__("FUN_08a0e954");
void getEventTarget(void *browser, void *pane, PageEventTarget *target, int a, int b) __asm__("FUN_08a44b68");
int getElementInfo(void *browser, int kind, int element, PageElementInfo *info) __asm__("FUN_08a44484");
void destroyElementInfo(PageElementInfo *info) __asm__("FUN_08ac9858");
void *paneDocument(void *pane) __asm__("FUN_08a38384");
void closeSelectBox(void *document) __asm__("FUN_08a31324");

static inline const char *boolName(int value)
{
    return value ? s_true : s_false;
}

void CHBEZWorkerThread::processHtmlSpeller(const CBrowserHtmlSpellerMsg *msg)
{
    CHBTrace trace(&traceSpeller);
    trace.info(s_speller);
    if ((!m_front && (hbAssertFailed(1187, s_file), 1)) || (!m_observer && (hbAssertFailed(1187, s_file), 1)))
        return;
    int hasText = msg->m_hasText;
    CHBString text = msg->text();
    if (hasText)
        m_front->setInput(m_observer->m_inputPanel, text.c_str(), text.size());
    else {
        trace.info(s_spellerDefault, m_observer->m_inputDefault.c_str(), m_observer->m_inputDefault.size() + 1);
        CHBEZUIObserver *observer = m_observer;
        m_front->setInput(observer->m_inputPanel, observer->m_inputDefault.c_str(), observer->m_inputDefault.size());
    }
    m_front->commitInput();
}

void CHBEZWorkerThread::processHttpLogin(const CBrowserHttpLoginMsg *msg)
{
    CHBTrace trace(&traceMessage);
    if (!m_observer) {
        hbAssertFailed(1221, s_file);
        return;
    }
    trace.info(s_httpLogin, msg->user().c_str(), msg->password().c_str(), boolName(msg->m_confirm));
    if (m_observer->m_replyKind == 7) {
        CBrowserReply *reply = &m_observer->m_reply;
        if (reply) {
            reply->m_confirm = msg->m_confirm;
            reply->m_text = msg->user().c_str();
            reply->m_password = msg->password().c_str();
            reply->m_12 = msg->m_24;
            reply->m_16 = msg->m_28;
            m_observer->postReply();
        } else
            trace.warning(s_httpLoginNoReply);
    }
}

void CHBEZWorkerThread::processScriptPrompt(const CBrowserScriptPromptMsg *msg)
{
    CHBTrace trace(&traceMessage);
    if (!m_observer) {
        hbAssertFailed(1292, s_file);
        return;
    }
    CBrowserReply *reply = &m_observer->m_reply;
    if (m_observer->m_replyKind == 13) {
        if (reply) {
            trace.info(s_javaScriptPrompt, msg->m_confirm);
            reply->m_confirm = msg->m_confirm;
            m_scriptText = msg->text();
            reply->m_text = m_scriptText.c_str();
            m_observer->postReply();
        } else
            trace.warning(s_javaScriptNoReply);
    } else if (m_observer->m_replyKind == 17) {
        if (reply) {
            trace.info(s_wmlPrompt, msg->m_confirm);
            reply->m_confirm = msg->m_confirm;
            m_scriptText = msg->text();
            reply->m_text = m_scriptText.c_str();
            m_observer->postReply();
        } else
            trace.warning(s_wmlNoReply);
    } else
        trace.warning(s_noScriptPrompt);
}

void CHBEZWorkerThread::processIdle(const CBrowserMsg *msg)
{
    if (m_engine && m_front && m_panelCount > 0)
        m_front->tick();
    while (m_observer && m_front && m_observer->m_resizePanel) {
        CHBTrace trace(&traceMessage);
        trace.info(s_resize, m_observer->m_resizePanel, m_observer->m_left, m_observer->m_top, m_observer->m_width,
                   m_observer->m_height);
        int panel = m_observer->m_resizePanel;
        m_observer->m_resizePanel = 0;
        resizePanel(panel, m_observer->m_left, m_observer->m_top, m_observer->m_width, m_observer->m_height);
        trace.info(s_resized);
    }
    if (m_observer && m_front && m_observer->m_focusPanel && m_observer->m_focusEnabled &&
        m_observer->m_focus.m_pending) {
        CHBTrace trace(&traceMessage);
        if (!isFocusVisible(m_observer->m_focusPanel)) {
            trace.info(s_focusHidden);
            m_observer->m_focus.m_element =
                findFocus(m_observer->m_focusPanel, m_observer->m_focus.m_direction, 1);
            if (m_observer->m_focus.m_element)
                setFocus(m_observer->m_focusPanel, m_observer->m_focus.m_element);
            else
                trace.info(s_noFocusElement);
        } else
            trace.info(s_focusVisible);
        m_observer->m_focus.m_element = 0;
        m_observer->m_focus.m_pending = 0;
        m_observer->m_focusPanel = 0;
    }
}

void CHBEZWorkerThread::processAcceptCookie(const CBrowserConfirmMsg *msg)
{
    CHBTrace trace(&traceMessage);
    if (!m_observer) {
        hbAssertFailed(1729, s_file);
        return;
    }
    if (m_observer->m_replyKind == 3) {
        CBrowserReply *reply = &m_observer->m_reply;
        if (reply) {
            const char *confirm = msg->m_confirm ? s_true : s_false;
            trace.info(s_acceptCookie, confirm);
            reply->m_confirm = msg->m_confirm;
            m_observer->postReply();
        } else
            trace.warning(s_acceptCookieNoReply);
    } else
        trace.warning(s_noAcceptCookie);
}

void CHBEZWorkerThread::processLeaveSecure(const CBrowserConfirmMsg *msg)
{
    CHBTrace trace(&traceMessage);
    if (!m_observer) {
        hbAssertFailed(1976, s_file);
        return;
    }
    if (m_observer->m_replyKind == 0) {
        CBrowserReply *reply = &m_observer->m_reply;
        if (reply) {
            const char *confirm = msg->m_confirm ? s_load : s_doNotLoad;
            trace.info(s_leaveSecure, confirm);
            reply->m_confirm = msg->m_confirm;
            m_observer->postReply();
        } else
            trace.warning(s_leaveSecureNoReply);
    } else
        trace.warning(s_noLeaveSecure);
}

void CHBEZWorkerThread::processHighlight(const CBrowserHighlightMsg *msg)
{
    CHBTrace trace(&traceMessage);
    if ((!m_observer && (hbAssertFailed(2220, s_file), 1)) || (!m_front && (hbAssertFailed(2220, s_file), 1))) {
        trace.warning(s_highlightFailed);
        return;
    }
    m_observer->m_horizontalHighlight = msg->m_horizontal;
    m_observer->m_verticalHighlight = msg->m_vertical;
    if (m_observer->m_scrollbars == 1) {
        if ((m_observer->m_horizontalPosition != -1 || m_observer->m_344 != -1 ||
             m_observer->m_horizontalExtent != -1) &&
            !m_observer->m_horizontalHidden && m_observer->m_horizontalBar) {
            int hidden = 1;
            int shown = 0;
            trace.info(s_horizontalBar, m_observer->m_horizontalPosition, m_observer->m_horizontalExtent,
                       m_observer->m_scrollRange, m_observer->m_horizontalHighlight == 0 ? s_on : s_off,
                       m_observer->m_verticalHidden ? s_hidden : s_visible);
            m_observer->m_horizontalBar->update(m_observer->m_horizontalPosition, m_observer->m_horizontalExtent,
                                                m_observer->m_scrollRange, m_observer->m_horizontalHighlight,
                                                m_observer->m_verticalHidden ? hidden : shown);
        }
        if ((m_observer->m_verticalPosition != -1 || m_observer->m_356 != -1 ||
             m_observer->m_verticalExtent != -1) &&
            !m_observer->m_verticalHidden && m_observer->m_verticalBar) {
            trace.info(s_verticalBar, m_observer->m_verticalPosition, m_observer->m_verticalExtent,
                       m_observer->m_scrollRange, m_observer->m_verticalHighlight == 0 ? s_on : s_off);
            m_observer->m_verticalBar->update(m_observer->m_verticalPosition, m_observer->m_verticalExtent,
                                              m_observer->m_scrollRange, m_observer->m_verticalHighlight, 0);
        }
    }
}

void CHBEZWorkerThread::selectPanel(int panel)
{
    CHBTrace trace(&tracePanel);
    trace.info(s_currentPanel, panel);
    if (!m_panels->hasPanel(panel))
        hbAssertFailed(2425, s_file);
    else if (!m_front)
        hbAssertFailed(2425, s_file);
    else if (m_front->m_panel != panel)
        m_front->selectPanel(panel);
}

void CHBEZWorkerThread::processHistory(const CBrowserHistoryMsg *msg)
{
    CHBTrace trace(&traceMessage);
    if (!m_front) {
        hbAssertFailed(2107, s_file);
        return;
    }
    int steps = msg->m_steps;
    if (steps) {
        selectPanel(msg->m_panel);
        void *browser = m_front->browser();
        void *pane = m_front->pane(m_front->m_panel);
        PageEventTarget target;
        PageElementInfo info;
        getEventTarget(browser, pane, &target, 0, 0);
        if (!getElementInfo(browser, target.m_kind, target.m_element, &info))
            trace.warning(s_elementInfoFailed);
        if ((info.m_flags & 0xf0) == 0x50 && info.m_type == 11)
            closeSelectBox(paneDocument(pane));
        destroyElementInfo(&info);
        m_front->goHistory(steps);
    }
    trace.info(s_history, steps);
}

void CHBEZWorkerThread::processKey(const CBrowserKeyMsg *msg)
{
    CHBTrace trace(&traceKey);
    if (!m_front) {
        hbAssertFailed(800, s_file);
        return;
    }
    selectPanel(msg->m_panel);
    switch (msg->m_key) {
    case 1:
        trace.info(s_enter);
        m_front->keyDown(0x1000a, 13);
        m_front->keyUp(0x1000a, 13);
        break;
    case 3:
        trace.info(s_pageUp);
        if (m_observer->m_focusEnabled) {
            m_observer->m_focus.m_direction = 0;
            m_observer->m_focus.m_pending = 1;
        }
        m_front->keyDown(0x10021, 0);
        m_front->keyUp(0x10021, 0);
        break;
    case 4:
        trace.info(s_pageDown);
        if (m_observer->m_focusEnabled) {
            m_observer->m_focus.m_direction = 1;
            m_observer->m_focus.m_pending = 1;
        }
        m_front->keyDown(0x10022, 0);
        m_front->keyUp(0x10022, 0);
        break;
    case 7:
        trace.info(s_left);
        m_front->keyDown(0x10025, 0);
        m_front->keyUp(0x10025, 0);
        break;
    case 8:
        trace.info(s_right);
        m_front->keyDown(0x10027, 0);
        m_front->keyUp(0x10027, 0);
        break;
    case 9:
        trace.info(s_up);
        m_front->keyDown(0x10026, 0);
        m_front->keyUp(0x10026, 0);
        break;
    case 10:
        trace.info(s_down);
        m_front->keyDown(0x10028, 0);
        m_front->keyUp(0x10028, 0);
        break;
    case 2:
        trace.info(s_escape);
        if (!m_front)
            hbAssertFailed(854, s_file);
        else {
            m_front->keyDown(0x1001b, 0);
            m_front->keyUp(0x1001b, 0);
        }
        break;
    default:
        trace.info(s_key, msg->m_key);
        break;
    }
}
