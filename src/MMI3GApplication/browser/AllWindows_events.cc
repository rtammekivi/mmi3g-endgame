/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "AllWindows.h"

extern const char s_linksVisibleNoWindow[] __asm__("s_094eb7bc");
extern const char s_linksVisible[] __asm__("s_094eb794");
extern const char s_linksVisibleNoHandle[] __asm__("s_094eb7f0");
extern const char s_true[] __asm__("s_094eb784");
extern const char s_false[] __asm__("s_094eb78c");
extern const char s_add[] __asm__("s_094eb828");
extern const char s_deleteAll[] __asm__("s_094eb82c");
extern const char s_wmlButtons[] __asm__("s_094eb838");
extern const char s_wmlButtonsNoWindow[] __asm__("s_094eb884");
extern const char s_wmlButtonsNoHandle[] __asm__("s_094eb8b0");
extern const char s_unsecurePage[] __asm__("s_094eb930");
extern const char s_unsecurePageNoWindow[] __asm__("s_094eb94c");
extern const char s_scrollInfo[] __asm__("s_094eb984");
extern const char s_scrollInfoNoWindow[] __asm__("s_094eb9a0");
extern const char s_linkState[] __asm__("s_094eba6c");
extern const char s_linkStateNoWindow[] __asm__("s_094eba8c");
extern const char s_titleNoWindow[] __asm__("s_094ebae4");
extern const char s_scriptPrompt[] __asm__("s_094ebc54");
extern const char s_scriptPromptNoWindow[] __asm__("s_094ebc6c");
extern const char s_scriptPromptNoHandle[] __asm__("s_094ebc94");
extern const char s_scriptConfirm[] __asm__("s_094ebcbc");
extern const char s_scriptConfirmNoWindow[] __asm__("s_094ebcd8");
extern const char s_scriptConfirmNoHandle[] __asm__("s_094ebd00");
extern const char s_httpLogin[] __asm__("s_094ebd8c");
extern const char s_httpLoginNoWindow[] __asm__("s_094ebda4");
extern const char s_httpLoginNoHandle[] __asm__("s_094ebdc8");
extern const char s_htmlSpeller[] __asm__("s_094ebdec");
extern const char s_htmlSpellerNoWindow[] __asm__("s_094ebe00");
extern const char s_htmlSpellerNoHandle[] __asm__("s_094ebe20");
extern const char s_canOpenNoWindow[] __asm__("s_094ebe44");
extern const char s_canOpenNoHandle[] __asm__("s_094ebe68");
extern const char s_acceptCookie[] __asm__("s_094ebee4");
extern const char s_acceptCookieNoWindow[] __asm__("s_094ebf0c");
extern const char s_acceptCookieNoHandle[] __asm__("s_094ebf30");

void AllWindows::processEvent(const CWindowEvent<CLinksVisibleData> &event)
{
    CHBMutexGuard guard(&m_mutex);
    CHBTrace trace(&traceWindow);
    const CLinksVisibleData &data = event.data();
    if (data.m_window) {
        WndSession *window = find(data.m_window);
        if (window) {
            const char *visible = data.m_hasLinks ? s_true : s_false;
            trace.info(s_linksVisible, visible);
            window->updateVisibleAreaHasLinks(data.m_hasLinks);
        } else
            trace.warning(s_linksVisibleNoWindow);
    } else
        trace.warning(s_linksVisibleNoHandle);
}

void AllWindows::processEvent(const CWindowEvent<CWmlButtonData> &event)
{
    CHBMutexGuard guard(&m_mutex);
    CHBTrace trace(&traceWindow);
    const CWmlButtonData &data = event.data();
    if (data.m_window) {
        WndSession *window = find(data.m_window);
        if (window) {
            const char *action = data.m_event == 1 ? s_add : s_deleteAll;
            trace.info(s_wmlButtons, action, data.type(), data.label().c_str(), data.argument(), data.index());
            int buttonEvent = data.event();
            int type = data.type();
            CHBString label = data.label();
            int argument = data.argument();
            int index = data.index();
            window->updateWmlButtons(buttonEvent, type, label, argument, index);
        } else
            trace.warning(s_wmlButtonsNoWindow);
    } else
        trace.warning(s_wmlButtonsNoHandle);
}

void AllWindows::processEvent(const CWindowEvent<CUnsecurePageData> &event)
{
    CHBMutexGuard guard(&m_mutex);
    const CUnsecurePageData &data = event.data();
    CHBTrace trace(&traceDialog);
    trace.info(s_unsecurePage);
    int id = data.m_window;
    WndSession *window = find(id);
    if (window) {
        int kind = data.kind();
        CHBString url = data.url();
        CHBString title = data.title();
        CHBString text = data.text();
        window->loadUnsecurePage(kind, url, title, text);
    } else
        trace.warning(s_unsecurePageNoWindow, id);
}

