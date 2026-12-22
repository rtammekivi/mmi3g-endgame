/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CBrowserErrorDataC1ERKii=0x083a54fc _ZN17CBrowserErrorDataD1Ev=0x083a5510 _ZN26CBrowserHistoryClearedDataC1Ev=0x083a5b5c _ZN26CBrowserHistoryClearedDataD1Ev=0x083a5b6a _ZN24CBrowserCacheDeletedDataC1Ev=0x083a59e8 _ZN24CBrowserCacheDeletedDataD1Ev=0x083a59f6 _ZN16CBrowserLoadDataC1ERKiS1_=0x083a40d4 _ZN16CBrowserLoadDataD1Ev=0x083a40ea _ZN17CBrowserPanelDataC1ERKi=0x083a46ec _ZN17CBrowserPanelDataD1Ev=0x083a46fe _ZN22CBrowserWindowSettingsD1Ev=0x08f668f4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBEZWorkerThread.h"

extern const char s_file[] __asm__("s_094ece74");
extern const char s_newWindow[] __asm__("s_094edf10");
extern const char s_clearHistory[] __asm__("s_094edf44");
extern const char s_closeWindow[] __asm__("s_094edf64");
extern const char s_deleteCache[] __asm__("s_094edf84");
extern const char s_reload[] __asm__("s_094edfa4");
extern const char s_restart[] __asm__("s_094edfbc");
extern const char s_restarted[] __asm__("s_094edfdc");
extern const char s_resume[] __asm__("s_094ee008");
extern const char s_stopLoading[] __asm__("s_094ee020");
extern const char s_closeConnections[] __asm__("s_094ee040");
extern const char s_suspend[] __asm__("s_094ee078");
extern const char s_activateWindow[] __asm__("s_094ee094");
extern const char s_deleteAllCookies[] __asm__("s_094ee0b4");
extern const char s_keyUpDown[] __asm__("s_094ee0d8");
extern const char s_default[] __asm__("s_094ee0f4");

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

class CBrowserHistoryClearedData {
public:
    CBrowserHistoryClearedData();
    ~CBrowserHistoryClearedData();

private:
    int m_0;
};

class CBrowserCacheDeletedData {
public:
    CBrowserCacheDeletedData();
    ~CBrowserCacheDeletedData();

private:
    int m_0;
};

class CBrowserLoadData {
public:
    CBrowserLoadData(const int &state, const int &duration);
    ~CBrowserLoadData();

private:
    int m_0[2];
};

class CHBBrowserSkin {
public:
    static CHBBrowserSkin *instance() __asm__("FUN_083c7a3c");
    virtual ~CHBBrowserSkin();
    virtual void setSkin(int index);
    virtual void attach(void *browser, int index);
};

void postEvent(const CBrowserErrorData &data) __asm__("FUN_083af190");
void postEvent(const CBrowserPanelData &data) __asm__("FUN_083b0520");
void postEvent(const CBrowserHistoryClearedData &data) __asm__("FUN_083b0b10");
void postEvent(const CBrowserCacheDeletedData &data) __asm__("FUN_083b0be0");
void postEvent(const CBrowserLoadData &data) __asm__("FUN_083b0cc8");
void deleteMemoryCache(void *browser) __asm__("FUN_08a40fd4");
void deleteFileCache(void *browser) __asm__("FUN_08a40ff4");
void closeKeepAlive(void *browser) __asm__("FUN_08a44500");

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
            m_observer->m_horizontalHidden = 1;
            m_observer->m_verticalHidden = 1;
        }
        m_front->setVisible(0);
        created = panel;
        if (panel)
            m_panelCount++;
        if (m_panelCount == 1 && m_firstWindow) {
            void *browser = m_front->browser();
            CHBBrowserSkin::instance()->attach(browser, m_skinIndex);
            m_firstWindow = 0;
        }
        applySettings(msg->settings());
    }
    postEvent(CBrowserPanelData(created));
}

#define HB_CHECK(condition, line) ((condition) ? true : (hbAssertFailed(line, s_file), false))

