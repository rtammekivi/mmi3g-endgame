/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CBrowserTextDataC1ERKiRK9CHBStringS4_S4_iS1_=0x083a52fc _ZN16CBrowserTextDataD1Ev=0x083a5344 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBEZWorkerThread.h"

extern const char s_file[] __asm__("s_094eeb78");
extern const char s_textEditor[] __asm__("s_094ef574");
extern const char s_defaultText[] __asm__("s_094ef5dc");
extern const char s_elementInfoFailed[] __asm__("s_094ef608");

extern const CHBTraceInfo traceObserver __asm__("d_09cd9a08");

enum { TextLimit = 100000 };

struct PageElementInfo {
    unsigned m_flags;
    int m_4[6];
    int m_type;
    void *m_text;
};

struct PageEventTarget {
    int m_kind;
    int m_4[4];
    int m_element;
    int m_24[29];
};

class CBrowserTextData {
public:
    CBrowserTextData(const int &window, const CHBString &title, const CHBString &text, const CHBString &label,
                     int isPassword, const int &maximumLength);
    ~CBrowserTextData();

private:
    int m_0[6];
};

void postEvent(const CBrowserTextData &data) __asm__("FUN_083b701c");
char *allocateMemory(unsigned size) __asm__("FUN_0805e5e0");
void freeMemory(void *memory) __asm__("FUN_0805e7a0");
void *inputLabel(int element) __asm__("FUN_08a0e9f0");
const char *lockText(void *text) __asm__("FUN_08b03f08");
void unlockText(void *text) __asm__("FUN_08b03f30");
void getEventTarget(void *browser, void *pane, PageEventTarget *target, int a, int b) __asm__("FUN_08a44b68");
int getElementInfo(void *browser, int kind, int element, PageElementInfo *info) __asm__("FUN_08a44484");
void destroyElementInfo(PageElementInfo *info) __asm__("FUN_08ac9858");

int CHBEZUIObserver::openTextEditor(int, const CBrowserTextEditEvent *event)
{
    CHBTrace trace(&traceObserver);
    if ((!m_front && (hbAssertFailed(1595, s_file), 1)) || (!event && (hbAssertFailed(1595, s_file), 1)))
        return 2;
    int x = event->m_x;
    int y = event->m_y;
    int cursorWidth = event->m_width;
    int height = event->m_height;
    int isMultiLine = event->m_flags & 1;
    int fontHeight = event->m_height - 4;
    int cursorHeight = event->m_height;
    int isPassword = event->m_flags & 4;
    int maximumLength = event->m_maximumLength;
    trace.info(s_textEditor, x, y, event->m_width, height, maximumLength, isMultiLine, fontHeight, isPassword,
               cursorWidth, cursorHeight);
    int size = 0;
    int window = m_front->currentPanel();
    int hidden = isPassword != 0;
    CHBString label;
    CHBString title;
    m_inputPanel = event->m_input.m_element;
    m_front->getInput(m_inputPanel, 0, &size);
    m_inputDefault = 0;
    if (size > 1 && size < TextLimit) {
        char *text = allocateMemory(size);
        if (text) {
            m_front->getInput(m_inputPanel, text, &size);
            m_inputDefault = CHBString(text);
            freeMemory(text);
        }
        trace.info(s_defaultText, m_inputDefault.c_str(), m_inputDefault.size() + 1);
    }
    void *text = inputLabel(event->m_input.m_element);
    if (text) {
        label = CHBString(lockText(text));
        unlockText(text);
    }
    void *browser = m_front->browser();
    CBrowserPane *pane = m_front->pane(m_front->currentPanel());
    PageEventTarget target;
    PageElementInfo info;
    getEventTarget(browser, pane, &target, 0, 0);
    if (!getElementInfo(browser, target.m_kind, target.m_element, &info))
        trace.warning(s_elementInfoFailed);
    if ((info.m_flags & 0xf0) == 0x50) {
        void *text = info.m_text;
        if (text) {
            title = CHBString(lockText(text));
            unlockText(text);
        }
    }
    destroyElementInfo(&info);
    postEvent(CBrowserTextData(window, title, m_inputDefault, label, hidden, maximumLength));
    return 1;
}
