#ifndef CMOSTFIELD_H
#define CMOSTFIELD_H

#pragma interface

#include "CHBString.h"

void *operator new(unsigned size) __asm__("FUN_0807e738");

struct SMostByteRange;
struct SMostWordRange;
struct SMostLongRange;
struct SMostSignedByteRange;
struct SMostSignedWordRange;
struct SMostSignedLongRange;

class CMostField {
public:
    CMostField();
    virtual ~CMostField();
    void initialize() __asm__("FUN_0809e5c4");
    int m_4[3];
};

class CMostFlagField : public CMostField {
public:
    CMostFlagField(int value);
    virtual ~CMostFlagField();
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

class CMostLongField : public CMostField {
public:
    CMostLongField(unsigned value, const SMostLongRange &range);
    int m_10[2];
};

class CMostSignedByteField : public CMostField {
public:
    CMostSignedByteField(int value, const SMostSignedByteRange &range);
    int m_10[2];
};

class CMostSignedWordField : public CMostField {
public:
    CMostSignedWordField(int value, const SMostSignedWordRange &range);
    int m_10[2];
};

class CMostSignedLongField : public CMostField {
public:
    CMostSignedLongField(int value, const SMostSignedLongRange &range);
    int m_10[2];
};

class CMostNumberField : public CMostField {
public:
    virtual ~CMostNumberField();
    int m_10[2];
};

class CMostStreamField : public CMostField {
public:
    CMostStreamField(int maxLength);
    virtual ~CMostStreamField();
    int m_10[13];
};

class CMostStringField : public CMostField {
public:
    CMostStringField(const CHBString &value, int maxLength, int a, int b, int c, int d);
    int m_10[8];
};

class CMostFieldVector {
public:
    ~CMostFieldVector();
    void push(CMostField *const &field) __asm__("FUN_0805f580");
    CMostField *&operator[](int index) __asm__("FUN_0807193c");
    CMostField *&at(int index) __asm__("FUN_0805f3e4");
    void remove(int first, int last) __asm__("FUN_080772e0");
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
    int isMarked(int index) const __asm__("FUN_0809b520");
    void mark(int index) __asm__("FUN_0809b566");
    int m_0[3];
};

class CMostDevice;
class CMostConnection;
CMostDevice *getMostDevice() __asm__("FUN_08c59114");
CMostConnection *getMostConnection(CMostDevice *device) __asm__("FUN_08c594e0");
void releaseMostConnection(CMostDevice *device, int handle) __asm__("FUN_08c59a58");

#endif
