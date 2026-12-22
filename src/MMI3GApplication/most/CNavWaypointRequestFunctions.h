#ifndef CNAVWAYPOINTREQUESTFUNCTIONS_H
#define CNAVWAYPOINTREQUESTFUNCTIONS_H

#pragma interface

#include "CMostNavProperty.h"

class CNavWaypointListFunction : public CMostPropertyCtl {
public:
    CNavWaypointListFunction();
    ~CNavWaypointListFunction();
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
    ~CNavWaypointCountFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_data;
};

class CNavWaypointSearchFunction : public CMostPropertyCtl {
public:
    CNavWaypointSearchFunction();
    ~CNavWaypointSearchFunction();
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
    ~CNavWaypointImportCancelFunction();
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
    ~CNavWaypointExportFunction();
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
    ~CNavWaypointExportCancelFunction();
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
    ~CNavWaypointStoreFunction();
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
    ~CNavFunctionfa6();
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
    ~CNavWaypointGuidanceFunction();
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
    ~CNavWaypointImportFunction();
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
    ~CNavFunctionfa1();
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
    ~CNavDestinationExportFunction();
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
    ~CNavWaypointRenameFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_tag0;
    CHBParaTag m_tag1;
};

#endif
