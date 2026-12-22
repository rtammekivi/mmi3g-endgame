/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CBrowserEfiDataC1ERKiRK9CHBString=0x083a55dc _ZN15CBrowserEfiDataD1Ev=0x083a55f8 _ZN19CBrowserElementDataC1EiiRK9CHBString=0x083a49e4 _ZN19CBrowserElementDataD1Ev=0x083a4a00 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBEZWorkerThread.h"

extern const char s_file[] __asm__("s_094ece74");
extern const char s_drag[] __asm__("s_094ee27c");
extern const char s_wrongEvent[] __asm__("s_094ee2bc");

extern const CHBTraceInfo traceMouse __asm__("d_09cd999c");
extern CHBEZWorkerThread *browserWorker __asm__("d_09a37738");

class CBrowserElementData {
public:
    CBrowserElementData(int type, int flags, const CHBString &url);
    ~CBrowserElementData();

private:
    int m_0[3];
};

class CBrowserEfiData {
public:
    CBrowserEfiData(const int &panel, const CHBString &name);
    ~CBrowserEfiData();

private:
    int m_0[2];
};

struct FocusedPane {
    int m_0[1486];
    int m_document;
};

struct PageElement {
    int isLink() const { return m_kind & 1; }
    int isImage() const { return (m_kind >> 1) & 1; }
    int isMap() const { return (m_kind >> 2) & 1; }
    int isScript() const { return (m_kind >> 3) & 1; }

    int type() const { return m_kind & 0xf0; }

    unsigned m_kind;
    int m_4[2];
    void *m_url;
    int m_16[3];
    unsigned m_formType;
    int m_32;
};

void postEvent(const CBrowserElementData &data) __asm__("FUN_083b1f7c");
void postEvent(const CBrowserEfiData &data) __asm__("FUN_083b272c");
void panePosition(int document, int *x, int *y) __asm__("FUN_08a3842c");
int getElementAt(void *browser, FocusedPane *pane, int x, int y, PageElement *element) __asm__("FUN_08a44450");
void destroyElement(PageElement *element) __asm__("FUN_08ac9858");
const char *lockText(void *text) __asm__("FUN_08b03e80");
void unlockText(void *text) __asm__("FUN_08b03ea8");
void efiCallback(void *browser, void *context, const char *name) __asm__("FUN_083b274c");

void CHBEZWorkerThread::processMouse(const CBrowserMouseMsg *msg)
{
    CHBTrace trace(&traceMouse);
    if (!m_front) {
        hbAssertFailed(1003, s_file);
        return;
    }
    int event = msg->m_event;
    int x = -1;
    int y = -1;
    int panel = -1;
    int kind = 0;
    switch (event) {
    case 4:
        kind = 3;
        m_settings.m_mouse->takeDown(&panel, &x, &y);
        break;
    case 3:
        kind = 4;
        m_settings.m_mouse->takeClick(&panel, &x, &y);
        break;
    case 2:
        kind = 5;
        m_settings.m_mouse->takeUp(&panel, &x, &y);
        break;
    case 1:
        trace.info(s_drag);
        break;
    case 5:
        m_settings.m_mouse->takeMove(&panel, &x, &y);
        break;
    default:
        trace.warning(s_wrongEvent, event);
        break;
    }
    selectPanel(panel);
    if (event == 5) {
        FocusedPane *pane = (FocusedPane *)m_front->pane(m_front->m_panel)->m_focused;
        if (pane) {
            int left;
            int top;
            PageElement element;
            panePosition(pane->m_document, &left, &top);
            if (getElementAt(m_front->browser(), pane, x - left, y - top, &element)) {
                int type;
                switch (element.type()) {
                case 0x30:
                    type = 2;
                    break;
                case 0x10:
                    type = 1;
                    break;
                case 0x20:
                    type = 6;
                    break;
                case 0x40:
                    type = 3;
                    break;
                case 0x60:
                    type = 5;
                    break;
                case 0x50:
                    type = 4;
                    switch (element.m_formType) {
                    case 0:
                        type = 7;
                        break;
                    case 1:
                        type = 8;
                        break;
                    case 2:
                        type = 9;
                        break;
                    case 3:
                        type = 10;
                        break;
                    case 4:
                        type = 11;
                        break;
                    case 5:
                        type = 12;
                        break;
                    case 6:
                        type = 13;
                        break;
                    case 7:
                        type = 14;
                        break;
                    case 8:
                        type = 15;
                        break;
                    case 9:
                        type = 16;
                        break;
                    case 10:
                        type = 17;
                        break;
                    case 11:
                        type = 18;
                        break;
                    }
                    break;
                default:
                    type = 0;
                    break;
                }
                int flags = 0;
                if (element.isLink())
                    flags = 1;
                if (element.isImage())
                    flags |= 2;
                if (element.isMap())
                    flags |= 4;
                if (element.isScript())
                    flags |= 8;
                CHBString url;
                void *text = element.m_url;
                if (text) {
                    url = CHBString(lockText(text) + 16);
                    unlockText(text);
                }
                destroyElement(&element);
                if (m_lastElement.m_type != type || m_lastElement.m_flags != flags || m_lastElement.m_url != url) {
                    m_lastElement.m_type = type;
                    m_lastElement.m_flags = flags;
                    m_lastElement.m_url = url;
                    CBrowserElementData data(type, flags, CHBString(url));
                    postEvent(data);
                }
            }
        }
    } else
        m_front->mouse(kind, x, y, 0, 0);
}

void efiCallback(void *browser, void *context, const char *name)
{
    CHBString text(name);
    if (browserWorker)
        postEvent(CBrowserEfiData(browserWorker->currentPanel(), text));
}
