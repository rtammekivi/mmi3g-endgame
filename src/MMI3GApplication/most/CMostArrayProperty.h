#ifndef CMOSTARRAYPROPERTY_H
#define CMOSTARRAYPROPERTY_H

#pragma interface

#include "CHBString.h"

void *operator new(unsigned size) __asm__("FUN_0807e738");

struct SMostByteRange;
struct SMostWordRange;

class CMostField {
public:
    CMostField();
    int m_0[4];
};

class CMostFlagField : public CMostField {
public:
    CMostFlagField(int value);
    int m_10;
};

class CMostByteField : public CMostField {
public:
    CMostByteField(unsigned value, const SMostByteRange &range);
    int m_10[2];
};

class CMostWordField : public CMostField {
public:
    CMostWordField(unsigned value, const SMostWordRange &range);
    int m_10[2];
};

class CMostStringField : public CMostField {
public:
    CMostStringField(const CHBString &value, int maxLength, int a, int b, int c, int d);
    int m_10[8];
};

class CMostFieldVector {
public:
    void push(CMostField *const &field) __asm__("FUN_0805f580");
    CMostField *&operator[](int index) __asm__("FUN_0807193c");
    int m_0[4];
};

class CMostFlagVector : public CMostFieldVector {
public:
    CMostFlagVector();
};

class CMostNumberVector : public CMostFieldVector {
public:
    CMostNumberVector();
};

class CMostStringVector : public CMostFieldVector {
public:
    CMostStringVector();
};

class CMostFieldList {
public:
    void reserve(int count) __asm__("FUN_0809e120");
    void add(CMostField *field) __asm__("FUN_0809e178");
    int m_0[10];
};

class CMostIndexRange {
public:
    void set(int count, int first) __asm__("FUN_0809b69c");
    int m_0[3];
};

class CMostDevice;
class CMostConnection;
CMostDevice *getMostDevice() __asm__("FUN_08c59114");
CMostConnection *getMostConnection(CMostDevice *device) __asm__("FUN_08c594e0");

class CMostArrayProperty {
public:
    enum { MAX_ROWS, COLUMNS };

    CMostArrayProperty(CMostConnection *connection);
    virtual ~CMostArrayProperty();
    virtual void v2();
    virtual void resize(unsigned rows);

    int m_4[3];
    int m_10;
    int m_14;
    unsigned short m_functionId;
    int m_opTypes;
    int m_20[50];
    int m_e8;
    CMostFieldList m_setFields;
    int m_114[5];
    CMostFieldList m_changeFields;
    CMostFieldList m_fields;
    CMostIndexRange m_fieldRange;
    CMostIndexRange m_indexRange;
    CMostIndexRange m_190;
    CMostIndexRange m_19c;
    unsigned char m_size[2];
    unsigned char m_rows;
    int m_1ac;
    int m_1b0[2];
};

#endif
