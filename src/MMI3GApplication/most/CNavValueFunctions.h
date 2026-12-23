#ifndef CNAVVALUEFUNCTIONS_H
#define CNAVVALUEFUNCTIONS_H

#pragma interface

#include "CMostNavProperty.h"

class CNavFunctiondf2 : public CMostPropertyCtl {
public:
    CNavFunctiondf2();
    ~CNavFunctiondf2();
    virtual void p0();
    virtual void c0();

private:
    CMostShortItem m_short;
    CMostSource m_byte0;
    CMostStringItem m_data0;
    CMostStringItem m_data1;
    CMostSource m_byte1;
};

class CNavFunctiondf3 : public CMostPropertyCtl {
public:
    CNavFunctiondf3();
    ~CNavFunctiondf3();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_tag;
    CMostULongItem m_ulong0;
    CMostULongItem m_ulong1;
    CMostULongItem m_ulong2;
    CMostSource m_byte0;
    CMostSource m_byte1;
    CMostULongItem m_ulong3;
    CMostStringItem m_data0;
    CMostULongItem m_ulong4;
    CMostULongItem m_ulong5;
    CMostSource m_byte2;
    CMostStringItem m_data1;
};

#endif
