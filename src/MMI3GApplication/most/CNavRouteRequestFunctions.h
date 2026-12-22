#ifndef CNAVROUTEREQUESTFUNCTIONS_H
#define CNAVROUTEREQUESTFUNCTIONS_H

#pragma interface

#include "CMostNavProperty.h"

class CNavRouteSwitchFunction : public CMostPropertyCtl {
public:
    CNavRouteSwitchFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_tag;
    CMostStringItem m_data;
};

class CNavFunction462 : public CMostPropertyCtl {
public:
    CNavFunction462();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_tag;
    CMostStringItem m_data;
};

class CNavRouteDeleteFunction : public CMostPropertyCtl {
public:
    CNavRouteDeleteFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_routeHandle;
};

class CNavRouteActivationFunction : public CMostPropertyCtl {
public:
    CNavRouteActivationFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_routeHandle;
};

class CNavTripStoreFunction : public CMostPropertyCtl {
public:
    CNavTripStoreFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_routeHandle;
    CHBParaTag m_tag;
};

class CNavDeviationCalculateFunction : public CMostPropertyCtl {
public:
    CNavDeviationCalculateFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_routeHandle;
    CMostStringItem m_data;
};

class CNavFunctiond66 : public CMostPropertyCtl {
public:
    CNavFunctiond66();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_tag;
    CMostStringItem m_data;
};

class CNavFunction46a : public CMostPropertyCtl {
public:
    CNavFunction46a();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_data;
};

class CNavFunction46b : public CMostPropertyCtl {
public:
    CNavFunction46b();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_data0;
    CMostStringItem m_data1;
};

class CNavFunction46c : public CMostPropertyCtl {
public:
    CNavFunction46c();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_byte0;
    CMostSource m_byte1;
    CHBParaString m_text;
};

class CNavFunction46d : public CMostPropertyCtl {
public:
    CNavFunction46d();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_data0;
    CMostStringItem m_data1;
};

class CNavFunction46e : public CMostPropertyCtl {
public:
    CNavFunction46e();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_byte;
    CMostStringItem m_data;
};

class CNavRouteStopFunction : public CMostPropertyCtl {
public:
    CNavRouteStopFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_tag;
    CHBParaTag m_routeHandle;
};

class CNavRouteCancelFunction : public CMostTriggerMethod {
public:
    CNavRouteCancelFunction();
    virtual void p0();
    virtual void c0();
};

class CNavFunction475 : public CMostPropertyCtl {
public:
    CNavFunction475();
    virtual void p0();
    virtual void c0();
};

#endif
