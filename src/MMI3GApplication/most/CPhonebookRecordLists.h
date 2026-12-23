#ifndef CPHONEBOOKRECORDLISTS_H
#define CPHONEBOOKRECORDLISTS_H

#pragma interface

#include "CHBFunctionRecordArray.h"
#include "CHBRecordColumn.h"
#include "CHBString.h"

class CPhonebookRecordList204 : public CHBFunctionPropArrayOfRecord {
public:
    CPhonebookRecordList204();
    virtual ~CPhonebookRecordList204();
    virtual void reset();
    virtual void createRecords(unsigned char count);

    int setStorage(int index, int value);

private:
    CHBNumberColumn m_storage;
    CHBStringColumn m_names;
    CHBNumberColumn m_ids;
    CHBNumberColumn m_access;
    CHBFlagColumn m_available;
    CHBNumberColumn m_groups;
};

class CPhonebookRecordList205 : public CHBFunctionPropArrayOfRecord {
public:
    CPhonebookRecordList205();
    virtual ~CPhonebookRecordList205();
    virtual void reset();
    virtual void createRecords(unsigned char count);

    int setId(int index, int value);

private:
    CHBNumberColumn m_ids;
    CHBNumberColumn m_totals;
    CHBNumberColumn m_used;
};

#endif
