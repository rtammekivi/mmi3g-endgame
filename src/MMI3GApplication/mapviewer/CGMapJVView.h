#ifndef CGMAPJVVIEW_H
#define CGMAPJVVIEW_H

#pragma interface

#include "CG3dJVScene.h"
#include "CGMapJVRenderer.h"
#include "CHBList.h"

class CGMapJVConfigurator;
class CSGNavClientBaseBroker;

class CGMapJVStatusListener {
public:
    virtual void setActualManeuverID() = 0;
    virtual void setAvailableManeuver() = 0;
    virtual void setReadyState() = 0;
    virtual void setDemoState();
};

class CHBClient {
public:
    CHBClient();
    virtual ~CHBClient();

private:
    int m_4[3];
};

class CGMapJVSymbol {
public:
    CGMapJVSymbol();
    ~CGMapJVSymbol();
    CGMapJVSymbol &operator=(const CGMapJVSymbol &other) __asm__("FUN_08340234");

private:
    int m_0[6];
};

struct CGMapJVSign {
    CGMapJVSign() : m_combination(0), m_maneuver(0) {}
    CGMapJVSign &operator=(const CGMapJVSign &other)
    {
        if (&other != this) {
            m_symbol = other.m_symbol;
            m_appearance = other.m_appearance;
            m_combination = other.m_combination;
            m_maneuver = other.m_maneuver;
        }
        return *this;
    }

    CGMapJVSymbol m_symbol;
    CGManeuverAppearance m_appearance;
    int m_combination;
    unsigned short m_maneuver;
};

struct CGManeuverTile {
    CGManeuverTile();
    ~CGManeuverTile();

    int m_0[62];
};

class CGeoPosition {
public:
    CGeoPosition();
    ~CGeoPosition();

private:
    int m_0[2];
};

struct CGMapJVIntersections {
    CGMapJVIntersections();
    ~CGMapJVIntersections();

    CGManeuverTile m_tiles[4];
    int m_992[153];
    CGeoPosition m_positions[4];
};

class CGMapJVFlag {
public:
    int isSet() const { return m_isSet; }

private:
    int m_isSet;
};

class CGMapJVSignCache {
public:
    int isBusy() const __asm__("FUN_080c0a34");

private:
    int m_0[24];
    CGMapJVFlag m_loading;
    CGMapJVFlag m_pending;
};

class CGMapJVView : public CHBClient, public CGMapJVIntersections, public CHBTimerListener {
public:
    CGMapJVView(CGMapJVConfigurator *configurator, CGMapJVStatusListener *listener);
    ~CGMapJVView();
    void setDistanceToNextManeuver(const int &distance) __asm__("FUN_080c07f0");
    void selectManeuver(unsigned short maneuver) __asm__("FUN_080c0ecc");
    void setWindowClient(CGMapWindowClient *client)
    {
        if (m_renderer)
            m_renderer->setWindowClient(client);
    }
    void setAppearance(unsigned flags, unsigned mask)
    {
        if (m_renderer && m_renderer->setDemo(flags, mask)) {
            unsigned short maneuver = m_maneuver;
            m_maneuver = 0;
            selectManeuver(maneuver);
        }
    }
    void setPosition(int x, int y)
    {
        if (m_renderer)
            m_renderer->setPosition(x, y);
    }
    void setRotation(int axis, float angle)
    {
        if (m_renderer)
            m_renderer->setRotation(axis, angle);
    }
    void setScale(float scale)
    {
        if (m_renderer)
            m_renderer->setScale(scale);
    }
    void setTranslation(float x, float y)
    {
        if (m_renderer)
            m_renderer->setTranslation(x, y, 0.0f);
    }
    void setMetricSystem(int metricSystem)
    {
        if (m_renderer)
            m_renderer->setMetricSystem(metricSystem);
    }

    void processEvent(CHBTimerEvent *event) __asm__("FUN_080c0cd0");
    void selectSign(unsigned short maneuver) __asm__("FUN_080c0db4");

private:
    enum { SceneAmount = 10 };

    void requestNextIntersection(CHBTimer *timer) __asm__("FUN_080c0a7c");

    CSGNavClientBaseBroker *m_navigation;
    CGMapJVRendererBase *m_renderer;
    int m_1676;
    CGMapSymbolicJVStyleDB m_styles;
    CGMapJVStatusListener *m_listener;
    int m_2188;
    CGManeuverAppearance m_actualAppearances[2];
    CHBTimer m_timer;
    int m_demoIndex;
    CG3dJVScene m_scenes[SceneAmount];
    CG3dJVScene m_tileScene;
    CG3dJVScene m_demoScene;
    unsigned short m_maneuver;
    CHBList<CGMapJVSign> m_signs;
    CGManeuverAppearance m_appearance;
};

#endif
