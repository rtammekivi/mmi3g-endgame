#ifndef CMOSTVALUEPROPERTY_H
#define CMOSTVALUEPROPERTY_H

#pragma interface

#include "CHBString.h"
#include "CMostPropertyCtl.h"

extern const CMostRange tagRange __asm__("d_09a6b9f8");
extern const CMostRange shortRange __asm__("d_09a6b9e8");

class CHBParaTag : public CMostItem {
public:
    CHBParaTag(int value, const CMostRange &range);
    ~CHBParaTag();
};

class CMostShortItem : public CMostItem {
public:
    CMostShortItem(int value, const CMostRange &range);
    ~CMostShortItem();
};

class CHBParaBool {
public:
    CHBParaBool(int value);
    ~CHBParaBool();

private:
    int m_0[5];
};

class CMostBitItem {
public:
    CMostBitItem(int size, int value);
    ~CMostBitItem();

private:
    int m_0[14];
};

extern const CMostRange ulongRange __asm__("d_09a6b9d8");

class CMostLongItem : public CMostItem {
public:
    CMostLongItem(int value, const CMostRange &range);
    ~CMostLongItem();
};

class CMostULongItem : public CMostItem {
public:
    CMostULongItem(int value, const CMostRange &range);
    ~CMostULongItem();
};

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
