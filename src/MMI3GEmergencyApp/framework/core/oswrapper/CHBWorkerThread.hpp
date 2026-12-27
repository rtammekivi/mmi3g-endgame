#ifndef CHBWORKERTHREAD_HPP
#define CHBWORKERTHREAD_HPP

#include "framework/core/base/HBTypes.h"

class CHBWorkerThread
{
private:
    Int32 mData[10];

public:
    CHBWorkerThread();
    virtual ~CHBWorkerThread();
    virtual bool initialize();
    virtual void terminate();
    virtual void trigger();
    virtual Int32 execute() = 0;
};

#endif
