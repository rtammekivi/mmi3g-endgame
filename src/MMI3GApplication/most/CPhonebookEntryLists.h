#ifndef CPHONEBOOKENTRYLISTS_H
#define CPHONEBOOKENTRYLISTS_H

#pragma interface

#include "CHBFunctionPropDynamicArrayOfRecord.h"

class CPhonebookEntryList400 : public CHBFunctionPropDynamicArrayOfRecord {
public:
    CPhonebookEntryList400();
    virtual ~CPhonebookEntryList400();
    virtual CHBParameterArray createParameters(unsigned short tag);
};

class CPhonebookEntryList410 : public CHBFunctionPropDynamicArrayOfRecord {
public:
    CPhonebookEntryList410();
    virtual ~CPhonebookEntryList410();
    virtual CHBParameterArray createParameters(unsigned short tag);
};

class CPhonebookEntryList420 : public CHBFunctionPropDynamicArrayOfRecord {
public:
    CPhonebookEntryList420();
    virtual ~CPhonebookEntryList420();
    virtual CHBParameterArray createParameters(unsigned short tag);
};

class CPhonebookEntryList430 : public CHBFunctionPropDynamicArrayOfRecord {
public:
    CPhonebookEntryList430();
    virtual ~CPhonebookEntryList430();
    virtual CHBParameterArray createParameters(unsigned short tag);
};

class CPhonebookEntryList500 : public CHBFunctionPropDynamicArrayOfRecord {
public:
    CPhonebookEntryList500();
    virtual ~CPhonebookEntryList500();
    virtual CHBParameterArray createParameters(unsigned short tag);
};

class CPhonebookEntryList600 : public CHBFunctionPropDynamicArrayOfRecord {
public:
    CPhonebookEntryList600();
    virtual ~CPhonebookEntryList600();
    virtual CHBParameterArray createParameters(unsigned short tag);
};

class CPhonebookEntryList700 : public CHBFunctionPropDynamicArrayOfRecord {
public:
    CPhonebookEntryList700();
    virtual ~CPhonebookEntryList700();
    virtual CHBParameterArray createParameters(unsigned short tag);

    int setEntry(unsigned long long requestId, int index, unsigned short entry);
    int setCategory(unsigned long long requestId, int index, unsigned char category);
};

#endif
