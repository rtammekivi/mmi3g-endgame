#ifndef CNAVSPEECHFUNCTIONS_H
#define CNAVSPEECHFUNCTIONS_H

#pragma interface

#include "CMostNavProperty.h"

class CNavSpeechLanguageFunction : public CMostValueProperty {
public:
    CNavSpeechLanguageFunction();
    ~CNavSpeechLanguageFunction();
    virtual void p0();

private:
    CMostSource m_byte0;
    CMostSource m_byte1;
    CHBParaTag m_tag;
    CMostSource m_byte2;
};

class CNavFunction44a : public CMostValueProperty {
public:
    CNavFunction44a();
    ~CNavFunction44a();
    virtual void p0();

private:
    CMostSource m_byte0;
    CMostSource m_byte1;
    CHBParaTag m_tag;
    CMostStringItem m_data;
};

class CNavSpeechStatusFunction : public CMostValueProperty {
public:
    CNavSpeechStatusFunction();
    ~CNavSpeechStatusFunction();
    virtual void p0();

private:
    CMostSource m_state;
    CMostSource m_active;
};

class CNavSpeechVolumeFunction : public CMostPropertyCtl {
public:
    CNavSpeechVolumeFunction();
    ~CNavSpeechVolumeFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_byte;
};

class CNavFunctiond11 : public CMostValueProperty {
public:
    CNavFunctiond11();
    ~CNavFunctiond11();
    virtual void p0();

private:
    CMostStringItem m_data;
};

class CNavFunctiond12 : public CMostValueProperty {
public:
    CNavFunctiond12();
    ~CNavFunctiond12();
    virtual void p0();

private:
    CMostStringItem m_data;
};

class CNavFunctiond13 : public CMostValueProperty {
public:
    CNavFunctiond13();
    ~CNavFunctiond13();
    virtual void p0();

private:
    CMostStringItem m_data;
};

class CNavSpeechListFunction : public CMostPropertyCtl {
public:
    CNavSpeechListFunction();
    ~CNavSpeechListFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_data;
    CHBParaString m_list;
};

class CNavFunctionf21 : public CMostPropertyCtl {
public:
    CNavFunctionf21();
    ~CNavFunctionf21();
    virtual void p0();
    virtual void c0();

private:
    CHBParaString m_text;
};

class CNavFunctionf22 : public CMostPropertyCtl {
public:
    CNavFunctionf22();
    ~CNavFunctionf22();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_data0;
    CMostStringItem m_data1;
};

class CNavFunctionf23 : public CMostPropertyCtl {
public:
    CNavFunctionf23();
    ~CNavFunctionf23();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_data0;
    CMostStringItem m_data1;
};

class CNavSpeechTestFunction : public CMostPropertyCtl {
public:
    CNavSpeechTestFunction();
    ~CNavSpeechTestFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_tag0;
    CHBParaTag m_tag1;
    CHBParaString m_text;
    CHBParaTag m_resultValue;
};

#endif
