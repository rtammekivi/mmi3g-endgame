#ifndef CHBLOGFUNCDYNARRAY_H
#define CHBLOGFUNCDYNARRAY_H

#pragma interface
#include "CHBLogFuncMethod.h"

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
