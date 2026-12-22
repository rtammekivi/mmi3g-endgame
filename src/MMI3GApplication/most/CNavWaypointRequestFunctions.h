#ifndef CNAVWAYPOINTREQUESTFUNCTIONS_H
#define CNAVWAYPOINTREQUESTFUNCTIONS_H

#pragma interface

#include "CMostNavProperty.h"

class CNavWaypointListFunction : public CMostPropertyCtl {
public:
    CNavWaypointListFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostULongItem m_position;
    CMostULongItem m_count;
    CHBParaTag m_fields;
    CMostStringItem m_filter;
    CMostSource m_byte;
    CMostStringItem m_data;
};

class CNavWaypointCountFunction : public CMostPropertyCtl {
public:
    CNavWaypointCountFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_data;
};

class CNavWaypointSearchFunction : public CMostPropertyCtl {
public:
    CNavWaypointSearchFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostULongItem m_position;
    CMostULongItem m_count;
    CHBParaTag m_fields;
    CMostStringItem m_filter;
    CMostULongItem m_resultValue;
};

class CNavWaypointImportCancelFunction : public CMostPropertyCtl {
public:
    CNavWaypointImportCancelFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_byte0;
    CMostULongItem m_ulong0;
    CMostULongItem m_ulong1;
    CMostSource m_byte1;
};

class CNavWaypointExportFunction : public CMostPropertyCtl {
public:
    CNavWaypointExportFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostULongItem m_ulong;
    CMostULongItem m_index;
    CMostULongItem m_id;
    CMostSource m_type;
    CHBParaTag m_distance;
    CHBParaTag m_direction;
    CHBParaTag m_time;
};

class CNavWaypointExportCancelFunction : public CMostPropertyCtl {
public:
    CNavWaypointExportCancelFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostULongItem m_ulong0;
    CMostULongItem m_ulong1;
    CHBParaTag m_tag;
};

class CNavWaypointStoreFunction : public CMostPropertyCtl {
public:
    CNavWaypointStoreFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostULongItem m_ulong0;
    CMostULongItem m_ulong1;
    CHBParaTag m_tag;
    CMostSource m_byte0;
    CMostStringItem m_data0;
    CMostSource m_byte1;
    CMostStringItem m_data1;
};

class CNavFunctionfa6 : public CMostPropertyCtl {
public:
    CNavFunctionfa6();
    virtual void p0();
    virtual void c0();

private:
    CMostULongItem m_ulong0;
    CMostULongItem m_ulong1;
    CHBParaTag m_tag;
    CMostSource m_byte;
    CMostStringItem m_data;
};

class CNavWaypointGuidanceFunction : public CMostPropertyCtl {
public:
    CNavWaypointGuidanceFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_session;
    CMostULongItem m_ulong;
    CMostShortItem m_imported;
    CMostShortItem m_rejected;
    CMostShortItem m_total;
    CMostSource m_state;
    CMostStringItem m_text;
};

class CNavWaypointImportFunction : public CMostPropertyCtl {
public:
    CNavWaypointImportFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_tag;
    CMostShortItem m_short0;
    CMostShortItem m_short1;
    CMostShortItem m_short2;
    CMostShortItem m_short3;
};

class CNavFunctionfa1 : public CMostPropertyCtl {
public:
    CNavFunctionfa1();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_tag0;
    CHBParaTag m_tag1;
    CMostStringItem m_data;
    CHBParaTag m_tag2;
};

class CNavDestinationExportFunction : public CMostPropertyCtl {
public:
    CNavDestinationExportFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_tag;
    CMostStringItem m_data;
    CHBParaTag m_session;
};

class CNavWaypointRenameFunction : public CMostPropertyCtl {
public:
    CNavWaypointRenameFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_tag0;
    CHBParaTag m_tag1;
};

#endif
