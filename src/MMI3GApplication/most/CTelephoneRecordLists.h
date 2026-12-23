#ifndef CTELEPHONERECORDLISTS_H
#define CTELEPHONERECORDLISTS_H

#pragma interface

#include "CHBFunctionRecordArray.h"
#include "CHBRecordColumn.h"
#include "CHBString.h"

class CTelephoneRecordList253 : public CHBFunctionPropArrayOfRecord {
public:
    CTelephoneRecordList253();
    virtual ~CTelephoneRecordList253();
    virtual void reset();
    virtual void createRecords(unsigned char count);

    int setState(int index, int value);

private:
    CHBNumberColumn m_states;
    CHBNumberColumn m_modes;
};

class CTelephoneRecordList25a : public CHBFunctionPropArrayOfRecord {
public:
    CTelephoneRecordList25a();
    virtual ~CTelephoneRecordList25a();
    virtual void reset();
    virtual void createRecords(unsigned char count);

    int setNumber(int index, const CHBString &value);

private:
    CHBStringColumn m_numbers;
    CHBStringColumn m_names;
};

class CTelephoneRecordList421 : public CHBFunctionPropArrayOfRecord {
public:
    CTelephoneRecordList421();
    virtual ~CTelephoneRecordList421();
    virtual void reset();
    virtual void createRecords(unsigned char count);

    int setAvailability(int index, int value);

private:
    CHBNumberColumn m_availability;
    CHBStringColumn m_codes;
    CHBStringColumn m_names;
    CHBNumberColumn m_technology;
};

class CTelephoneRecordList425 : public CHBFunctionPropArrayOfRecord {
public:
    CTelephoneRecordList425();
    virtual ~CTelephoneRecordList425();
    virtual void reset();
    virtual void createRecords(unsigned char count);

private:
    CHBFlagColumn m_column0;
    CHBNumberColumn m_column1;
};

class CTelephoneRecordList500 : public CHBFunctionPropArrayOfRecord {
public:
    CTelephoneRecordList500();
    virtual ~CTelephoneRecordList500();
    virtual void reset();
    virtual void createRecords(unsigned char count);

    int setIndex(int index, int value);

private:
    CHBNumberColumn m_indexes;
    CHBNumberColumn m_statuses;
    CHBStringColumn m_addresses;
    CHBStringColumn m_dates;
    CHBStringColumn m_texts;
};

class CTelephoneRecordList505 : public CHBFunctionPropArrayOfRecord {
public:
    CTelephoneRecordList505();
    virtual ~CTelephoneRecordList505();
    virtual void reset();
    virtual void createRecords(unsigned char count);

private:
    CHBNumberColumn m_column0;
    CHBNumberColumn m_column1;
};

class CTelephoneRecordList512 : public CHBFunctionPropArrayOfRecord {
public:
    CTelephoneRecordList512();
    virtual ~CTelephoneRecordList512();
    virtual void reset();
    virtual void createRecords(unsigned char count);

private:
    CHBNumberColumn m_column0;
    CHBNumberColumn m_column1;
    CHBNumberColumn m_column2;
    CHBNumberColumn m_column3;
};

class CTelephoneRecordList513 : public CHBFunctionPropArrayOfRecord {
public:
    CTelephoneRecordList513();
    virtual ~CTelephoneRecordList513();
    virtual void reset();
    virtual void createRecords(unsigned char count);

    int setKind(int index, int value);

private:
    CHBNumberColumn m_kinds;
    CHBNumberColumn m_used;
    CHBNumberColumn m_totals;
};

class CTelephoneRecordList520 : public CHBFunctionPropArrayOfRecord {
public:
    CTelephoneRecordList520();
    virtual ~CTelephoneRecordList520();
    virtual void reset();
    virtual void createRecords(unsigned char count);

private:
    CHBNumberColumn m_column0;
    CHBNumberColumn m_column1;
    CHBStringColumn m_column2;
    CHBStringColumn m_column3;
};

class CTelephoneRecordList550 : public CHBFunctionPropArrayOfRecord {
public:
    CTelephoneRecordList550();
    virtual ~CTelephoneRecordList550();
    virtual void reset();
    virtual void createRecords(unsigned char count);

private:
    CHBFlagColumn m_column0;
    CHBStringColumn m_column1;
    CHBNumberColumn m_column2;
};

class CTelephoneRecordListc5d : public CHBFunctionPropArrayOfRecord {
public:
    CTelephoneRecordListc5d();
    virtual ~CTelephoneRecordListc5d();
    virtual void reset();
    virtual void createRecords(unsigned char count);

private:
    CHBNumberColumn m_column0;
    CHBNumberColumn m_column1;
    CHBNumberColumn m_column2;
};

#endif
