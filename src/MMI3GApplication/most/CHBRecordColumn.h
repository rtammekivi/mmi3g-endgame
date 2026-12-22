#ifndef CHBRECORDCOLUMN_H
#define CHBRECORDCOLUMN_H

#include "CHBLogFuncPropArrayOfRecord.h"

class CHBRecordColumn {
public:
    CHBRecordColumn();
    ~CHBRecordColumn();
    CHBParameter *&slot(int index) __asm__("FUN_0805f3e4");
    CHBParameter *const &at(int index) const __asm__("FUN_0807193c");
    void append(CHBParameter *const &parameter) __asm__("FUN_0805f580");
    void remove(int first, int last) __asm__("FUN_080772e0");

    int m_count;
    int m_capacity;
    CHBParameter **m_data;
    CHBParameter *m_default;
};

class CHBNumberColumn : public CHBRecordColumn {
public:
    CHBNumberColumn();
};

class CHBStringColumn : public CHBRecordColumn {
public:
    CHBStringColumn();
};

class CHBFlagColumn : public CHBRecordColumn {
public:
    CHBFlagColumn();
};

class CHBStreamColumn : public CHBRecordColumn {
public:
    CHBStreamColumn();
};

#endif
