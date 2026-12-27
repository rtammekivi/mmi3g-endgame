#ifndef CGSWDLPROGRESSBASE_HPP
#define CGSWDLPROGRESSBASE_HPP

#include "framework/core/base/HBTypes.h"

class CGSwdlProgressBase
{
private:
    UInt32 mTotalSteps;
    UInt32 mStep;

protected:
    char mPercent;

private:
    UInt32 mPart;
    UInt32 mTotalParts;
    Int16 mDevice;

public:
    CGSwdlProgressBase(Int16 device, UInt32 totalSteps, UInt32 totalParts);
    virtual ~CGSwdlProgressBase();
    void finish(Int32 result, Int32 code);
};

#endif
