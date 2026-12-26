#ifndef CSWDLPROGRESS_HPP
#define CSWDLPROGRESS_HPP

#include "framework/core/base/HBTypes.h"

struct SSwdlProgress
{
    char mPercent;
    Int16 mResult;
};

class CGProgressCtrl
{
private:
    Int32 mData[4];
    char mPercent;
    Int16 mResult;
    Int32 mData1[2];

public:
    CGProgressCtrl(Int32 numSteps);
    virtual ~CGProgressCtrl();
    virtual void processEvent(void* pEvent);
    virtual void onFinished() = 0;
    virtual void onProgress(SSwdlProgress const& progress) = 0;
    Int32 getResult() const;
    Int32 getPercent() const;
};

#endif
