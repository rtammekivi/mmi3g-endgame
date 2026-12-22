#ifndef CNAVSPEECHFUNCTIONS_H
#define CNAVSPEECHFUNCTIONS_H

#pragma interface

#include "CMostNavProperty.h"

class CNavSpeechLanguageFunction : public CMostValueProperty {
public:
    CNavSpeechLanguageFunction();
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
    virtual void p0();

private:
    CMostSource m_state;
    CMostSource m_active;
};

class CNavSpeechVolumeFunction : public CMostPropertyCtl {
public:
    CNavSpeechVolumeFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_byte;
};

class CNavFunctiond11 : public CMostValueProperty {
public:
    CNavFunctiond11();
    virtual void p0();

private:
    CMostStringItem m_data;
};

class CNavFunctiond12 : public CMostValueProperty {
public:
    CNavFunctiond12();
    virtual void p0();

private:
    CMostStringItem m_data;
};

class CNavFunctiond13 : public CMostValueProperty {
public:
    CNavFunctiond13();
    virtual void p0();

private:
    CMostStringItem m_data;
};

class CNavSpeechListFunction : public CMostPropertyCtl {
public:
    CNavSpeechListFunction();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_data;
    CHBParaString m_list;
};

class CNavFunctionf21 : public CMostPropertyCtl {
public:
    CNavFunctionf21();
    virtual void p0();
    virtual void c0();

private:
    CHBParaString m_text;
};

class CNavFunctionf22 : public CMostPropertyCtl {
public:
    CNavFunctionf22();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_data0;
    CMostStringItem m_data1;
};

class CNavFunctionf23 : public CMostPropertyCtl {
public:
    CNavFunctionf23();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_data0;
    CMostStringItem m_data1;
};

class CNavSpeechTestFunction : public CMostPropertyCtl {
public:
    CNavSpeechTestFunction();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_tag0;
    CHBParaTag m_tag1;
    CHBParaString m_text;
    CHBParaTag m_resultValue;
};

#endif
