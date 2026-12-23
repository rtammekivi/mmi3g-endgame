#ifndef CGMAPJVVIEW_H
#define CGMAPJVVIEW_H

#pragma interface

#include "CG3dJVScene.h"
#include "CGManeuverTile.h"
#include "CGMapJVRenderer.h"
#include "CHBList.h"

class CHBClient;
class CGeoPosition;

class CSGNavClientBaseBroker {
public:
    void request(int id, CHBClient *client) __asm__("FUN_08105c50");
    int requestIntersection(CHBClient *client, unsigned short maneuver, unsigned char combination, int first, int second,
                            const CGeoPosition *position0, const CGeoPosition *position1,
                            const CGeoPosition *position2, const CGeoPosition *position3) __asm__("FUN_08106870");
    void cancel(int id, CHBClient *client) __asm__("FUN_08105c64");
};

struct CGManeuverPart {
    CGManeuverPart();
    CGManeuverPart(unsigned short maneuver, int combination, unsigned short nextManeuver, int roadClass,
                   int nextRoadClass, int isTunnel, int isNextTunnel, int appearance, int signs, int nextSigns, int isHighway,
                   int isNextHighway)
        : m_maneuver(maneuver), m_combination(combination), m_nextManeuver(nextManeuver), m_roadClass(roadClass),
          m_nextRoadClass(nextRoadClass), m_isTunnel(isTunnel), m_isNextTunnel(isNextTunnel), m_1c(appearance),
          m_signs(signs), m_nextSigns(nextSigns), m_isHighway(isHighway), m_isNextHighway(isNextHighway)
    {
    }

    unsigned short m_maneuver;
    int m_combination;
    unsigned short m_nextManeuver;
    int m_roadClass;
    int m_nextRoadClass;
    int m_isTunnel;
    int m_isNextTunnel;
    int m_1c;
    int m_signs;
    int m_nextSigns;
    int m_isHighway;
    int m_isNextHighway;
};

template <> CHBList<CGManeuverPart>::CHBList();
template <> CHBList<CGManeuverPart>::~CHBList();
template <> void CHBList<CGManeuverPart>::insert(int index, int n, const CGManeuverPart *values);

class CGMapJVStatusListener {
public:
    virtual void setAvailableManeuvers(const CHBList<CGManeuverPart> &maneuvers) = 0;
    virtual void setActualManeuverID(unsigned short maneuver) = 0;
    virtual void setReadyState() = 0;
    virtual void setDemoState();
};

class CGMapJVPanelBase;
class CGMapJVConfigurator {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual CGMapJVRendererBase *createRenderer(CGMapJVStatusListener *listener) = 0;
    virtual CGMapJVPanelBase *createPanel() = 0;
    virtual CGMapStyleProvider *getStyleProvider() = 0;
    virtual const char *getStyleName() = 0;
};

class CHBMessage;

class CHBClient {
public:
    CHBClient();
    virtual ~CHBClient();
    virtual void onMessage(CHBMessage *message) = 0;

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

template <> CHBList<CGMapJVSign>::CHBList();
template <> CHBList<CGMapJVSign>::~CHBList();

class CGeoPosition {
public:
    CGeoPosition();
    CGeoPosition(const int &longitude, const int &latitude);
    ~CGeoPosition();
    CGeoPosition &operator=(const CGeoPosition &other) __asm__("FUN_08340678");
    int longitude() const __asm__("FUN_080c0766");
    int latitude() const __asm__("FUN_080c0776");

private:
    int m_longitude;
    int m_latitude;
};

struct CGManeuverRequests {
    CGManeuverRequests();

    int m_0[152];
};

class CGManeuverPath {
public:
    CGManeuverPath();

private:
    int m_0[45];
};

struct CGIntersectionId {
    unsigned short m_maneuver;
    int m_4[2];
};

struct CGManeuver {
    CGManeuver();

    unsigned short m_id;
    int m_4[11];
    unsigned m_type : 3;
    int m_34[2];
};

class CGTileData {
public:
    CGTileData(const void *data, int size) __asm__("FUN_08d2f8f0");

private:
    int m_0[3];
};

struct CGManeuverFlag {
    int m_0;
    unsigned char m_4;
    int m_8;
    int m_c;
};

struct CGMapJVIntersections {
    CGMapJVIntersections();
    CGManeuverTile *tileOf(int maneuver)
    {
        for (int i = TileAmount - 1; i >= 0; i--) {
            if (m_tiles[i].m_isLoaded && m_tiles[i].hasManeuver(maneuver))
                return &m_tiles[i];
        }
        return 0;
    }
    void write(int maneuver, const CGTileData *data, const CHBString &directory, int hasPositions, const CGManeuverFlag *flags,
               unsigned char flagAmount) __asm__("FUN_08d56114");

    enum { TileAmount = 4 };

    CGManeuverTile m_tiles[TileAmount];
    CGManeuverRequests m_requests;
    unsigned char m_combination;
    CGeoPosition m_positions[4];
};

class CGMapJVView : public CGMapJVIntersections, public CHBClient, public CHBTimerListener {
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

    void setDemoIndex(int index) __asm__("FUN_080c2e4c");
    virtual void onMessage(CHBMessage *message) __asm__("FUN_080c1f04");
    void processEvent(CHBTimerEvent *event) __asm__("FUN_080c0cd0");
    void selectSign(unsigned short maneuver) __asm__("FUN_080c0db4");

private:
    enum { SceneAmount = 10, RightTurn = 0xfffe, FollowManeuver = 0xffff };

    CGMapJVView *view() __asm__("FUN_080c07e0");
    void loadDemo(const CHBString &name) __asm__("FUN_080c28bc");

    void createJunctions() __asm__("FUN_080c1884");
    void requestNextIntersection(CHBTimer *timer) __asm__("FUN_080c0a7c");

    CSGNavClientBaseBroker *m_navigation;
    CGMapJVRendererBase *m_renderer;
    CGMapJVPanelBase *m_panel;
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
