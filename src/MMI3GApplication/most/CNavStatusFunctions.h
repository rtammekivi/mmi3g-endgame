#ifndef CNAVSTATUSFUNCTIONS_H
#define CNAVSTATUSFUNCTIONS_H

#pragma interface

#include "CMostNavProperty.h"

class CNavVersionFunction : public CMostValueProperty {
public:
    CNavVersionFunction();
    ~CNavVersionFunction();
    virtual void p0();

private:
    CMostStringItem m_hardware;
    CMostStringItem m_data;
};

class CNavFunctiond3f : public CMostPropertyCtl {
public:
    CNavFunctiond3f();
    ~CNavFunctiond3f();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_tag0;
    CHBParaString m_text0;
    CHBParaString m_text1;
    CHBParaTag m_tag1;
};

class CNavFunctionc3c : public CMostValueProperty {
public:
    CNavFunctionc3c();
    ~CNavFunctionc3c();
    virtual void p0();

private:
    CMostLongItem m_long;
};

class CNavFunctionf01 : public CMostValueProperty {
public:
    CNavFunctionf01();
    ~CNavFunctionf01();
    virtual void p0();

private:
    CMostSource m_byte;
    CMostStringItem m_data;
};

class CNavDiagnosisFunction : public CMostPropertyCtl {
public:
    CNavDiagnosisFunction();
    ~CNavDiagnosisFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostShortItem m_short;
    CHBParaString m_text;
};

class CNavFunctionfce : public CMostValueProperty {
public:
    CNavFunctionfce();
    ~CNavFunctionfce();
    virtual void p0();

private:
    CMostShortItem m_short;
    CHBParaString m_text;
};

class CNavFunctionf80 : public CMostValueProperty {
public:
    CNavFunctionf80();
    ~CNavFunctionf80();
    virtual void p0();

private:
    CHBParaTag m_tag;
    CHBParaBool m_flag;
    CMostSource m_byte;
};

class CNavDatabaseUpdateFunction : public CMostPropertyCtl {
public:
    CNavDatabaseUpdateFunction();
    ~CNavDatabaseUpdateFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaString m_text;
    CMostStringItem m_progress;
};

class CNavDatabaseActivationFunction : public CMostPropertyCtl {
public:
    CNavDatabaseActivationFunction();
    ~CNavDatabaseActivationFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_tag0;
    CHBParaTag m_tag1;
    CHBParaString m_text;
    CHBParaTag m_state;
};

class CNavFunctionc00 : public CMostPropertyCtl {
public:
    CNavFunctionc00();
    ~CNavFunctionc00();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_tag0;
    CHBParaTag m_tag1;
};

class CNavFunctionc01 : public CMostPropertyCtl {
public:
    CNavFunctionc01();
    ~CNavFunctionc01();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_tag0;
    CHBParaTag m_tag1;
};

#endif
