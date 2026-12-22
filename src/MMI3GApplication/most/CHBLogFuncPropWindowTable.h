#ifndef CHBLOGFUNCPROPWINDOWTABLE_H
#define CHBLOGFUNCPROPWINDOWTABLE_H

#pragma interface
#include "CHBLogFuncPropArrayOfRecord.h"

class CHBParameterColumn {
public:
    CHBParameterColumn();
    ~CHBParameterColumn();
    CHBParameter *&at(int index) __asm__("FUN_0805f3e4");
    void remove(int first, int last) __asm__("FUN_080772e0");
    void append(CHBParameter *const &parameter) __asm__("FUN_0805f580");

    int m_0[4];
};

class CHBLogFuncPropWindowTable : public CHBLogFuncPropArrayOfRecord {
public:
    CHBLogFuncPropWindowTable();
    virtual ~CHBLogFuncPropWindowTable();
    virtual void reset();

    CHBParameterColumn m_first;
    CHBParameterColumn m_second;
    CHBParameterColumn m_third;
};

#endif
