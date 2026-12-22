#ifndef CGMAPRGSCTRL_H
#define CGMAPRGSCTRL_H
#pragma interface

#include "CGMapViewCtrl.h"

class CGMapRgsClient;
struct CGMapManeuverInfo;

class CGMapRgsProxy {
public:
    const int &isEnabled() const { return m_isEnabled; }
    const int &highlight() const { return m_highlight; }

    char p0[100];
    int m_isEnabled;
    int m_highlight;

    void registerListener(unsigned id, CGMapRgsClient *client) __asm__("FUN_08d25c60");
    void requestState() __asm__("FUN_08d25d08");
    void setSize(int width, int height) __asm__("FUN_08d25d74");
};

class CGMapRgsWindow {
public:
    CGMapRgsWindow(CGMapRgsProxy *proxy);
    void setCtrl(CGMapViewCtrl *ctrl) __asm__("FUN_08122080");
    virtual void setSize(const CGMapPoint &size);
    virtual void setEnabled(const int &isEnabled);
    virtual void setZoomState(const int &state);
    virtual void setDayView(const int &isDayView);
    virtual CGMapWindowState state() const;
    virtual ~CGMapRgsWindow();

    CGMapWindowState m_window;
    CGMapRgsProxy *m_proxy;
    CGMapViewCtrl *m_ctrl;
};

class CGMapRgsZoom {
public:
    CGMapRgsZoom(CGMapRgsProxy *proxy, CGMapRgsClient *client);
    virtual void setIsShown(const int &isShown);
    virtual ~CGMapRgsZoom();

    int m_isShown;
    CGMapRgsProxy *m_proxy;
    CGMapRgsClient *m_client;
};

class CGMapRgsHighlight {
public:
    CGMapRgsHighlight(CGMapRgsProxy *proxy);
    virtual ~CGMapRgsHighlight();

    void highlight(const unsigned char &highlight) __asm__("FUN_08113c8c");

    CGMapRgsProxy *m_proxy;
};

class CGMapRgsClient {
public:
    CGMapRgsClient();
    virtual ~CGMapRgsClient();
    virtual void processEvent(const CHBEventBase &event) = 0;

    char p4[12];
};

class CGMapRgsCtrl : public CGMapViewCtrl, public CGMapRgsWindow, public CGMapRgsZoom, public CGMapRgsHighlight, public CGMapRgsClient {
public:
    CGMapRgsCtrl(CGMapRgsProxy *proxy, unsigned char role, const CGMapWindowSettings &settings);
    virtual ~CGMapRgsCtrl();
    void applySettings(int isDeferred) __asm__("FUN_081224c0");
    void requestShowManeuver(const CGMapManeuverInfo &maneuver) __asm__("FUN_08122114");
    void setMetricSystem(const int &metricSystem) __asm__("FUN_0812212c");
    virtual void processEvent(const CHBEventBase &event);

    CGMapRgsCtrl *self() __asm__("FUN_08122028");

    CGMapRgsProxy *m_proxy;
    int m_highlight;
};

#endif
