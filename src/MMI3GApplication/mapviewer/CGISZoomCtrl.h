#ifndef CGISZOOMCTRL_H
#define CGISZOOMCTRL_H
#pragma interface

#include "CGMapManeuver.h"
#include "CGMapViewCtrl.h"

class CGISZoomClient;

struct CGMapManeuverInfo {
    CGMapManeuverInfo();
    ~CGMapManeuverInfo();
    CGMapManeuverInfo &operator=(const CGMapManeuverInfo &other) __asm__("FUN_08340234");
    int number() const __asm__("FUN_080cf574");
    int operator==(const CGMapManeuverInfo &other) const __asm__("FUN_0833fcec");
    CHBString toString() const __asm__("FUN_0833fc08");

    char p0[24];
};

class CGISZoomProxy {
public:
    const int &zoomState() const { return m_zoomState; }
    const short &scale() const { return m_scale; }

    char p0[100];
    int m_zoomState;
    short m_scale;
    short m_reserved;
    CHBList<CGMapManeuver> m_maneuvers;
    char p168[8];
    int m_maneuverState;

    void registerListener(unsigned id, CGISZoomClient *client) __asm__("FUN_08d26e5c");
    void setEnabled(int isEnabled, int duration) __asm__("FUN_08d26ec4");
    void requestState() __asm__("FUN_08d26f00");
    int showManeuver(CGISZoomClient *client, unsigned short maneuver, unsigned char scale) __asm__("FUN_08d26f28");
};

struct CGMapWindowInfo;

class CGISZoomWindow {
public:
    CGISZoomWindow(CGISZoomProxy *proxy);
    virtual CGMapWindowInfo info() const;
    virtual ~CGISZoomWindow();

    CGMapViewport m_viewport;
    int m_isShown;
    int m_zoomState;
    int m_isVisible;
    int m_isEnabled;
    CGISZoomProxy *m_proxy;
};

class CGISZoomViewport {
public:
    CGISZoomViewport(CGISZoomProxy *proxy);
    virtual void setViewport(const CGMapViewport &viewport);
    virtual ~CGISZoomViewport();

    char p4[20];
};

class CGISZoomZoom {
public:
    CGISZoomZoom(CGISZoomProxy *proxy, CGISZoomClient *client);
    virtual void setZoomState(const int &state) __asm__("FUN_08125e34");
    virtual ~CGISZoomZoom();

    char p4[12];
};

class CGISZoomScale {
public:
    CGISZoomScale(CGISZoomProxy *proxy);
    virtual ~CGISZoomScale();

    void highlight(const unsigned char &highlight) __asm__("FUN_08113ca8");

    CGISZoomProxy *m_proxy;
};

class CGISZoomClient {
public:
    CGISZoomClient();
    virtual ~CGISZoomClient();
    virtual void processEvent(const CHBEventBase &event) = 0;

    char p4[12];
};

struct CGISZoomSettings {
    CGMapViewport m_viewport;
    char p32[20];
    unsigned char m_scale;
};

class CGISZoomCtrl : public CGMapViewCtrl, public CGISZoomWindow, public CGISZoomViewport, public CGISZoomZoom, public CGISZoomScale, public CGISZoomClient {
public:
    CGISZoomCtrl(CGISZoomProxy *proxy, unsigned char role, const CGISZoomSettings &settings);
    virtual ~CGISZoomCtrl();
    virtual void processEvent(const CHBEventBase &event);

    CGISZoomCtrl *self() __asm__("FUN_081259d8");
    void setScale(unsigned char scale) __asm__("FUN_08125a48");
    void setEnabled(int isEnabled);
    void requestShowManeuver(const CGMapManeuverInfo &maneuver);
    void applySettings(int isDeferred);
    int findManeuver(const unsigned char &id, int state, CGMapManeuver *maneuver);

    CGISZoomProxy *m_proxy;
    unsigned char m_scale;
    unsigned char m_currentScale;
    CHBList<CGMapManeuver> m_maneuvers;
};

#endif
