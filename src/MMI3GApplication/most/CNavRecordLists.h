#ifndef CNAVRECORDLISTS_H
#define CNAVRECORDLISTS_H

#pragma interface

#include "CHBFunctionRecordArray.h"
#include "CHBRecordColumn.h"

class CNavRecordList473 : public CHBFunctionPropArrayOfRecord {
public:
    CNavRecordList473();
    virtual ~CNavRecordList473();
    virtual void reset();
    virtual void createRecords(unsigned char count);

    int setActive(int index, int isActive);

private:
    CHBFlagColumn m_active;
    CHBNumberColumn m_routeHandles;
    CHBNumberColumn m_states;
};

class CNavRecordList264 : public CHBFunctionPropArrayOfRecord {
public:
    CNavRecordList264();
    virtual ~CNavRecordList264();
    virtual void reset();
    virtual void createRecords(unsigned char count);

    int setActive(int index, int isActive);

private:
    CHBFlagColumn m_active;
    CHBNumberColumn m_routeHandles;
    CHBNumberColumn m_values;
};

#endif
