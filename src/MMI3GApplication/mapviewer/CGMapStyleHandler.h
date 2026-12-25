#ifndef CGMAPSTYLEHANDLER_H
#define CGMAPSTYLEHANDLER_H

#pragma interface
#include "CHBList.h"
#include "CGMapStyleAreaHandler.h"
#include "CGMapStylePOI.h"
#include "CGMapStylePOIHandler.h"
#include "CGMapStyle3DMarker.h"
#include "CGMapStyleCity.h"
#include "CGMapStyleManeuver.h"
#include "CGMapStyleRouteTraces.h"
#include "CGMapStyleStreetHandler.h"
#include "CGMapStyleStreetSignHandler.h"
#include "CGMapStyleTopTarget.h"

struct CMapPerspective;
class CGMapStylePriorityCollisionRule;

class CGMapStyleRgb {
public:
    void set(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) __asm__("FUN_08cf93ae");

    unsigned char m_blue;
    unsigned char m_green;
    unsigned char m_red;
    unsigned char m_alpha;
};

class CGMapFontList : public CHBList<const CGMapFont *> {
public:
    void append(const CGMapFont *const &font) { insert(count(), 1, &font); }
};

struct SGMapStyleElement {
    unsigned short m_type;
    unsigned short m_class;
    unsigned char m_4[14];
    unsigned type() const { return m_class; }
    int kind() const { return m_type; }

    char m_level;
    unsigned char m_19[10];
    char m_flags;
};

struct SGMapStyleCarsor {
    unsigned m_icon;
    SGMapStylePosition m_anchor;
};

struct SGMapStylePerspective {
    unsigned m_from;
    unsigned m_to;
    int m_values[6];
};

struct SGMapStyleScaleRange {
    int contains(unsigned scale) const { return scale >= m_from && scale <= m_to; }

    unsigned m_from;
    unsigned m_to;
    int m_value;
};

struct SGMapStyleOverlapRule {
    int m_mayOverlap;
    unsigned m_first;
    unsigned m_second;
};

struct SGMapStyleEvent {
    unsigned char m_priority;
    int m_style;
};

struct SGMapStyleMarker {
    unsigned m_from;
    unsigned m_to;
    unsigned m_icon;
    SGMapStylePosition m_anchor;
};

class CGMapStyleEvent : public CGMapStylePoint {
public:
    CGMapStyleEvent(CGMapPointContext *context, int name);
    void update(int isStyleChanged, int isScaleChanged, int isForced) __asm__("FUN_09279770");
    virtual ~CGMapStyleEvent();

private:
    int m_reserved[57];
};

class CGMapStyleEventLine : public CGMapStyle {
public:
    CGMapStyleEventLine(CGMapPointContext *context, int name);
    void update(int isStyleChanged, int isScaleChanged) __asm__("FUN_09276040");
    virtual ~CGMapStyleEventLine();

private:
    int m_reserved[6];
};

class CGMapStyleContainer : public CGMapStylePoint {
public:
    CGMapStyleContainer(CGMapPointContext *context);

private:
    int m_reserved[6];
};

class CGMapStyleScales {
public:
    ~CGMapStyleScales();
    void update(int isStyleChanged, int isScaleChanged) __asm__("FUN_09275138");

private:
    int m_reserved[35];
};

class CGMapStyleScrolling : public CGMapStyle {
public:
    CGMapStyleScrolling(CGMapPointContext *context);
    void update(int isStyleChanged) __asm__("FUN_09268928");
    virtual ~CGMapStyleScrolling();

private:
    int m_reserved[4];
};

class CGMapStyleHandler : public CGMapPointContext {
public:
    enum { StyleNight, StyleDay, StyleTmc };
    enum { KindNormal, KindBird };
    enum { MarkerCount = 5 };
    enum { TargetsAll, TargetsIntermediate, TargetsByType, TargetsByNumber, TargetsFinalOnly, TargetsFinal, TargetsFixed };
    enum { KindHidden = 6 };
    enum {
        NamingTmc, NamingTmcOnRoute, NamingStreetSign, NamingLine, NamingCity, NamingArea, NamingPOI, NamingWaterLine, NamingPresorted,
        NamingTopTarget, NamingManeuver, NamingTunnel, NamingMotorwayAccess, NamingCount
    };