void CHBEZWorkerThread::processCommand(const CBrowserCommandMsg *msg)
{
    CHBTrace trace(&traceMessage);
    int command = msg->m_command;
    if (command == 11 || command == 12) {
        processScroll(msg);
        return;
    }
    if (usesPanel(command))
        selectPanel(msg->m_panel);
    switch (command) {
    case 1:
        trace.info(s_clearHistory);
        if (HB_CHECK(m_front, 590)) {
            m_front->clearHistory();
            postEvent(CBrowserHistoryClearedData());
        } else {
            postEvent(CBrowserErrorData(0x80000003, 0));
        }
        break;
    case 2:
        trace.info(s_closeWindow);
        if (!m_front)
            hbAssertFailed(607, s_file);
        else {
            m_front->closePanel(msg->m_panel);
            m_panelCount--;
        }
        break;
    case 3:
        trace.info(s_deleteCache);
        if (HB_CHECK(m_front, 615)) {
            deleteMemoryCache(m_front->browser());
            deleteFileCache(m_front->browser());
            postEvent(CBrowserCacheDeletedData());
        } else {
            postEvent(CBrowserErrorData(0x80000005, 0));
        }
        break;
    case 4:
        trace.info(s_reload);
        if (!m_observer)
            hbAssertFailed(633, s_file);
        else if (!m_front)
            hbAssertFailed(633, s_file);
        else {
            m_observer->m_focus.m_element = 0;
            m_observer->m_focus.m_pending = 0;
            m_front->reload(0);
        }
        break;
    case 5:
        trace.info(s_restart);
        restart();
        trace.info(s_restarted);
        break;
    case 6:
        trace.info(s_resume);
        if (!m_front)
            hbAssertFailed(648, s_file);
        else
            m_front->close();
        break;
    case 7:
        trace.info(s_stopLoading);
        if (!m_front)
            hbAssertFailed(653, s_file);
        else {
            m_front->stopLoading();
            if (m_closeConnections) {
                trace.info(s_closeConnections);
                closeKeepAlive(m_front->browser());
            }
        }
        break;
    case 8:
        trace.info(s_suspend);
        if (!m_front)
            hbAssertFailed(666, s_file);
        else
            m_front->suspend();
        break;
    case 9:
        trace.info(s_activateWindow);
        if (!m_panels.get())
            hbAssertFailed(674, s_file);
        else if (!m_observer)
            hbAssertFailed(674, s_file);
        else if (!m_front)
            hbAssertFailed(674, s_file);
        else {
            m_observer->m_panelHeight = m_panels->height(msg->panel());
            m_observer->m_panelWidth = m_panels->width(msg->panel());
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
            if (m_observer->m_scrollbars != 2) {
                m_observer->m_horizontalHidden = 1;
                m_observer->m_verticalHidden = 1;
            }
            m_observer->updateLayout(m_front->window(), m_front->m_panel);
            int duration = 0;
            postEvent(CBrowserLoadData(0, duration));
            m_observer->checkFocus(msg->m_panel, 1);
        }
        break;
    case 10:
        trace.info(s_deleteAllCookies);
        if (!m_front)
            hbAssertFailed(719, s_file);
        else {
            m_front->deleteAllCookies();
            m_front->saveCookies(0);
        }
        break;
    case 13: {
        trace.info(s_keyUpDown);
        if (!m_front) {
            hbAssertFailed(727, s_file);
            return;
        }
        int panel;
        int count;
        m_settings.m_progress->takeKeys(&panel, &count);
        if (panel > 0)
            selectPanel(panel);
        if (count > 0)
            for (int i = 0; i < count; i++) {
                m_front->keyDown(0x10026, 0);
                m_front->keyUp(0x10026, 0);
            }
        else
            for (int i = 0; i < -count; i++) {
                m_front->keyDown(0x10028, 0);
                m_front->keyUp(0x10028, 0);
            }
        break;
    }
    default:
        trace.info(s_default);
        break;
    }
}
