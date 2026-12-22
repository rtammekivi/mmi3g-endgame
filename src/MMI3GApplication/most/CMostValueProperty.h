#ifndef CMOSTVALUEPROPERTY_H
#define CMOSTVALUEPROPERTY_H

#pragma interface

#include "CHBString.h"
#include "CMostPropertyCtl.h"

class CHBParaString {
public:
    CHBParaString(const CHBString &value, unsigned maxLength, int truncate, CHBString (*decode)(const char *, int),
        int (*encode)(const CHBString &, char *, int, char), char replacement);
    ~CHBParaString();

private:
    int m_0[12];
};

class CMostValueProperty : public CMostPropertyBase {
public:
    CMostValueProperty();
    ~CMostValueProperty();
    virtual void p0();

protected:
    CMostItemList m_status;
    int m_a0[5];
    CMostErrorData m_error;
    int m_c0;
    int m_c4;
    int m_c8;
    int m_cc;
    int m_d0[6];
    CMostItemList m_get;
    CMostItemList m_setGet;
    CMostItemList m_set;
    int m_124[10];
};

class CMostTextProperty : public CMostPropertyBase {
public:
    CMostTextProperty();
    ~CMostTextProperty();
    virtual void p0();

protected:
    CMostItemList m_status;
    int m_a0[5];
    CMostErrorData m_error;
    int m_c0;
    int m_c4;
    int m_c8;
    int m_cc;
    int m_d0[8];
    CHBParaString *m_parameter;
    int m_f4[2];
};

#endif