    virtual ~CGMapStyleHandler();
    virtual const CGMapFont *font(unsigned short id);
    virtual void adjustColor(CGMapStyleRgb &color);
    virtual unsigned scaleIndex(unsigned scale);

    void loadStyles() __asm__("FUN_0926ed64");
    void loadNamingAttributes() __asm__("FUN_0926c654");
    void selectPath() __asm__("FUN_0926c844");
    void selectKind(int kind, int style) __asm__("FUN_0926c998");
    void updateCities(int isStyleChanged, int isForced) __asm__("FUN_0926ca80");
    void update(int isStyleChanged, int isScaleChanged, int isForced, int isMonochromeChanged) __asm__("FUN_0926cae0");
    void prepare(unsigned scale, int kind, int style, int isTrafficVisible, int isMonochrome, int kinds) __asm__("FUN_0926d794");
    int carsorCount() __asm__("FUN_0926d930");
    CGMapNameIcon *carsorIcon(unsigned index, SGMapStylePosition &anchor) __asm__("FUN_0926d990");
    CGMapStyle *routeTraces(const SGMapStyleElement *street) __asm__("FUN_0926da38");
    CGMapStyleTopTarget *vcardTarget(unsigned type) __asm__("FUN_0926db34");
    CGMapStyleTopTarget *alertPoint(unsigned type) __asm__("FUN_0926dbbc");
    CGMapStyleCity *city(const SGMapStyleElement *element) __asm__("FUN_0926dc44");
    int eventStyle(unsigned event) __asm__("FUN_0926dcd4");
    CGMapStylePOI *eventPoint(unsigned event) __asm__("FUN_0926dd00");
    CGMapStyleTopTarget *intermediateTarget(unsigned number) __asm__("FUN_0926dd7c");
    CGMapStyleTopTarget *target(int type, unsigned number) __asm__("FUN_0926de0c");
    int setKindState(int kind, int id, int state) __asm__("FUN_0926dffc");
    unsigned char eventPriority(unsigned event) __asm__("FUN_0926e0d4");
    int selectEvent(const unsigned short *events, int count) __asm__("FUN_0926e104");
    CGMapStyleEventLine *eventLine(const unsigned short *events, int count, int isOnRoute, int isOnBothSides) __asm__("FUN_0926e240");
    int isLatinStyle(int type, int length) __asm__("FUN_0926e324");
    CGMapStyleEvent *event(const unsigned short *events, int count, int isOnRoute, int isOnBothSides) __asm__("FUN_0926e370");
    CGMapNameIcon *markerIcon(int marker, SGMapStylePosition &anchor, void *loader) __asm__("FUN_0926e470");
    int findPerspective(unsigned scale, CMapPerspective &perspective) __asm__("FUN_0926e828");
    void dump() __asm__("FUN_0926e918");
    void loadFonts() __asm__("FUN_0926ec84");

private:
    enum { FontCount = 50, CityCount = 7, FirstCityType = 67 };

    CGMapStylePriorityCollisionRule &collisionRule() { return reinterpret_cast<CGMapStylePriorityCollisionRule &>(m_layerTable); }

