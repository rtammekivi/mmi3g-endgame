#ifndef CGMAPJCTCTRL_H
#define CGMAPJCTCTRL_H
#pragma interface

#include "CGMapManeuver.h"
#include "CGMapViewCtrl.h"

class CGMapJctClient;
struct CGMapManeuverInfo;

class CGMapJctProxy {
public:
    const int &isEnabled() const { return m_isEnabled; }

    char p0[100];
    int m_isEnabled;
    int m_reserved;
    CHBList<CGMapManeuver> m_maneuvers;
    char p168[8];
    int m_maneuverState;

    void registerListener(unsigned id, CGMapJctClient *client) __asm__("FUN_08d2464c");
    void setSize(int width, int height) __asm__("FUN_08d247a4");
};

class CGMapJctWindow {
public:
    CGMapJctWindow(CGMapJctProxy *proxy);
    void setCtrl(CGMapViewCtrl *ctrl) __asm__("FUN_0812510c");
    virtual void setSize(const CGMapPoint &size);
    virtual void setEnabled(const int &isEnabled);
    virtual void setZoomState(const int &state);
    virtual void setDayView(const int &isDayView);
    virtual CGMapWindowState state() const;
    virtual ~CGMapJctWindow();

    CGMapWindowState m_window;
    CGMapJctProxy *m_proxy;
    CGMapViewCtrl *m_ctrl;
};

class CGMapJctZoom {
public:
    CGMapJctZoom(CGMapJctProxy *proxy, CGMapJctClient *client);
    virtual void setIsShown(const int &isShown);
    virtual ~CGMapJctZoom();

    int m_isShown;
    CGMapJctProxy *m_proxy;
    CGMapJctClient *m_client;
};

class CGMapJctClient {
public:
    CGMapJctClient();
    virtual ~CGMapJctClient();
    virtual void processEvent(const CHBEventBase &event) = 0;

    char p4[12];
};

class CGMapJctCtrl : public CGMapViewCtrl, public CGMapJctWindow, public CGMapJctZoom, public CGMapJctClient {
public:
    CGMapJctCtrl(CGMapJctProxy *proxy, unsigned char role, const CGMapWindowState &window);
    virtual ~CGMapJctCtrl();
    void applySettings(int isDeferred) __asm__("FUN_08125488");
    void requestShowManeuver(const CGMapManeuverInfo &maneuver) __asm__("FUN_0812511c");
    void setMetricSystem(const int &metricSystem) __asm__("FUN_08125160");
    virtual void processEvent(const CHBEventBase &event);

    CGMapJctCtrl *self() __asm__("FUN_081250e4");
    int findManeuver(const unsigned char &id, int state, CGMapManeuver *maneuver);

    CGMapJctProxy *m_proxy;
    CHBList<CGMapManeuver> m_maneuvers;
};

#endif
