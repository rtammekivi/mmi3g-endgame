/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceScrollTimer __asm__("d_09cfc6c8");
extern const CHBTraceInfo traceZoomRelative __asm__("d_09cfc6bc");
extern const char msgWindowNotValid[] __asm__("s_0965266c");
extern const char msgZoomRelative[] __asm__("s_096526c4");

class CHBTimer {
public:
    void stop() __asm__("FUN_08094a38");
    void start(int interval, int repeat) __asm__("FUN_08094afc");

private:
    int m_0[4];
};

class CBrowserProxy {
public:
    void requestScroll(int window, int dx, int dy) __asm__("FUN_088119a0");

private:
    int m_0[43];
};

class CBrowserZoom {
public:
    int get() const { return m_value; }

private:
    int m_value;
};

class CBrowserActivation {
public:
    const char *name() const __asm__("FUN_0881f348");

private:
    int m_0[3];
};

class CBrowserPresCtrl {
public:
    void onScrollTimer() __asm__("FUN_08811e44");
    void zoomAbsolute(int zoom) __asm__("FUN_08811f38");
    void zoomRelative(int steps) __asm__("FUN_08811ff0");

private:
    int m_0[30];
    CBrowserZoom m_zoom;
    int m_124[20];
    CBrowserProxy m_proxy;
    int m_376[73];
    int m_window;
    int m_672[54];
    int m_zoomFactor;
    int m_892[47];
    CBrowserActivation m_activation;
    int m_1092[13];
    int m_state;
    int m_scrollDx;
    int m_scrollDy;
    int m_1156[2];
    int m_scrolling;
    int m_scrollWait;
    int m_1172[2];
    int m_scrollRepeats;
    int m_scrollDxFactor;
    int m_scrollDyFactor;
    int m_scrollDxMin;
    int m_scrollDxMax;
    int m_scrollDyMin;
    int m_scrollDyMax;
    int m_scrollInterval;
    CHBTimer m_scrollTimer;
};

void CBrowserPresCtrl::onScrollTimer()
{
    CHBTrace trace(&traceScrollTimer);
    int window = m_window;
    if (window == 0) {
        trace.warning(msgWindowNotValid);
        m_scrollTimer.stop();
        return;
    }
    if (m_state == 12) {
        m_scrollTimer.stop();
        return;
    }
    m_scrolling = 1;
    m_proxy.requestScroll(window, m_scrollDx, m_scrollDy);
    if (m_scrollWait > 0) {
        m_scrollWait--;
    } else if (m_scrollDx < m_scrollDxMax && m_scrollDy < m_scrollDyMax) {
        m_scrollWait = m_scrollRepeats;
        m_scrollRepeats++;
        m_scrollDx *= m_scrollDxFactor;
        m_scrollDy *= m_scrollDyFactor;
    }
    m_scrollTimer.start(m_scrollInterval, 1);
}

void CBrowserPresCtrl::zoomRelative(int steps)
{
    CHBTrace trace(&traceZoomRelative);
    steps *= m_zoomFactor;
    int old = m_zoom.get();
    int zoom = old + steps;
    if (trace.isEnabled(64)) {
        const char *name = m_activation.name();
        trace.debug(msgZoomRelative, name, steps, old, zoom);
    }
    zoomAbsolute(zoom);
}
