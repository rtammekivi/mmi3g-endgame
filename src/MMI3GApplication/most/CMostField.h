#ifndef CMOSTFIELD_H
#define CMOSTFIELD_H

#pragma interface

#include "CHBString.h"

void *operator new(unsigned size) __asm__("FUN_0807e738");

struct SMostByteRange;
struct SMostWordRange;
struct SMostLongRange;

class CMostField {
public:
    CMostField();
    void initialize() __asm__("FUN_0809e5c4");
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
    ~CMostByteField();
    int m_10[2];
};

class CMostWordField : public CMostField {
public:
    CMostWordField(unsigned value, const SMostWordRange &range);
    int m_10[2];
};

class CMostLongField : public CMostField {
public:
    CMostLongField(unsigned value, const SMostLongRange &range);
    int m_10[2];
};

class CMostTextField : public CMostField {
public:
    CMostTextField(int capacity);
    ~CMostTextField();
    int m_10[13];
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

class CMostConnection;
class CHBLogFuncConfig;

class CMostDevice {
public:
    void release(CHBLogFuncConfig *config) __asm__("FUN_08c59a58");
};

CMostDevice *getMostDevice() __asm__("FUN_08c59114");
CMostConnection *getMostConnection(CMostDevice *device) __asm__("FUN_08c594e0");

#endif
