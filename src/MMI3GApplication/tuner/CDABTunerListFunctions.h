#ifndef CDABTUNERLISTFUNCTIONS_H
#define CDABTUNERLISTFUNCTIONS_H

#pragma interface
#include "CHBLogFuncPropDynamicArrayOfRecord.h"

class CDABTunerList210 : public CHBLogFuncPropDynamicArrayOfRecord {
public:
    CDABTunerList210();
    virtual ~CDABTunerList210();
    virtual CHBParameterArray createParameters(unsigned short tag);
};

class CDABTunerList213 : public CHBLogFuncPropDynamicArrayOfRecord {
public:
    CDABTunerList213();
    virtual ~CDABTunerList213();
    virtual CHBParameterArray createParameters(unsigned short tag);
};

class CDABTunerList402 : public CHBLogFuncPropDynamicArrayOfRecord {
public:
    CDABTunerList402();
    virtual ~CDABTunerList402();
    virtual CHBParameterArray createParameters(unsigned short tag);
};

class CDABTunerList500 : public CHBLogFuncPropDynamicArrayOfRecord {
public:
    CDABTunerList500();
    virtual ~CDABTunerList500();
    virtual CHBParameterArray createParameters(unsigned short tag);
};

class CDABTunerList510 : public CHBLogFuncPropDynamicArrayOfRecord {
public:
    CDABTunerList510();
    virtual ~CDABTunerList510();
    virtual CHBParameterArray createParameters(unsigned short tag);
};

class CDABTunerList520 : public CHBLogFuncPropDynamicArrayOfRecord {
public:
    CDABTunerList520();
    virtual ~CDABTunerList520();
    virtual CHBParameterArray createParameters(unsigned short tag);
};

class CDABTunerListf03 : public CHBLogFuncPropDynamicArrayOfRecord {
public:
    CDABTunerListf03();
    virtual ~CDABTunerListf03();
    virtual CHBParameterArray createParameters(unsigned short tag);
};

class CDABTunerListf04 : public CHBLogFuncPropDynamicArrayOfRecord {
public:
    CDABTunerListf04();
    virtual ~CDABTunerListf04();
    virtual CHBParameterArray createParameters(unsigned short tag);
};

class CDABTunerListf05 : public CHBLogFuncPropDynamicArrayOfRecord {
public:
    CDABTunerListf05();
    virtual ~CDABTunerListf05();
    virtual CHBParameterArray createParameters(unsigned short tag);
};

class CDABTunerListf0b : public CHBLogFuncPropDynamicArrayOfRecord {
public:
    CDABTunerListf0b();
    virtual ~CDABTunerListf0b();
    virtual CHBParameterArray createParameters(unsigned short tag);
};

class CDABTunerListf13 : public CHBLogFuncPropDynamicArrayOfRecord {
public:
    CDABTunerListf13();
    virtual ~CDABTunerListf13();
    virtual CHBParameterArray createParameters(unsigned short tag);
};

#endif
