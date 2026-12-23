#ifndef CNAVLOCATIONFUNCTIONS_H
#define CNAVLOCATIONFUNCTIONS_H

#pragma interface

#include "CMostNavProperty.h"

class CNavFunction722 : public CMostPropertyCtl {
public:
    CNavFunction722();
    ~CNavFunction722();
    virtual void p0();
    virtual void c0();

private:
    CMostULongItem m_ulong;
    CMostLongItem m_long;
    CMostSource m_byte0;
    CHBParaTag m_tag0;
    CHBParaTag m_tag1;
    CMostSource m_byte1;
    CMostSource m_byte2;
};

class CNavFunction723 : public CMostPropertyCtl {
public:
    CNavFunction723();
    ~CNavFunction723();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_data;
    CMostSource m_byte;
};

class CNavFunction741 : public CMostPropertyCtl {
public:
    CNavFunction741();
    ~CNavFunction741();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_data;
};

class CNavFunction742 : public CMostTriggerMethod {
public:
    CNavFunction742();
    ~CNavFunction742();
    virtual void p0();
    virtual void c0();
};

#endif
