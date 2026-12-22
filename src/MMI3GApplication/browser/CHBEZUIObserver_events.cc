/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CBrowserButtonDataC1EiiiRK9CHBStringii=0x083a3828 _ZN18CBrowserButtonDataD1Ev=0x083a3858 _ZN20CBrowserFocusElementC1ERKiS1_S1_S1_S1_S1_RK9CHBStringS1_=0x083a4b70 _ZN20CBrowserFocusElementD1Ev=0x083a4bb4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1EPKcj=0x08078018 _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 */
#define CHBSTRING_SIZED_CTOR
#include "CHBEZWorkerThread.h"

extern const char s_file[] __asm__("s_094eeb78");
extern const char s_url[] __asm__("s_094f0550");
extern const char s_focusInfo[] __asm__("s_094f0570");
extern const char s_true[] __asm__("s_094eedd4");
extern const char s_false[] __asm__("s_094eeddc");
extern const char s_noButtonEvent[] __asm__("s_094f045c");
extern const char s_add[] __asm__("s_094f0494");
extern const char s_deleteAll[] __asm__("s_094f0498");
extern const char s_unknownAction[] __asm__("s_094f04a4");
extern const char s_accept[] __asm__("s_094f04ac");
extern const char s_prev[] __asm__("s_094f04b4");
extern const char s_help[] __asm__("s_094f04bc");
extern const char s_reset[] __asm__("s_094f04c4");
extern const char s_options[] __asm__("s_094f04cc");
extern const char s_delete[] __asm__("s_094f04d4");
extern const char s_vendor[] __asm__("s_094f04dc");
extern const char s_experimental[] __asm__("s_094f04e4");
extern const char s_unknownType[] __asm__("s_094f04ec");
extern const char s_no[] __asm__("s_094f04f4");
extern const char s_yes[] __asm__("s_094f04f8");
extern const char s_button[] __asm__("s_094f04fc");
extern const char s_noLabel[] __asm__("s_094efd24");

extern const CHBTraceInfo traceWarning __asm__("d_09cd9a08");
extern const CHBTraceInfo traceObserver __asm__("d_09cd99e4");


struct PageEventTarget {
    int m_kind;
    int m_4[4];
    int m_element;
    int m_24[29];
};

struct CPageWindow {
    int m_0[38];
    void *m_browser;
};

struct CPageText {
    int m_0[4];
    char m_text[1];
};

class CBrowserFocusElement {
public:
    CBrowserFocusElement(const int &panel, const int &first, const int &found, const int &last,
                         const int &firstVisible, const int &lastVisible, const CHBString &url, const int &type);
    ~CBrowserFocusElement();

private:
    int m_0[8];
};

class CBrowserButtonData {
public:
    CBrowserButtonData(int panel, int action, int type, const CHBString &label, int argument, int index);
    ~CBrowserButtonData();

private:
    int m_0[6];
};

void postEvent(const CBrowserFocusElement &data) __asm__("FUN_083ba004");
void postEvent(const CBrowserButtonData &data) __asm__("FUN_083b9b8c");
void getEventTarget(void *browser, void *pane, PageEventTarget *target, int a, int b) __asm__("FUN_08a44b68");
CPageWindow *pageWindow(int panel) __asm__("FUN_08a02950");
int targetType(PageEventTarget target) __asm__("FUN_08a0eb58");
void *targetUrl(PageEventTarget target) __asm__("FUN_08a0ea48");
CPageText *lockPageText(void *text) __asm__("FUN_08b03e80");
void unlockPageText(void *text) __asm__("FUN_08b03ea8");
void freePageText(void *text) __asm__("FUN_08aee888");
int firstFocus(int panel) __asm__("FUN_08a0e1b8");
int lastFocus(int panel) __asm__("FUN_08a0e318");
int findFocus(int panel, int direction, int visible) __asm__("FUN_08a0e91c");

void CHBEZUIObserver::handleFocusInfo(unsigned panel)
{
    CHBTrace trace(&traceObserver);
    int element = 0;
    CPageWindow *window = pageWindow(panel);
    if (window) {
        PageEventTarget target;
        getEventTarget(window->m_browser, window, &target, 0, 0);
        element = target.m_element;
        int kind = targetType(target);
        int type = errorCode(kind);
        CHBString url;
        void *text = targetUrl(target);
        if (text) {
            url = CHBString(lockPageText(text)->m_text);
            unlockPageText(text);
            freePageText(text);
        }
        int first = firstFocus(panel);
        int last = lastFocus(panel);
        int isFirst = 0;
        int isLast = 0;
        int found = 0;
        if (first == element)
            isFirst = 1;
        if (last == element)
            isLast = 1;
        if (element)
            found = 1;
        int firstVisible = findFocus(panel, 0, 1);
        int lastVisible = findFocus(panel, 5, 1);
        int isFirstVisible = 0;
        int isLastVisible = 0;
        if (firstVisible == element)
            isFirstVisible = 1;
        if (lastVisible == element)
            isLastVisible = 1;
        trace.info(s_url, url.c_str());
        trace.info(s_focusInfo, isFirst ? s_true : s_false, isLast ? s_true : s_false, isFirstVisible ? s_true : s_false,
                   isLastVisible ? s_true : s_false, type);
        postEvent(CBrowserFocusElement(panel, isFirst, found, isLast, isFirstVisible, isLastVisible, url, type));
    }
}

void CHBEZUIObserver::handleWmlButtons(const CBrowserButtonEvent *event)
{
    CHBTrace trace(&traceWarning);
    if (!m_front) {
        hbAssertFailed(1822, s_file);
        return;
    }
    if (!event) {
        trace.error(s_noButtonEvent);
        return;
    }
    CHBString action;
    switch (event->m_action) {
    case 0:
        action = s_add;
        break;
    case 1:
        action = s_deleteAll;
        break;
    default:
        action = s_unknownAction;
        break;
    }
    CHBString typeName;
    int type = 0;
    switch (event->m_type) {
    case 1:
        type = 1;
        typeName = s_accept;
        break;
    case 2:
        type = 2;
        typeName = s_prev;
        break;
    case 3:
        type = 3;
        typeName = s_help;
        break;
    case 4:
        type = 4;
        typeName = s_reset;
        break;
    case 5:
        type = 5;
        typeName = s_options;
        break;
    case 6:
        type = 6;
        typeName = s_delete;
        break;
    case 7:
        type = 7;
        typeName = s_vendor;
        break;
    case 8:
        type = 8;
        typeName = s_experimental;
        break;
    default:
        typeName = s_unknownType;
        break;
    }
    CHBString label(s_noLabel);
    if (event->m_action == 0)
        label = CHBString(event->m_label, event->m_labelSize);
    CHBString optional(s_no);
    if (event->m_optional)
        optional = s_yes;
    trace.info(s_button, action.c_str(), event->m_argument, label.c_str(), event->m_labelSize, typeName.c_str(),
               optional.c_str());
    if (event->m_action == 0) {
        CBrowserButtonData data(m_front->m_panel, 1, type, label, event->m_argument, m_buttonCount);
        postEvent(data);
        m_buttonCount++;
    } else if (event->m_action == 1) {
        int panel = m_front->m_panel;
        m_buttonCount = 0;
        postEvent(CBrowserButtonData(panel, 0, 0, label, 0, 0));
    }
}
