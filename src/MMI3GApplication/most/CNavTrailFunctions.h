#ifndef CNAVTRAILFUNCTIONS_H
#define CNAVTRAILFUNCTIONS_H

#pragma interface

#include "CMostNavProperty.h"

class CNavTrailRecordingFunction : public CMostPropertyCtl {
public:
    CNavTrailRecordingFunction();
    ~CNavTrailRecordingFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_byte;
    CMostULongItem m_state;
};

class CNavTrailListFunction : public CMostPropertyCtl {
public:
    CNavTrailListFunction();
    ~CNavTrailListFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostULongItem m_ulong0;
    CMostULongItem m_ulong1;
    CHBParaTag m_tag;
    CMostStringItem m_data0;
    CMostStringItem m_data1;
};

class CNavTrailDeleteFunction : public CMostPropertyCtl {
public:
    CNavTrailDeleteFunction();
    ~CNavTrailDeleteFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_data0;
    CMostStringItem m_data1;
};

class CNavTrailRenameFunction : public CMostPropertyCtl {
public:
    CNavTrailRenameFunction();
    ~CNavTrailRenameFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_data;
    CMostSource m_byte;
};

class CNavTrailExportFunction : public CMostPropertyCtl {
public:
    CNavTrailExportFunction();
    ~CNavTrailExportFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_data;
};

#endif