void AllWindows::processEvent(const CWindowEvent<CScrollData> &event)
{
    CHBMutexGuard guard(&m_mutex);
    const CScrollData &data = event.data();
    CHBTrace trace(&traceWindow);
    trace.info(s_scrollInfo);
    int id = data.m_window;
    WndSession *window = find(id);
    if (window)
        window->updateScrollInfo(data.left(), data.top(), data.width(), data.height());
    else
        trace.warning(s_scrollInfoNoWindow, id);
}

void AllWindows::processEvent(const CWindowEvent<CLinkStateData> &event)
{
    CHBMutexGuard guard(&m_mutex);
    CHBTrace trace(&traceWindow);
    const CLinkStateData &data = event.data();
    trace.info(s_linkState, data.url().c_str());
    int id = data.m_window;
    WndSession *window = find(id);
    if (window) {
        int left = data.m_left;
        int top = data.m_top;
        int width = data.m_width;
        int height = data.m_height;
        int index = data.m_index;
        CHBString url = data.url();
        int type = data.type();
        window->updateLinkState(left, top, width, height, index, url, type);
    } else
        trace.warning(s_linkStateNoWindow, id);
}

void AllWindows::processEvent(const CWindowEvent<CTitleData> &event)
{
    CHBMutexGuard guard(&m_mutex);
    const CTitleData &data = event.data();
    CHBTrace trace(&traceWindow);
    int id = data.m_window;
    WndSession *window = find(id);
    if (window)
        window->setTitle(data.title());
    else
        trace.warning(s_titleNoWindow, id);
}

void AllWindows::processEvent(const CWindowEvent<CScriptPromptData> &event)
{
    CHBMutexGuard guard(&m_mutex);
    const CScriptPromptData &data = event.data();
    CHBTrace trace(&traceDialog);
    trace.info(s_scriptPrompt);
    if (data.m_window) {
        WndSession *window = find(data.m_window);
        if (window) {
            CHBString text = data.text();
            CHBString input = data.input();
            int maxLength = data.maxLength();
            window->scriptPrompt(text, input, maxLength);
        } else
            trace.warning(s_scriptPromptNoWindow);
    } else
        trace.warning(s_scriptPromptNoHandle);
}

void AllWindows::processEvent(const CWindowEvent<CScriptConfirmData> &event)
{
    CHBMutexGuard guard(&m_mutex);
    const CScriptConfirmData &data = event.data();
    CHBTrace trace(&traceDialog);
    trace.info(s_scriptConfirm);
    if (data.m_window) {
        WndSession *window = find(data.m_window);
        if (window) {
            window->scriptConfirm(data.text(), data.accept(), data.decline());
        } else
            trace.warning(s_scriptConfirmNoWindow);
    } else
        trace.warning(s_scriptConfirmNoHandle);
}

void AllWindows::processEvent(const CWindowEvent<CHttpLoginData> &event)
{
    CHBMutexGuard guard(&m_mutex);
    const CHttpLoginData &data = event.data();
    CHBTrace trace(&traceDialog);
    trace.info(s_httpLogin);
    if (data.m_window) {
        WndSession *window = find(data.m_window);
        if (window) {
            window->httpLogin(data.url(), data.realm(), data.user());
        } else
            trace.warning(s_httpLoginNoWindow);
    } else
        trace.warning(s_httpLoginNoHandle);
}

void AllWindows::processEvent(const CWindowEvent<CHtmlSpellerData> &event)
{
    CHBMutexGuard guard(&m_mutex);
    const CHtmlSpellerData &data = event.data();
    CHBTrace trace(&traceDialog);
    trace.info(s_htmlSpeller);
    if (data.m_window) {
        WndSession *window = find(data.m_window);
        if (window) {
            CHBString name = data.name();
            CHBString text = data.text();
            CHBString format = data.format();
            int maxLength = data.maxLength();
            int type = data.type();
            window->htmlSpeller(name, text, format, maxLength, type);
        } else
            trace.warning(s_htmlSpellerNoWindow);
    } else
        trace.warning(s_htmlSpellerNoHandle);
}

void AllWindows::processEvent(const CWindowEvent<CCanOpenWindowData> &event)
{
    CHBMutexGuard guard(&m_mutex);
    const CCanOpenWindowData &data = event.data();
    if (data.m_window) {
        WndSession *window = find(data.m_window);
        if (window)
            window->canOpenWindow(data.url(), data.m_width, data.m_height);
        else {
            CHBTrace trace(&traceDialog);
            trace.warning(s_canOpenNoWindow);
        }
    } else {
        CHBTrace trace(&traceDialog);
        trace.warning(s_canOpenNoHandle);
    }
}

void AllWindows::processEvent(const CWindowEvent<CAcceptCookieData> &event)
{
    CHBMutexGuard guard(&m_mutex);
    const CAcceptCookieData &data = event.data();
    CHBTrace trace(&traceDialog);
    if (data.m_window) {
        WndSession *window = find(data.m_window);
        if (window) {
            trace.info(s_acceptCookie, data.url().c_str(), data.text().c_str());
            window->acceptCookie(data.url(), data.text());
        } else
            trace.warning(s_acceptCookieNoWindow);
    } else
        trace.warning(s_acceptCookieNoHandle);
}
