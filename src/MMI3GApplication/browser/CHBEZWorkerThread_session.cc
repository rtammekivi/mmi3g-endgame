/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CBrowserFrontC1Ev=0x083abbc4 _ZN13CBrowserFrontD1Ev=0x083abf5c _ZN14CBrowserEngineC1EPiiiiR21CBrowserEventHandlers=0x083c1178 _ZN15CHBEZUIObserverC1EP13CBrowserFront16CBrowserQueuePtrR21CBrowserEventHandlersP14CBrowserEngine=0x083b3c04 _ZN16CBrowserQueuePtrC1ERKS_=0x0839ef20 _ZN16CBrowserQueuePtrD1Ev=0x0839ef38 _ZN16CBrowserTimerMsgC1Eiii=0x083a6428 _ZN17CBrowserNetAccessC1Ev=0x083c49b4 _ZN17CBrowserPanelDataC1ERKi=0x083a46ec _ZN17CBrowserPanelDataD1Ev=0x083a46fe _ZN18CBrowserFileAccessC1Eiiii=0x083c4be0 _ZN19CBrowserPreferencesD1Ev=0x08f664c4 _ZN20CBrowserSystemAccessC1Ev=0x083c6398 _ZN20CBrowserTimerControlC1Ei=0x083bec38 _ZN22CBrowserWindowSettingsD1Ev=0x08f668f4 _ZN23CBrowserPreferencesDataC1ERKi=0x083a424c _ZN23CBrowserPreferencesDataD1Ev=0x083a425e _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 */
#include "CHBEZWorkerThread.h"

extern const char s_file[] __asm__("s_094ece74");
extern const char s_scrollTo[] __asm__("s_094ed78c");
extern const char s_scrollBy[] __asm__("s_094ed798");
extern const char s_scroll[] __asm__("s_094ed7a4");
extern const char s_noFocusedPane[] __asm__("s_094ed7d0");
extern const char s_dns[] __asm__("s_094ed7fc");
extern const char s_newTimerMsg[] __asm__("s_094ed814");
extern const char s_timerMsgPending[] __asm__("s_094ed84c");
extern const char s_deleteBrowser[] __asm__("s_094ed884");
extern const char s_removeFailed[] __asm__("s_094ed8a8");
extern const char s_createBrowser[] __asm__("s_094ed8ec");
extern const char s_canOpen[] __asm__("s_094edea4");
extern const char s_noReply[] __asm__("s_094edec4");
extern const char s_noPanel[] __asm__("s_094edef4");
extern const char s_preferences[] __asm__("s_094ee10c");

class CBrowserPanelData {
public:
    CBrowserPanelData(const int &panel);
    ~CBrowserPanelData();

private:
    int m_0[1];
};

class CBrowserPreferencesData {
public:
    CBrowserPreferencesData(const int &result);
    ~CBrowserPreferencesData();

private:
    int m_0[1];
};

void postEvent(const CBrowserPanelData &data) __asm__("FUN_083b0520");
void postEvent(const CBrowserPreferencesData &data) __asm__("FUN_083b1368");
void scrollPane(int document, int focused, int x, int y) __asm__("FUN_08a43574");

extern CHBEZWorkerThread *browserWorker __asm__("d_09a37738");

void CHBEZWorkerThread::processScroll(const CBrowserScrollMsg *msg)
{
    CHBTrace trace(&traceMessage);
    if ((!m_front && (hbAssertFailed(928, s_file), 1)) || (!m_observer && (hbAssertFailed(928, s_file), 1)))
        return;
    int panel;
    int x;
    int y;
    int command = msg->m_command;
    if (command == 11)
        m_settings.m_progress->takeScrollBy(&panel, &x, &y);
    else
        m_settings.m_progress->takeScrollTo(&panel, &x, &y);
    if (panel < 0)
        return;
    selectPanel(panel);
    CBrowserPane *pane = m_front->pane(panel);
    if (pane->m_focused) {
        trace.info(s_scroll, command == 12 ? s_scrollTo : s_scrollBy, x, y);
        switch (command) {
        case 12:
            m_front->scrollTo(x, y);
            break;
        case 11:
            if (m_observer->m_focus.m_set) {
                m_observer->m_focus.m_pending = 1;
                if (x == 0 && y > 0)
                    m_observer->m_focus.m_direction = 1;
                else if (x == 0 && y < 0)
                    m_observer->m_focus.m_direction = 0;
                else if (x > 0 && y == 0)
                    m_observer->m_focus.m_direction = 3;
                else if (x < 0 && y == 0)
                    m_observer->m_focus.m_direction = 2;
                else if (x > 0 && y < 0)
                    m_observer->m_focus.m_direction = 4;
                else if (x < 0 && y < 0)
                    m_observer->m_focus.m_direction = 0;
                else if (x > 0 && y > 0)
                    m_observer->m_focus.m_direction = 5;
                else if (x < 0 && y > 0)
                    m_observer->m_focus.m_direction = 1;
            }
            scrollPane(pane->m_document, pane->m_focused, x, y);
            break;
        }
    } else
        trace.info(s_noFocusedPane);
}