    int m_280[169];
    int m_956;
    unsigned m_majorVersion;
    unsigned m_minorVersion;
    CGMapFontList m_fonts;
    int m_984;
    float m_brightness;
    unsigned m_allKinds;
    int m_lightAngle;
    int m_isGray;
    float m_heightParameters[2];
    unsigned m_scaleCount;
    const unsigned *m_scales;
    unsigned m_mapScale;
    unsigned m_scaleIndex;
    const unsigned *m_carsorScales;
    unsigned m_carsorScaleCount;
    const int *m_namingDistances;
    unsigned m_namingDistanceCount;
    CGMapStyleTopTarget *m_finalTarget;
    CGMapStyleTopTarget *m_intermediateTargets;
    unsigned m_intermediateTargetCount;
    CGMapStyleTopTarget *m_topTargets;
    unsigned m_topTargetCount;
    CGMapStyleTopTarget *m_preselectTargets;
    unsigned m_preselectTargetCount;
    CGMapStylePOIHandler m_points;
    CGMapStyleTopTarget *m_vcardTargets;
    unsigned m_vcardTargetCount;
    unsigned *m_vcardTargetOfType;
    unsigned m_firstVcardTarget;
    unsigned m_lastVcardTarget;
    CGMapStyleTopTarget *m_alertPoints;
    unsigned m_alertPointCount;
    unsigned *m_alertPointOfType;
    unsigned m_firstAlertPoint;
    unsigned m_lastAlertPoint;
    CGMapStyleCity *m_cities;
    unsigned m_cityCount;
    CGMapStyleAreaHandler m_areas;
    CGMapStyleRouteTraces *m_routeTraces;
    unsigned m_routeTracesCount;
    CGMapStyleRouteTraces *m_ruleTraces;
    CGMapStyle **m_tracesOfRule;
    unsigned m_ruleTracesCount;
    CGMapStyleStreetRules m_rules;
    CGMapStyleStreetHandler m_streets;
    unsigned m_carsorCount;
    const SGMapStyleCarsor *m_carsors;
    const SGMapStyleScaleRange *m_overlapRanges;
    unsigned m_overlapRangeCount;
    const SGMapStyleOverlapRule *m_overlapRules;
    const SGMapStylePerspective *m_perspectives;
    int m_perspectiveCount;
    const SGMapStyleScaleRange *m_orderRanges;
    unsigned m_orderRangeCount;
    const unsigned *m_order;
    const SGMapStyleEvent *m_eventStyles;
    unsigned m_eventStyleCount;
    CGMapStyleEvent *m_events;
    int m_eventCount;
    CGMapStyleEvent *m_routeEvents;
    int m_routeEventCount;
    CGMapStyleEvent *m_bothSidesEvents;
    int m_bothSidesEventCount;
    CGMapStyleEvent *m_bothSidesRouteEvents;
    int m_bothSidesRouteEventCount;
    CGMapStyleManeuver m_maneuver;
    CGMapStyle *m_1532;
    int m_1536;
    int m_isRouteStyleForced;
    int m_zOrders[NamingCount];
    unsigned m_zOrderRangeCounts[NamingCount];
    const SGMapStyleScaleRange *m_zOrderRanges[NamingCount];
    CGMapStylePOI m_tunnelPoint;
    CGMapStyleContainer m_defaultStyle;
    CGMapStylePOI *m_eventPoints;
    unsigned m_eventPointCount;
    const unsigned *m_eventMap;
    unsigned m_eventMapCount;
    int m_eventOrder;
    const SGMapStyleMarker *m_markers[MarkerCount];
    unsigned m_markerCounts[MarkerCount];
    float m_faceFadeOut[4];
    float m_minimumNamingScale;
    CGMapStyleEventLine m_defaultEventLine;
    CGMapStyleEventLine *m_eventLines;
    int m_eventLineCount;
    CGMapStyleEventLine *m_routeEventLines;
    int m_routeEventLineCount;
    CGMapStyleEventLine *m_bothSidesEventLines;
    int m_bothSidesEventLineCount;
    CGMapStyleEventLine *m_bothSidesRouteEventLines;
    int m_bothSidesRouteEventLineCount;
    CGMapStyleStreetSignHandler m_signs;
    CGMapStyleScales m_defaultScales;
    CGMapStyleCrosshair3D m_crosshair;
    CGMapStyleCarsor3D m_carsor;
    CGMapStyleRouteTraces m_defaultTraces;
    int m_isCarsorVisible;
    int m_namingAttributes[NamingCount];
    unsigned m_maximumScale;
    int m_2336;
    int m_2340;
    const unsigned *m_accuracies;
    unsigned m_accuracyCount;
    float m_heightScale;
    float m_normalScale;
    unsigned m_shadowScale;
    const SGMapStyleShadowRange *m_shadowRanges;
    int m_shadowRangeCount;
    const SGMapStyleShadow *m_shadow;
    int m_targetMode;
    int m_terrainScale;
    int m_hasTmcStyles;
    float m_density;
    int m_isReloadNeeded;
    int m_2396[3];
    CGMapStyleScrolling m_scrolling;
    int m_isScaleChanged;
    int m_isStyleChanged;
    float m_namingDepthScale;
    int m_isNamingDepthTested;
    int m_isCityModelDepthTestDisabled;
};

#endif
