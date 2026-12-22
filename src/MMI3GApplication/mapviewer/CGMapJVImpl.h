#ifndef CGMAPJVIMPL_H
#define CGMAPJVIMPL_H

#pragma interface

#include "CGMapJVView.h"

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();

private:
    int m_0[4];
};

class CGMapViewerJVStub {
public:
    CGMapViewerJVStub();
    virtual ~CGMapViewerJVStub();
    virtual void onMessage(void *message);
    virtual int interfaceVersion();
    virtual void setState(const int *state) __asm__("FUN_08d241cc");
    virtual void setVisible(int visible);
    virtual void requestUnfreeze();
    virtual void requestSetVisible(const int &visible);
    virtual void requestSetVisibleConfirmed(const int &visible);
    virtual void requestSetAppearance(const unsigned &flags, const unsigned &mask);
    virtual void requestSetUp(const int &configuration);
    virtual void requestSelectDisplayManeuver(const int &maneuver);
    virtual void requestSetDemo(const int &demo);
    virtual void requestSetPosition(const int &x, const int &y);
    virtual void requestSetDemoByFilename(const CHBString &filename);
    virtual void requestSetRotation(const int &axis, const float &angle);
    virtual void requestSetScale(const float &scale);
    virtual void requestSetTranslation(const float &x, const float &y);
    virtual void requestSetMetricSystem(const int &metricSystem);
    virtual void requestSetDistanceToNextManeuver(const int &distance);
    virtual void requestSetTestParameter(const int &parameter);
    virtual void requestSetScreenViewport();
    virtual void requestSetMapViewport();
    virtual void response();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void setAvailableManeuver();
    virtual void setReadyState();
    virtual unsigned unblockRequest();
    virtual void formatDistance(int distance, int metricSystem, CHBString &text);
    virtual void responseSetVisible();
    virtual void responseSetScreenViewport();
    virtual void responseSetMapViewportConfirmed();
    virtual void responseUnfreezeConfirmed();

private:
    int m_4[46];
};

class CGMapJVWindowSettings {
public:
    CGMapJVWindowSettings();
    ~CGMapJVWindowSettings();

private:
    int m_0[22];
};

class CGMapJVImpl : public CGMapViewerJVStub,
                    public CHBObject,
                    public CGMapJVStatusListener,
                    public CGMapWindowClient {
public:
    CGMapJVImpl(CGMapJVConfigurator *configurator);
    virtual ~CGMapJVImpl();
    virtual void requestSetAppearance(const unsigned &flags, const unsigned &mask) __asm__("FUN_080baa5c");
    virtual void requestSetPosition(const int &x, const int &y) __asm__("FUN_080bacfc");
    virtual void requestSetRotation(const int &axis, const float &angle) __asm__("FUN_080badb8");
    virtual void requestSetScale(const float &scale) __asm__("FUN_080bae14");
    virtual void requestSetTranslation(const float &x, const float &y) __asm__("FUN_080bae94");
    virtual void requestSetMetricSystem(const int &metricSystem) __asm__("FUN_080baef4");
    virtual void requestSetDistanceToNextManeuver(const int &distance) __asm__("FUN_080baf48");
    unsigned unblockRequestPublic() __asm__("FUN_080bafa4");

private:
    unsigned createToken() __asm__("FUN_0806fb00");

    CGMapJVWindowSettings m_windowSettings;
    CGMapJVView m_view;
};

#endif
