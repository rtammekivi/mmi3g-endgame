#ifndef CNAVTRIPFUNCTIONS_H
#define CNAVTRIPFUNCTIONS_H

#pragma interface

#include "CMostNavProperty.h"

class CNavActiveTripFunction : public CMostValueProperty {
public:
    CNavActiveTripFunction();
    ~CNavActiveTripFunction();
    virtual void p0();

private:
    CMostSource m_tripId;
    CMostStringItem m_trip;
};

class CNavTripImportFunction : public CMostPropertyCtl {
public:
    CNavTripImportFunction();
    ~CNavTripImportFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostULongItem m_tripId;
    CHBParaString m_trip;
};

class CNavTripExportFunction : public CMostPropertyCtl {
public:
    CNavTripExportFunction();
    ~CNavTripExportFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_data;
    CMostStringItem m_trips;
};

class CNavTripListFunction : public CMostPropertyCtl {
public:
    CNavTripListFunction();
    ~CNavTripListFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_data;
    CMostSource m_byte;
};

class CNavFunctionfb1 : public CMostValueProperty {
public:
    CNavFunctionfb1();
    ~CNavFunctionfb1();
    virtual void p0();

private:
    CMostStringItem m_data;
};

class CNavFunctionfb0 : public CMostPropertyCtl {
public:
    CNavFunctionfb0();
    ~CNavFunctionfb0();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_tag0;
    CHBParaTag m_tag1;
    CMostStringItem m_data0;
    CMostStringItem m_data1;
};

class CNavFunctionfb2 : public CMostValueProperty {
public:
    CNavFunctionfb2();
    ~CNavFunctionfb2();
    virtual void p0();

private:
    CMostSource m_byte0;
    CMostSource m_byte1;
    CMostStringItem m_data;
};

class CNavFunctionfb3 : public CMostValueProperty {
public:
    CNavFunctionfb3();
    ~CNavFunctionfb3();
    virtual void p0();

private:
    CMostStringItem m_data;
    CHBParaTag m_tag;
    CHBParaBool m_flag;
};

class CNavFunctionfb4 : public CMostPropertyCtl {
public:
    CNavFunctionfb4();
    ~CNavFunctionfb4();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_data0;
    CMostStringItem m_data1;
    CHBParaTag m_tag0;
    CHBParaTag m_tag1;
};

class CNavFunctionfb5 : public CMostValueProperty {
public:
    CNavFunctionfb5();
    ~CNavFunctionfb5();
    virtual void p0();

private:
    CMostStringItem m_data;
};

class CNavFunctionfb6 : public CMostPropertyCtl {
public:
    CNavFunctionfb6();
    ~CNavFunctionfb6();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_data0;
    CMostStringItem m_data1;
    CHBParaTag m_tag0;
    CHBParaTag m_tag1;
    CHBParaTag m_tag2;
};

class CNavFunctionfb7 : public CMostPropertyCtl {
public:
    CNavFunctionfb7();
    ~CNavFunctionfb7();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_data0;
    CMostStringItem m_data1;
};

class CNavFunctionf7e : public CMostValueProperty {
public:
    CNavFunctionf7e();
    ~CNavFunctionf7e();
    virtual void p0();

private:
    CMostStringItem m_data;
};

#endif
