#ifndef CNAVZOOMFUNCTIONS_H
#define CNAVZOOMFUNCTIONS_H

#pragma interface

#include "CMostNavProperty.h"

class CNavZoomStartFunction : public CMostPropertyCtl {
public:
    CNavZoomStartFunction();
    ~CNavZoomStartFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_tag;
    CMostULongItem m_ulong;
    CMostLongItem m_long0;
    CMostLongItem m_long1;
};

class CNavFunctione21 : public CMostValueProperty {
public:
    CNavFunctione21();
    ~CNavFunctione21();
    virtual void p0();

private:
    CHBParaTag m_tag0;
    CMostULongItem m_ulong0;
    CHBParaTag m_tag1;
    CMostULongItem m_ulong1;
    CMostSource m_byte0;
    CMostSource m_byte1;
};

class CNavZoomStopFunction : public CMostPropertyCtl {
public:
    CNavZoomStopFunction();
    ~CNavZoomStopFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_tag;
    CMostSource m_byte0;
    CMostSource m_byte1;
    CMostULongItem m_ulong;
    CMostLongItem m_long0;
    CMostLongItem m_long1;
    CMostLongItem m_long2;
    CMostLongItem m_long3;
    CMostLongItem m_long4;
    CMostLongItem m_long5;
    CMostLongItem m_long6;
    CMostLongItem m_long7;
    CMostStringItem m_data;
};

class CNavZoomImageFunction : public CMostPropertyCtl {
public:
    CNavZoomImageFunction();
    ~CNavZoomImageFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_session;
    CMostSource m_byte0;
    CMostSource m_byte1;
    CMostULongItem m_ulong;
    CMostLongItem m_long0;
    CMostLongItem m_long1;
    CMostLongItem m_long2;
    CMostLongItem m_long3;
    CMostLongItem m_long4;
    CMostLongItem m_long5;
    CMostLongItem m_long6;
    CMostLongItem m_long7;
    CMostStringItem m_image;
};

#endif
