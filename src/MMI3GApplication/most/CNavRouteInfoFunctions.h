#ifndef CNAVROUTEINFOFUNCTIONS_H
#define CNAVROUTEINFOFUNCTIONS_H

#pragma interface

#include "CMostNavProperty.h"

class CNavRouteInfoFunction : public CMostValueProperty {
public:
    CNavRouteInfoFunction();
    virtual void p0();

private:
    CHBParaTag m_routeId;
    CMostShortItem m_distance;
    CMostShortItem m_deviation;
    CMostShortItem m_time;
    CMostSource m_isValid;
};

class CNavRouteInfoExFunction : public CMostValueProperty {
public:
    CNavRouteInfoExFunction();
    virtual void p0();

private:
    CHBParaTag m_routeId;
    CMostLongItem m_distance;
    CMostLongItem m_deviation;
    CMostLongItem m_time;
    CMostSource m_isValid;
};

class CNavFunctiond67 : public CMostValueProperty {
public:
    CNavFunctiond67();
    virtual void p0();

private:
    CHBParaTag m_tag;
    CMostShortItem m_short0;
    CMostShortItem m_short1;
    CMostShortItem m_short2;
    CMostSource m_byte;
    CMostShortItem m_short3;
};

class CNavDestinationInfoFunction : public CMostValueProperty {
public:
    CNavDestinationInfoFunction();
    virtual void p0();

private:
    CHBParaTag m_routeId;
    CMostShortItem m_distance;
    CMostShortItem m_deviation;
    CMostShortItem m_time;
    CMostSource m_isValid;
};

class CNavWaypointInfoFunction : public CMostValueProperty {
public:
    CNavWaypointInfoFunction();
    virtual void p0();

private:
    CHBParaTag m_routeId;
    CMostSource m_waypoint;
    CMostShortItem m_distance;
    CMostShortItem m_deviation;
    CMostShortItem m_time;
    CMostSource m_isValid;
};

class CNavRouteCriteriaFunction : public CMostClassifiedProperty {
public:
    CNavRouteCriteriaFunction();
    virtual void p0();

private:
    CMostSource m_routeHandle;
    CMostLongItem m_criteria;
    CMostSource m_dynamic;
    CMostLongItem m_options;
};

class CNavRouteCountFunction : public CMostValueProperty {
public:
    CNavRouteCountFunction();
    virtual void p0();

private:
    CHBParaBool m_progress;
};

class CNavFunction27a : public CMostValueProperty {
public:
    CNavFunction27a();
    virtual void p0();

private:
    CMostShortItem m_short;
    CHBParaBool m_flag;
    CMostSource m_byte;
    CMostLongItem m_long;
};

class CNavFunction47a : public CMostValueProperty {
public:
    CNavFunction47a();
    virtual void p0();

private:
    CMostLongItem m_long;
    CHBParaBool m_flag;
    CMostSource m_byte;
};

class CNavLaneInfoFunction : public CMostValueProperty {
public:
    CNavLaneInfoFunction();
    virtual void p0();

private:
    CMostSource m_state;
    CMostStringItem m_lanes;
};

class CNavFunction47e : public CMostValueProperty {
public:
    CNavFunction47e();
    virtual void p0();

private:
    CMostSource m_byte0;
    CMostSource m_byte1;
};

class CNavFunctionf7f : public CMostValueProperty {
public:
    CNavFunctionf7f();
    virtual void p0();

private:
    CMostLongItem m_long0;
    CMostLongItem m_long1;
    CMostLongItem m_long2;
    CMostULongItem m_ulong;
};

class CNavTurnListFunction : public CMostValueProperty {
public:
    CNavTurnListFunction();
    virtual void p0();

private:
    CHBParaTag m_routeId;
    CMostStringItem m_turns;
};

class CNavFunctionf8c : public CMostPropertyCtl {
public:
    CNavFunctionf8c();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_tag0;
    CHBParaTag m_tag1;
    CHBParaTag m_tag2;
    CMostStringItem m_data;
};

class CNavFunctionfcf : public CMostValueProperty {
public:
    CNavFunctionfcf();
    virtual void p0();

private:
    CMostStringItem m_data;
};

class CNavGuidanceVersionFunction : public CMostValueProperty {
public:
    CNavGuidanceVersionFunction();
    virtual void p0();

private:
    CHBParaTag m_version;
    CHBParaTag m_supportedVersion;
    CMostStringItem m_data;
};

class CNavGpsInfoFunction : public CMostValueProperty {
public:
    CNavGpsInfoFunction();
    virtual void p0();
    virtual void p2() __asm__("FUN_08e168ac");

private:
    CMostSource m_fix;
    CMostSource m_visible;
    CMostSource m_used;
    CMostSource m_hdop;
    CMostSource m_vdop;
    CMostSource m_pdop;
    CMostStringItem m_time;
};

class CNavRouteStatusFunction : public CMostValueProperty {
public:
    CNavRouteStatusFunction();
    virtual void p0();

private:
    CHBParaTag m_routeHandle;
    CMostSource m_state;
    CHBParaTag m_progress;
    CMostLongItem m_length;
    CMostLongItem m_time;
    CMostLongItem m_delay;
    CMostLongItem m_criteria;
    CMostLongItem m_avoided;
    CMostLongItem m_options;
};

#endif
