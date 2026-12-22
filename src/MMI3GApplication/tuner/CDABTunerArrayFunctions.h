#ifndef CDABTUNERARRAYFUNCTIONS_H
#define CDABTUNERARRAYFUNCTIONS_H

#pragma interface
#include "CHBRecordColumn.h"

class CDABTunerArrayf12 : public CHBLogFuncPropArrayOfRecord {
public:
    CDABTunerArrayf12();
    virtual ~CDABTunerArrayf12();
    virtual void reset();
    virtual void createRecords(unsigned char count);

private:
    CHBNumberColumn m_column0;
    CHBNumberColumn m_column1;
    CHBNumberColumn m_column2;
    CHBNumberColumn m_column3;
    CHBNumberColumn m_column4;
    CHBNumberColumn m_column5;
    CHBNumberColumn m_column6;
    CHBNumberColumn m_column7;
    CHBNumberColumn m_column8;
    CHBNumberColumn m_column9;
    CHBNumberColumn m_column10;
    CHBNumberColumn m_column11;
};

class CDABTunerArrayf06 : public CHBLogFuncPropArrayOfRecord {
public:
    CDABTunerArrayf06();
    virtual ~CDABTunerArrayf06();
    virtual void reset();
    virtual void createRecords(unsigned char count);

private:
    CHBNumberColumn m_column0;
    CHBNumberColumn m_column1;
    CHBNumberColumn m_column2;
    CHBNumberColumn m_column3;
    CHBNumberColumn m_column4;
    CHBNumberColumn m_column5;
    CHBNumberColumn m_column6;
};

#endif