void CHBEZWorkerThread::processDns(const CBrowserDnsMsg *msg)
{
    CHBTrace trace(&traceSpeller);
    trace.info(s_dns);
    if (!m_pool)
        hbAssertFailed(2011, s_file);
    else
        m_pool->resolved(msg->id(), msg->host(), msg->address());
    if (!m_queue.get())
        hbAssertFailed(2016, s_file);
    else if (!m_queue->hasTimerMsg()) {
        trace.info(s_newTimerMsg);
        CBrowserTimerMsg *timer = new CBrowserTimerMsg(15, 0, 1);
        m_queue->post(0, timer);
    } else
        trace.info(s_timerMsgPending);
}

void CHBEZWorkerThread::deleteBrowser(bool status)
{
    CHBTrace trace(&traceSpeller);
    trace.info(s_deleteBrowser, status);
    if (m_front) {
        if (!(status & 1))
            m_front->shutdown();
        delete m_front;
        m_front = 0;
    }
    if (m_files) {
        delete m_files;
        m_files = 0;
    }
    if (m_system) {
        delete m_system;
        m_system = 0;
    }
    if (m_net) {
        delete m_net;
        m_net = 0;
    }
    if (m_timers) {
        delete m_timers;
        m_timers = 0;
    }
    int window = 0;
    for (void *node = m_handlers.first(); node; node = m_handlers.next(node)) {
        window = m_handlers.key(node);
        delete m_handlers[window];
        m_handlers[window] = 0;
        if (!m_handlers.remove(window))
            trace.info(s_removeFailed, window);
    }
    if (m_engine) {
        delete m_engine;
        m_engine = 0;
    }
    if (m_observer) {
        delete m_observer;
        m_observer = 0;
    }
    if (m_pool)
        m_pool->clear();
    browserWorker = 0;
    m_204 = 0;
}

void CHBEZWorkerThread::createBrowser()
{
    CHBTrace trace(&traceMessage);
    trace.info(s_createBrowser, m_width, m_height);
    m_front = new CBrowserFront;
    m_files = new CBrowserFileAccess(m_settings.m_files[0], m_settings.m_files[1], m_settings.m_files[2],
                                     m_settings.m_files[3]);
    m_system = new CBrowserSystemAccess;
    m_net = new CBrowserNetAccess;
    CBrowserEngine *engine = new CBrowserEngine(&m_redraw, m_width, m_height, m_depth, m_handlers);
    m_engine = engine;
    m_observer = new CHBEZUIObserver(m_front, m_queue, m_handlers, m_engine);
    if (!m_observer)
        hbAssertFailed(210, s_file);
    else if (engine && m_observer->m_scrollbars == 1) {
        engine->setHorizontalBar(m_horizontalBar);
        engine->setVerticalBar(m_verticalBar);
    }
    m_timers = new CBrowserTimerControl(0);
    if (m_timers && m_engine)
        m_engine->setTimers(m_timers);
    browserWorker = this;
}

void CHBEZWorkerThread::processCanOpen(const CBrowserCanOpenMsg *msg)
{
    if (!m_front) {
        hbAssertFailed(1340, s_file);
        return;
    }
    if (!m_observer) {
        hbAssertFailed(1340, s_file);
        return;
    }
    CHBTrace trace(&traceMessage);
    trace.info(s_canOpen);
    if (msg->m_open) {
        int created = -1;
        m_front->setSize(msg->m_width, msg->m_height);
        m_observer->m_panelHeight = msg->m_height;
        m_observer->m_panelWidth = msg->m_width;
        m_observer->m_height = m_observer->m_panelHeight;
        m_observer->m_width = m_observer->m_panelWidth;
        m_observer->m_left = 0;
        m_observer->m_top = 0;
        m_observer->m_horizontal.m_position = 0;
        m_observer->m_horizontal.m_4 = 0;
        m_observer->m_horizontal.m_size = 0;
        m_observer->m_vertical.m_position = 0;
        m_observer->m_vertical.m_4 = 0;
        m_observer->m_vertical.m_size = 0;
        int panel = m_front->createPanel();
        m_front->setVisible(0);
        if (panel) {
            m_panelCount++;
            created = panel;
            m_front->selectPanel(panel);
            CBrowserReply *reply = &m_observer->m_reply;
            if (reply) {
                reply->m_confirm = m_front->pane(m_front->m_panel)->m_window;
                m_observer->postReply();
            } else
                trace.warning(s_noReply);
        } else
            trace.warning(s_noPanel);
        postEvent(CBrowserPanelData(created));
    } else {
        CBrowserReply *reply = &m_observer->m_reply;
        if (reply) {
            reply->m_text = 0;
            reply->m_confirm = 0;
            m_observer->postReply();
        } else
            trace.warning(s_noReply);
    }
}

void CHBEZWorkerThread::processPreferences(const CBrowserPreferencesMsg *msg)
{
    CHBTrace trace(&traceSpeller);
    trace.info(s_preferences);
    int result = 2;
    if (!msg)
        hbAssertFailed(547, s_file);
    else {
        CBrowserPreferences preferences = msg->preferences();
        CBrowserWindowSettings settings = msg->settings();
        result = applyPreferences(preferences);
        applySettings(settings);
    }
    postEvent(CBrowserPreferencesData(result));
}
