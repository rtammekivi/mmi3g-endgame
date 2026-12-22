#ifndef CTIMTUNERARRAYFUNCTIONS_H
#define CTIMTUNERARRAYFUNCTIONS_H

#pragma interface
#include "CHBRecordColumn.h"

class CTIMTunerArray402 : public CHBLogFuncPropArrayOfRecord {
public:
    CTIMTunerArray402();
    virtual ~CTIMTunerArray402();
    virtual void reset();
    virtual void createRecords(unsigned char count);

private:
    CHBNumberColumn m_column0;
    CHBNumberColumn m_column1;
};

class CTIMTunerArray400 : public CHBLogFuncPropArrayOfRecord {
public:
    CTIMTunerArray400();
    virtual ~CTIMTunerArray400();
    virtual void reset();
    virtual void createRecords(unsigned char count);

private:
    CHBNumberColumn m_column0;
    CHBNumberColumn m_column1;
    CHBNumberColumn m_column2;
};

class CTIMTunerArray201 : public CHBLogFuncPropArrayOfRecord {
public:
    CTIMTunerArray201();
    virtual ~CTIMTunerArray201();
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
    CHBStringColumn m_column8;
};

#endif
