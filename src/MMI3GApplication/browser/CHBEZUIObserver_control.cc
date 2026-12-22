/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CBrowserBackDataC1ERKiS1_=0x083a3e94 _ZN16CBrowserBackDataD1Ev=0x083a3eaa _ZN16CBrowserStopDataC1ERKiS1_=0x083a3d14 _ZN16CBrowserStopDataD1Ev=0x083a3d2a _ZN18CBrowserReloadDataC1ERKiS1_=0x083a3b84 _ZN18CBrowserReloadDataD1Ev=0x083a3b9a _ZN18CBrowserSecureDataC1ERKiS1_=0x083a3f54 _ZN18CBrowserSecureDataD1Ev=0x083a3f6a _ZN19CBrowserDrawHandlerC1EiP13CHBEZPlusWave=0x083bb9d0 _ZN19CBrowserForwardDataC1ERKiS1_=0x083a4014 _ZN19CBrowserForwardDataD1Ev=0x083a402a _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBEZWorkerThread.h"

extern const char s_file[] __asm__("s_094eeb78");
extern const char s_percentage[] __asm__("s_094ef130");
extern const char s_title[] __asm__("s_094ef164");
extern const char s_secure[] __asm__("s_094ef188");
extern const char s_unsecure[] __asm__("s_094ef190");
extern const char s_connection[] __asm__("s_094ef19c");
extern const char s_panelNew[] __asm__("s_094ef1c4");
extern const char s_panelDelete[] __asm__("s_094ef1f0");
extern const char s_removeFailed[] __asm__("s_094ef21c");
extern const char s_panelActivate[] __asm__("s_094ef250");
extern const char s_panelButtons[] __asm__("s_094ef280");
extern const char s_default[] __asm__("s_094ef2b0");

extern const CHBTraceInfo traceProgress __asm__("d_09cd99b4");
extern const CHBTraceInfo traceObserver __asm__("d_09cd99e4");


class CBrowserSecureData {
public:
    CBrowserSecureData(const int &panel, const int &state);
    ~CBrowserSecureData();

private:
    int m_0[2];
};

void postEvent(const CBrowserSecureData &data) __asm__("FUN_083b4884");

class CBrowserBackData {
public:
    CBrowserBackData(const int &panel, const int &enabled);
    ~CBrowserBackData();

private:
    int m_0[2];
};

void postEvent(const CBrowserBackData &data) __asm__("FUN_083b496c");

class CBrowserForwardData {
public:
    CBrowserForwardData(const int &panel, const int &enabled);
    ~CBrowserForwardData();

private:
    int m_0[2];
};

void postEvent(const CBrowserForwardData &data) __asm__("FUN_083b4a54");

class CBrowserStopData {
public:
    CBrowserStopData(const int &panel, const int &enabled);
    ~CBrowserStopData();

private:
    int m_0[2];
};

void postEvent(const CBrowserStopData &data) __asm__("FUN_083b4b3c");

class CBrowserReloadData {
public:
    CBrowserReloadData(const int &panel, const int &enabled);
    ~CBrowserReloadData();

private:
    int m_0[2];
};

void postEvent(const CBrowserReloadData &data) __asm__("FUN_083b4c24");

struct CPageDocument {
    int m_0[32];
    int m_hasFocus;
};

struct CPageWindow {
    int m_0[40];
    CPageDocument *m_document;
};

class CBrowserDrawHandler : public CBrowserHandler {
public:
    CBrowserDrawHandler(int panel, CHBEZPlusWave *engine);
};

CPageWindow *pageWindow(int panel) __asm__("FUN_08a02950");
void getSecureState(int panel, int element, int *secure) __asm__("FUN_08a028e0");

void CHBEZUIObserver::handleControl(const CBrowserControlEvent *event)
{
    if (!event) {
        hbAssertFailed(1340, s_file);
        return;
    }
    if (!m_front) {
        hbAssertFailed(1340, s_file);
        return;
    }
    int panel = event->m_panel;
    switch (event->m_type) {
    case 4: {
        CHBTrace trace(&traceProgress);
        trace.info(s_percentage, event->m_value);
        if (!(*m_handlers)[panel])
            hbAssertFailed(1354, s_file);
        else if ((*m_handlers)[panel]->m_active == 1 && m_focusSent != 1) {
            if (pageWindow(event->m_panel)->m_document->m_hasFocus)
                checkFocus(event->m_panel, 0);
        }
        break;
    }
    case 3: {
        CHBTrace trace(&traceObserver);
        trace.info(s_title);
        int secure;
        getSecureState(event->m_panel, 0, &secure);
        int state;
        if (secure)
            state = 1;
        else
            state = 3;
        trace.info(s_connection, state == 1 ? s_secure : s_unsecure);
        postEvent(CBrowserSecureData(panel, state));
        break;
    }
    case 0: {
        CHBTrace trace(&traceObserver);
        trace.info(s_panelNew);
        (*m_handlers)[panel] = new CBrowserDrawHandler(panel, m_engine);
        break;
    }
    case 1: {
        CHBTrace trace(&traceObserver);
        trace.info(s_panelDelete);
        if (!(*m_handlers)[panel])
            hbAssertFailed(1402, s_file);
        else {
            delete (*m_handlers)[panel];
            (*m_handlers)[panel] = 0;
            if (!m_handlers->remove(panel))
                trace.info(s_removeFailed, panel);
        }
        break;
    }
    case 2: {
        CHBTrace trace(&traceObserver);
        trace.info(s_panelActivate);
        if (!m_engine)
            hbAssertFailed(1418, s_file);
        else
            m_engine->m_window = panel;
        if (!(*m_handlers)[panel])
            hbAssertFailed(1422, s_file);
        else
            (*m_handlers)[panel]->activate();
        m_focusSent = 0;
        break;
    }
    case 5: {
        CHBTrace trace(&traceObserver);
        trace.info(s_panelButtons);
        int enabled;
        if (event->m_value & 1)
            enabled = 1;
        else
            enabled = 0;
        postEvent(CBrowserBackData(panel, enabled));
        if (event->m_value & 2)
            enabled = 1;
        else
            enabled = 0;
        postEvent(CBrowserForwardData(panel, enabled));
        if (event->m_value & 4)
            enabled = 1;
        else
            enabled = 0;
        postEvent(CBrowserStopData(panel, enabled));
        if (event->m_value & 8)
            enabled = 1;
        else
            enabled = 0;
        postEvent(CBrowserReloadData(panel, enabled));
        break;
    }
    default: {
        CHBTrace trace(&traceObserver);
        trace.info(s_default);
        break;
    }
    }
}
