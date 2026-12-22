#ifndef CNAVROUTELISTFUNCTIONS_H
#define CNAVROUTELISTFUNCTIONS_H

#pragma interface

#include "CMostNavProperty.h"

class CNavRouteSectionsFunction : public CMostPropertyCtl {
public:
    CNavRouteSectionsFunction();
    ~CNavRouteSectionsFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_routeHandle;
    CMostStringItem m_sections;
    CMostStringItem m_data;
};

class CNavFunction471 : public CMostPropertyCtl {
public:
    CNavFunction471();
    ~CNavFunction471();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_tag;
    CMostStringItem m_data;
};

class CNavFunction472 : public CMostPropertyCtl {
public:
    CNavFunction472();
    ~CNavFunction472();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_byte0;
    CMostSource m_byte1;
    CHBParaString m_text;
};

class CNavRouteListFunction : public CMostPropertyCtl {
public:
    CNavRouteListFunction();
    ~CNavRouteListFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_position;
    CMostLongItem m_size;
    CMostSource m_criteria;
    CMostSource m_direction;
    CMostSource m_mode;
    CMostSource m_filter;
    CMostULongItem m_count;
    CMostStringItem m_routes;
};

class CNavRouteSegmentsFunction : public CMostPropertyCtl {
public:
    CNavRouteSegmentsFunction();
    ~CNavRouteSegmentsFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostShortItem m_short;
    CHBParaTag m_tag0;
    CHBParaTag m_tag1;
    CMostSource m_byte0;
    CMostStringItem m_data0;
    CMostSource m_byte1;
    CMostStringItem m_data1;
};

class CNavSegmentsCancelFunction : public CMostValueProperty {
public:
    CNavSegmentsCancelFunction();
    ~CNavSegmentsCancelFunction();
    virtual void p0();

private:
    CHBParaTag m_state;
    CMostLongItem m_length;
    CMostLongItem m_time;
};

class CNavDeviationInfoFunction : public CMostValueProperty {
public:
    CNavDeviationInfoFunction();
    ~CNavDeviationInfoFunction();
    virtual void p0();

private:
    CHBParaTag m_tag;
    CMostStringItem m_data;
    CMostSource m_byte;
};

class CNavFunctionf7a : public CMostPropertyCtl {
public:
    CNavFunctionf7a();
    ~CNavFunctionf7a();
    virtual void p0();
    virtual void c0();

private:
    CMostShortItem m_short;
    CMostStringItem m_data0;
    CMostLongItem m_long0;
    CMostLongItem m_long1;
    CMostSource m_byte0;
    CMostStringItem m_data1;
    CMostSource m_byte1;
    CMostStringItem m_data2;
};

#endif
