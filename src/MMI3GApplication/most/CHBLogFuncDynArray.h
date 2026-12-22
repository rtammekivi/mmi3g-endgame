#ifndef CHBLOGFUNCDYNARRAY_H
#define CHBLOGFUNCDYNARRAY_H

#pragma interface
#include "CHBLogFuncBase.h"

class CHBLogFuncMethod : public CHBLogFuncBase {
public:
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
};

class CHBLogFuncDynArrayIns : public CHBLogFuncMethod {
public:
    virtual int start(CHBLogFuncBase *array, unsigned short functionId, unsigned short tag, int count,
        CHBMessageStream *records);
};

class CHBLogFuncDynArrayDel : public CHBLogFuncMethod {
public:
    virtual int start(CHBLogFuncBase *array, unsigned short functionId, unsigned short tag, int count);
};

#endif
