#ifndef CFOLLOWINGTUNERARRAYFUNCTIONS_H
#define CFOLLOWINGTUNERARRAYFUNCTIONS_H

#pragma interface
#include "CHBRecordColumn.h"

class CFollowingDABQualityArray : public CHBLogFuncPropArrayOfRecord {
public:
    CFollowingDABQualityArray();
    virtual ~CFollowingDABQualityArray();
    virtual void reset();
    virtual void createRecords(unsigned char count);

private:
    CHBNumberColumn m_column0;
    CHBNumberColumn m_column1;
    CHBNumberColumn m_column2;
    CHBNumberColumn m_column3;
    CHBNumberColumn m_column4;
};

class CFollowingFMQualityArray : public CHBLogFuncPropArrayOfRecord {
public:
    CFollowingFMQualityArray();
    virtual ~CFollowingFMQualityArray();
    virtual void reset();
    virtual void createRecords(unsigned char count) __asm__("FUN_09210160");

private:
    CHBNumberColumn m_column0;
    CHBNumberColumn m_column1;
};

#endif
