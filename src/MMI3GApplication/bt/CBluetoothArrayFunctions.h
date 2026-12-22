#ifndef CBLUETOOTHARRAYFUNCTIONS_H
#define CBLUETOOTHARRAYFUNCTIONS_H

#pragma interface
#include "CHBRecordColumn.h"

class CBluetoothArrayc11 : public CHBLogFuncPropArrayOfRecord {
public:
    CBluetoothArrayc11();
    virtual ~CBluetoothArrayc11();
    virtual void reset();
    virtual void createRecords(unsigned char count);

private:
    CHBNumberColumn m_column0;
    CHBStreamColumn m_column1;
    CHBNumberColumn m_column2;
    CHBNumberColumn m_column3;
};

class CBluetoothArray440 : public CHBLogFuncPropArrayOfRecord {
public:
    CBluetoothArray440();
    virtual ~CBluetoothArray440();
    virtual void reset();
    virtual void createRecords(unsigned char count);

private:
    CHBNumberColumn m_column0;
    CHBNumberColumn m_column1;
    CHBNumberColumn m_column2;
    CHBStreamColumn m_column3;
    CHBNumberColumn m_column4;
    CHBNumberColumn m_column5;
};

class CBluetoothArray220 : public CHBLogFuncPropArrayOfRecord {
public:
    CBluetoothArray220();
    virtual ~CBluetoothArray220();
    virtual void reset();
    virtual void createRecords(unsigned char count);

private:
    CHBStringColumn m_column0;
    CHBStreamColumn m_column1;
    CHBStreamColumn m_column2;
    CHBNumberColumn m_column3;
    CHBNumberColumn m_column4;
};

#endif
