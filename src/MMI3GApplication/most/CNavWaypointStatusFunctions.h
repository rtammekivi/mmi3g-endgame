#ifndef CNAVWAYPOINTSTATUSFUNCTIONS_H
#define CNAVWAYPOINTSTATUSFUNCTIONS_H

#pragma interface

#include "CMostNavProperty.h"

class CNavWaypointGuidanceStatusFunction : public CMostValueProperty {
public:
    CNavWaypointGuidanceStatusFunction();
    ~CNavWaypointGuidanceStatusFunction();
    virtual void p0();

private:
    CMostULongItem m_active;
    CMostULongItem m_mode;
    CMostULongItem m_routeId;
};

class CNavWaypointStatusFunction : public CMostValueProperty {
public:
    CNavWaypointStatusFunction();
    ~CNavWaypointStatusFunction();
    virtual void p0();

private:
    CMostULongItem m_state;
    CMostULongItem m_count;
};

class CNavNextWaypointFunction : public CMostValueProperty {
public:
    CNavNextWaypointFunction();
    ~CNavNextWaypointFunction();
    virtual void p0();

private:
    CMostSource m_index;
    CMostULongItem m_distance;
    CMostULongItem m_direction;
    CMostULongItem m_time;
};

class CNavWaypointCompassFunction : public CMostValueProperty {
public:
    CNavWaypointCompassFunction();
    ~CNavWaypointCompassFunction();
    virtual void p0();

private:
    CMostSource m_heading;
    CMostULongItem m_bearing;
    CMostULongItem m_distance;
    CMostULongItem m_state;
};

class CNavWaypointArrivalFunction : public CMostValueProperty {
public:
    CNavWaypointArrivalFunction();
    ~CNavWaypointArrivalFunction();
    virtual void p0();

private:
    CMostLongItem m_distance;
    CHBParaBool m_time;
    CMostSource m_state;
};

class CNavWaypointSpeedFunction : public CMostValueProperty {
public:
    CNavWaypointSpeedFunction();
    ~CNavWaypointSpeedFunction();
    virtual void p0();

private:
    CMostLongItem m_speed;
    CHBParaBool m_average;
    CMostSource m_state;
};

class CNavWaypointAltitudeFunction : public CMostValueProperty {
public:
    CNavWaypointAltitudeFunction();
    ~CNavWaypointAltitudeFunction();
    virtual void p0();

private:
    CMostSource m_altitude;
    CMostSource m_state;
};

class CNavWaypointPositionFunction : public CMostValueProperty {
public:
    CNavWaypointPositionFunction();
    ~CNavWaypointPositionFunction();
    virtual void p0();

private:
    CHBParaTag m_longitude;
    CMostShortItem m_latitude;
    CMostShortItem m_altitude;
    CMostShortItem m_heading;
    CMostSource m_state;
};

class CNavWaypointTrackFunction : public CMostValueProperty {
public:
    CNavWaypointTrackFunction();
    ~CNavWaypointTrackFunction();
    virtual void p0();

private:
    CHBParaTag m_index;
    CMostShortItem m_count;
    CMostShortItem m_length;
    CMostShortItem m_time;
    CMostSource m_state;
};

#endif
