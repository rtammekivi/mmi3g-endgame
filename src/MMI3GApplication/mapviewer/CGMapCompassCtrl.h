#ifndef CGMAPCOMPASSCTRL_H
#define CGMAPCOMPASSCTRL_H
#pragma interface

#include "CGMapViewCtrl.h"

class CGMapCompassClient;

class CGMapCompassProxy {
public:
    void setSize(int width, int height) __asm__("FUN_08d22ec4");
};

class CGMapCompassWindow {
public:
    CGMapCompassWindow(CGMapCompassProxy *proxy);
    void setCtrl(CGMapViewCtrl *ctrl) __asm__("FUN_08121c18");
    virtual void setSize(const CGMapPoint &size);
    virtual void setEnabled(const int &isEnabled);
    virtual void setZoomState(const int &state);
    virtual void setDayView(const int &isDayView);
    virtual CGMapWindowState state() const;
    virtual ~CGMapCompassWindow();

    CGMapWindowState m_window;
    CGMapCompassProxy *m_proxy;
    CGMapViewCtrl *m_ctrl;
};

class CGMapCompassZoom {
public:
    CGMapCompassZoom(CGMapCompassProxy *proxy);
    virtual void setIsShown(const int &isShown);
    virtual ~CGMapCompassZoom();

    int m_isShown;
    CGMapCompassProxy *m_proxy;
};

class CGMapCompassClient {
public:
    CGMapCompassClient();
    virtual ~CGMapCompassClient();
    virtual void processEvent(const CHBEventBase &event) = 0;

    char p4[12];
};

class CGMapCompassCtrl : public CGMapViewCtrl, public CGMapCompassWindow, public CGMapCompassZoom, public CGMapCompassClient {
public:
    CGMapCompassCtrl(CGMapCompassProxy *proxy, unsigned char role, void *settings);
    virtual ~CGMapCompassCtrl();
    void applySettings(int isDeferred) __asm__("FUN_08121ecc");
    virtual void processEvent(const CHBEventBase &event);

    CGMapCompassProxy *m_proxy;
};

#endif
