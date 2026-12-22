#ifndef CGMAP2DREQUEST_H
#define CGMAP2DREQUEST_H

#include "CGMap2DCtrl.h"
#include "CGMapFeature.h"

template <> CHBList<double> &CHBList<double>::operator=(const CHBList<double> &other);

struct CGMapObjectFilter {
    CGMapObjectFilter &operator=(const CGMapObjectFilter &other) __asm__("FUN_08d2c78c");

    int m_type;
    char m_objects[16];
};

class CGMap2DParams {
public:
    void setScale(const float &scale) { m_scale = scale; }
    void setScrollStep(const CGMapPoint &step) { m_scrollStep = step; }
    void setScrollInterval(const int &interval) { m_scrollInterval = interval; }
    void setCenter(const CGMapPosition &center) { m_center = center; }
    void setViewport(const CGMapArea &viewport) { m_viewport = viewport; }
    void setDirection(const unsigned short &direction) { m_direction = direction; }
    void setInterval(const unsigned short &interval) { m_interval = interval; }
    void setWidth(const unsigned short &width) { m_width = width; }
    void setSpeed(const double &speed) { m_speed = speed; }
    void setAcceleration(const double &acceleration) { m_acceleration = acceleration; }
    void setStep(const unsigned short &step) { m_step = step; }
    void setStart(const CGMapPosition &start) { m_start = start; }
    void setAngle(const int &angle) { m_angle = angle; }
    void setScrollHeight(const unsigned short &height) { m_scrollHeight = height; }
    void setScrollWidth(const unsigned short &width) { m_scrollWidth = width; }
    void setTarget(const CGMapPosition &target) { m_target = target; }
    void setPosition(const CGMapPosition &position) { m_position = position; }
    void setMode(const int &mode) { m_mode = mode; }
    void setRotation(const short &rotation) { m_rotation = rotation; }
    void setFilterMode(const int &mode) { m_filterMode = mode; }
    void setFilter(const CGMapObjectFilter &filter) { m_filter = filter; }
    void setHotPointX(const unsigned short &x) { m_hotPointX = x; }
    void setHotPointY(const unsigned short &y) { m_hotPointY = y; }
    void setStyle(const int &style) { m_style = style; }
    void setStyleState(const int &state) { m_styleState = state; }
    void setRouteStyle(const int &type) { m_routeStyle = type; }
    void setDayStyle(const int &style) { m_dayStyle = style; }
    void setNightStyle(const int &style) { m_nightStyle = style; }
    void setNewCenter(const CGMapPosition &center) { m_newCenter = center; }
    void setFrom(const CGMapPosition &from) { m_from = from; }
    void setTo(const CGMapPosition &to) { m_to = to; }
    void setScaleIndex(const int &index) { m_scaleIndex = index; }
    void setHighlight(const CGMapHighlight &highlight) { m_highlight = *(const int *)&highlight; }
    void setHighlightType(const int &type) { m_highlightType = type; }
    void setHighlightState(const int &state) { m_highlightState = state; }
    void setX(const int &x) { m_x = x; }
    void setY(const int &y) { m_y = y; }
    void setRectWidth(const int &width) { m_rectWidth = width; }
    void setRectHeight(const int &height) { m_rectHeight = height; }
    void setRectState(const int &state) { m_rectState = state; }
    void setFeatures(const CHBList<CGMapFeature> &features) { m_features = features; }
    void setFeatureId(const int &id) { m_featureId = id; }
    void setFeatureGroup(const int &group) { m_featureGroup = group; }
    void setFeaturePriority(const int &priority) { m_featurePriority = priority; }
    void setRoute(const CGMapFeature &route) { m_route = route; }
    void setRouteStart(const int &start) { m_routeStart = start; }
    void setRouteDistance(const int &distance) { m_routeDistance = distance; }
    void setRouteSpeed(const int &speed) { m_routeSpeed = speed; }
    void setRouteDirection(const int &direction) { m_routeDirection = direction; }
    void setDragArea(const CGMapDragArea &area) { m_dragArea = area; }
    void setActive(const int &isActive) { m_isActive = isActive; }
    void setLayer(const int &layer) { m_layer = layer; }
    void setRadius(const int &radius) { m_radius = radius; }
    void setLayers(const int &layers) { m_layers = layers; }
    void setExtended(const int &isExtended) { m_isExtended = isExtended; }
    void setTilt(const unsigned short &tilt) { m_tilt = tilt; }
    void setTime(const long long &time) { m_time = time; }
    void setFirstInset(const CGMapPoint &inset) { m_firstInset = inset; }
    void setLastInset(const CGMapPoint &inset) { m_lastInset = inset; }
    void setScreenId(const int &id) { m_screenId = id; }
    void setScreenMode(const int &mode) { m_screenMode = mode; }
    void setScreenRange(const long long &range) { m_screenRange = range; }
    void setScreenWidth(const int &width) { m_screenWidth = width; }
    void setScreenHeight(const int &height) { m_screenHeight = height; }
    void setScreenFormat(const int &format) { m_screenFormat = format; }
    void setScreenColors(const int &colors) { m_screenColors = colors; }
    void setScreenQuality(const unsigned short &quality) { m_screenQuality = quality; }
    void setDragType(const int &type) { m_dragType = type; }
    void setDragState(const int &state) { m_dragState = state; }
    void setTicks(const int &ticks) { m_ticks = ticks; }
    void setTickStep(const CGMapPoint &step) { m_tickStep = step; }

private:
    int m_viewMode;
    float m_scale;
    short m_viewRotation;
    char m_camera[32];
    int m_zoomState;
    CGMapPoint m_scrollStep;
    int m_scrollInterval;
    CGMapPosition m_center;
    char p76[4];
    CGMapArea m_viewport;
    int m_isEnabled;
    char m_scales[20];
    unsigned short m_direction;
    unsigned short m_interval;
    unsigned short m_width;
    double m_speed;
    double m_acceleration;
    unsigned short m_step;
    CGMapPosition m_start;
    int m_angle;
    unsigned short m_scrollHeight;
    unsigned short m_scrollWidth;
    CGMapPosition m_target;
    CGMapPosition m_position;
    int m_mode;
    short m_rotation;
    int m_filterMode;
    CGMapObjectFilter m_filter;
    char p236[4];
    unsigned short m_hotPointX;
    unsigned short m_hotPointY;
    char p244[48];
    int m_style;
    int m_styleState;
    int m_routeStyle;
    int m_dayStyle;
    int m_nightStyle;
    CGMapPosition m_newCenter;
    CGMapPosition m_from;
    CGMapPosition m_to;
    int m_scaleIndex;
    int m_highlight;
    int m_highlightType;
    int m_highlightState;
    char p376[4];
    int m_x;
    int m_y;
    int m_rectWidth;
    int m_rectHeight;
    int m_rectState;
    CHBList<CGMapFeature> m_features;
    int m_featureId;
    int m_featureGroup;
    int m_featurePriority;
    CGMapFeature m_route;
    int m_routeStart;
    int m_routeDistance;
    int m_routeSpeed;
    int m_routeDirection;
    char p664[32];
    CGMapDragArea m_dragArea;
    int m_isActive;
    char p720[16];
    int m_layer;
    char p740[4];
    int m_radius;
    int m_layers;
    int m_isExtended;
    char p756[16];
    unsigned short m_tilt;
    char p774[34];
    long long m_time;
    CGMapPoint m_firstInset;
    CGMapPoint m_lastInset;
    char p832[8];
    int m_screenId;
    int m_screenMode;
    long long m_screenRange;
    int m_screenWidth;
    int m_screenHeight;
    int m_screenFormat;
    int m_screenColors;
    unsigned short m_screenQuality;
    char p874[118];
    int m_dragType;
    int m_dragState;
    char p1000[40];
    int m_ticks;
    CGMapPoint m_tickStep;
};

struct CGMap2DRequest {
    char p0[52];
    int m_sequence;
    CGMap2DParams m_params;
};

#endif
