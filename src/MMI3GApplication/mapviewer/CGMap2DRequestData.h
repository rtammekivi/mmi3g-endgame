#ifndef CGMAP2DREQUESTDATA_H
#define CGMAP2DREQUESTDATA_H
#pragma interface

#include "CGMap2DMessage.h"

class CHBOutputStream;

struct CGMap2DPoint {
    CGMap2DPoint() : m_x(0), m_y(0) {}

    int m_x;
    int m_y;
};

class CGMap2DScaleList {
public:
    CGMap2DScaleList();
    CHBOutputStream &write(CHBOutputStream &stream) const __asm__("FUN_08d2e7d4");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_08d2e918");

private:
    int m_data[5];
};

struct CGMap2DObjectFilter {
    CGMap2DObjectFilter();

    int m_data[5];
};

struct CGMap2DObjectStates {
    CGMap2DObjectStates();

    int m_data[5];
};

struct CGMap2DHotArea {
    CGMap2DHotArea();

    int m_data[6];
};

class CGMap2DFeatureList {
public:
    CGMap2DFeatureList();
    CHBOutputStream &write(CHBOutputStream &stream) const __asm__("FUN_08d2e83c");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_08d2e98c");

private:
    int m_data[31];
};

struct CGMap2DFeature {
    CGMap2DFeature();

    int m_data[28];
};

class CGMap2DIconList {
public:
    CGMap2DIconList();
    CHBOutputStream &write(CHBOutputStream &stream) const __asm__("FUN_08d2d7d0");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_08d2d68c");

private:
    int m_data[8];
};

struct CGMap2DDragArea {
    enum { Type = 2 };

    CGMap2DDragArea() : m_type(Type), m_left(0), m_top(0) {}

    int m_type;
    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
};

class CGMap2DIdList {
public:
    CGMap2DIdList();
    CHBOutputStream &write(CHBOutputStream &stream) const __asm__("FUN_080ec7f4");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_080ec98c");

private:
    int m_data[4];
};

class CGMap2DDragList {
public:
    CGMap2DDragList();
    CHBOutputStream &write(CHBOutputStream &stream) const __asm__("FUN_0816b2c8");
    CHBInputStream &read(CHBInputStream &stream) __asm__("FUN_0816bd00");

private:
    int m_data[11];
};

struct CGMap2DLocation {
    CGMap2DLocation();

    int m_data[8];
};

struct CGMap2DRequestData {
    CGMap2DRequestData();
    CGMap2DRequestData(CHBInputStream &stream);

    int m_viewMode;
    float m_scale;
    short m_viewRotation;
    CGMap2DCameraState m_camera;
    int m_zoomState;
    CGMap2DPoint m_scrollStep;
    int m_scrollInterval;
    CGMap2DPosition m_center;
    int m_isCentered;
    CGMap2DRect m_viewport;
    int m_isEnabled;
    CGMap2DScaleList m_scales;
    unsigned short m_direction;
    unsigned short m_interval;
    unsigned short m_width;
    double m_speed;
    double m_acceleration;
    unsigned short m_step;
    CGMap2DPosition m_start;
    int m_angle;
    unsigned short m_scrollHeight;
    unsigned short m_scrollWidth;
    CGMap2DPosition m_target;
    CGMap2DPosition m_position;
    int m_mode;
    short m_rotation;
    int m_filterMode;
    CGMap2DObjectFilter m_filter;
    int m_isFiltered;
    unsigned short m_hotPointX;
    unsigned short m_hotPointY;
    CGMap2DObjectStates m_objectStates;
    CGMap2DHotArea m_hotArea;
    int m_visibility;
    int m_style;
    int m_styleState;
    int m_routeStyle;
    int m_dayStyle;
    int m_nightStyle;
    CGMap2DPosition m_newCenter;
    CGMap2DPosition m_from;
    CGMap2DPosition m_to;
    int m_scaleIndex;
    int m_highlight;
    int m_highlightType;
    int m_highlightState;
    int m_windowZoomState;
    int m_x;
    int m_y;
    int m_rectWidth;
    int m_rectHeight;
    int m_rectState;
    CGMap2DFeatureList m_features;
    int m_featureId;
    int m_featureGroup;
    int m_featurePriority;
    CGMap2DFeature m_route;
    int m_routeStart;
    int m_routeDistance;
    int m_routeSpeed;
    int m_routeDirection;
    CGMap2DIconList m_icons;
    CGMap2DDragArea m_dragArea;
    int m_isActive;
    CGMap2DIdList m_routeIds;
    int m_layer;
    int m_isLayerVisible;
    int m_radius;
    int m_layers;
    int m_isExtended;
    CGMap2DRect m_window;
    unsigned short m_tilt;
    CGMap2DIconList m_destinations;
    long long m_time;
    CGMap2DPoint m_firstInset;
    CGMap2DPoint m_lastInset;
    CGMap2DPoint m_screenPosition;
    int m_screenId;
    int m_screenMode;
    long long m_screenRange;
    int m_screenWidth;
    int m_screenHeight;
    int m_screenFormat;
    int m_screenColors;
    unsigned short m_screenQuality;
    CGMap2DArea m_limits;
    CGMap2DDragList m_dragObjects;
    int m_dragType;
    int m_dragState;
    CGMap2DLocation m_location;
    int m_language;
    int m_countdown;
    int m_ticks;
    CGMap2DPoint m_tickStep;
};

CHBOutputStream &operator<<(CHBOutputStream &stream, const CGMap2DRequestData &data) __asm__("FUN_08d2ea00");
CHBInputStream &operator>>(CHBInputStream &stream, CGMap2DRequestData &data) __asm__("FUN_08d2ef84");

#endif
