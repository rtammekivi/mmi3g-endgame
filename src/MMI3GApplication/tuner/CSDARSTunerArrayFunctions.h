#ifndef CSDARSTUNERARRAYFUNCTIONS_H
#define CSDARSTUNERARRAYFUNCTIONS_H

#pragma interface
#include "CHBRecordColumn.h"

class CSDARSTunerArrayf11 : public CHBLogFuncPropArrayOfRecord {
public:
    CSDARSTunerArrayf11();
    virtual ~CSDARSTunerArrayf11();
    virtual void reset();
    virtual void createRecords(unsigned char count);

private:
    CHBNumberColumn m_column0;
    CHBNumberColumn m_column1;
    CHBStringColumn m_column2;
    CHBStringColumn m_column3;
    CHBNumberColumn m_column4;
    CHBNumberColumn m_column5;
};

class CSDARSTunerArray414 : public CHBLogFuncPropArrayOfRecord {
public:
    CSDARSTunerArray414();
    virtual ~CSDARSTunerArray414();
    virtual void reset();
    virtual void createRecords(unsigned char count);

private:
    CHBNumberColumn m_column0;
    CHBStringColumn m_column1;
    CHBStringColumn m_column2;
};

#endif
