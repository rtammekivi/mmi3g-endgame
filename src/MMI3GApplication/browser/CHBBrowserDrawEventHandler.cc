/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CBrowserUpdateDataC1ERKiS1_=0x083a3dd4 _ZN18CBrowserUpdateDataD1Ev=0x083a3dea _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBEZWorkerThread.h"

extern const char s_otherWindow[] __asm__("s_094f07cc");
extern const char s_sameWindow[] __asm__("d_094f07e4");
extern const char s_suspend[] __asm__("s_094f07e8");
extern const char s_file[] __asm__("s_094f0830");
extern const char s_resume[] __asm__("s_094f08bc");

extern const CHBTraceInfo traceDraw __asm__("d_09cd9a14");

class CBrowserUpdateData {
public:
    CBrowserUpdateData(const int &panel, const int &state);
    ~CBrowserUpdateData();

private:
    int m_0[2];
};

void postEvent(const CBrowserUpdateData &data) __asm__("FUN_083b5430");

class CHBBrowserDrawEventHandler {
public:
    void suspendScreenUpdate(const int &window) __asm__("FUN_083bbb38");
    void resumeScreenUpdate(const int &window) __asm__("FUN_083bbc54");

private:
    int isShown(const int &window) const { return window == m_window; }

    int m_0[12];
    int m_window;
    int m_updating;
    CBrowserEngine *m_engine;
};

void CHBBrowserDrawEventHandler::suspendScreenUpdate(const int &window)
{
    CHBTrace trace(&traceDraw);
    trace.info(s_suspend, m_window, window, m_window != window ? s_otherWindow : s_sameWindow);
    m_updating = 0;
    if (isShown(window)) {
        if (!m_engine)
            hbAssertFailed(83, s_file);
        else
            m_engine->m_ready = 0;
    }
}

void CHBBrowserDrawEventHandler::resumeScreenUpdate(const int &window)
{
    CHBTrace trace(&traceDraw);
    trace.info(s_resume, m_window, window, m_window != window ? s_otherWindow : s_sameWindow);
    CBrowserUpdateData data(m_window, 5);
    postEvent(data);
    m_updating = 1;
    if (window == m_window) {
        if (!m_engine)
            hbAssertFailed(103, s_file);
        else
            m_engine->m_ready = 1;
    }
}
