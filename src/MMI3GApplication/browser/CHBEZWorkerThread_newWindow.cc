/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CBrowserPanelDataC1ERKi=0x083a46ec _ZN17CBrowserPanelDataD1Ev=0x083a46fe _ZN22CBrowserWindowSettingsD1Ev=0x08f668f4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBEZWorkerThread.h"

extern const char s_file[] __asm__("s_094ece74");
extern const char s_newWindow[] __asm__("s_094edf10");

class CBrowserErrorData {
public:
    CBrowserErrorData(const int &code, int detail);
    ~CBrowserErrorData();

private:
    int m_0[2];
};

class CBrowserPanelData {
public:
    CBrowserPanelData(const int &panel);
    ~CBrowserPanelData();

private:
    int m_0[1];
};

class CBrowserCookieStore {
public:
    static CBrowserCookieStore *instance() __asm__("FUN_083c7a3c");
    virtual ~CBrowserCookieStore();
    virtual void setMode(int mode);
    virtual void attach(void *browser, int mode);
};

void postEvent(const CBrowserErrorData &data) __asm__("FUN_083af190");
void postEvent(const CBrowserPanelData &data) __asm__("FUN_083b0520");

void CHBEZWorkerThread::processNewWindow(const CBrowserNewWindowMsg *msg)
{
    CHBTrace trace(&traceSpeller);
    trace.info(s_newWindow);
    int created = 0;
    if (!m_front)
        hbAssertFailed(456, s_file);
    else if (!m_observer)
        hbAssertFailed(456, s_file);
    else if (!m_engine)
        hbAssertFailed(456, s_file);
    else {
        m_front->setSize(msg->m_width - m_engine->m_barWidth, msg->m_height - m_engine->m_barHeight);
        m_observer->m_panelHeight = msg->m_height;
        m_observer->m_panelWidth = msg->m_width;
        m_observer->m_height = m_observer->m_panelHeight;
        m_observer->m_width = m_observer->m_panelWidth;
        m_observer->m_left = 0;
        m_observer->m_top = 0;
        m_observer->m_horizontalPosition = 0;
        m_observer->m_344 = 0;
        m_observer->m_horizontalExtent = 0;
        m_observer->m_verticalPosition = 0;
        m_observer->m_356 = 0;
        m_observer->m_verticalExtent = 0;
        int panel = m_front->createPanel();
        if (m_observer->m_scrollbars != 2) {
            m_observer->m_verticalHidden = 1;
            m_observer->m_horizontalHidden = 1;
        }
        m_front->setVisible(0);
        created = panel;
        if (panel)
            m_panelCount++;
        if (m_panelCount == 1 && m_firstWindow) {
            void *browser = m_front->browser();
            CBrowserCookieStore::instance()->attach(browser, m_cookieMode);
            m_firstWindow = 0;
        }
        applySettings(msg->settings());
    }
    postEvent(CBrowserPanelData(created));
}
