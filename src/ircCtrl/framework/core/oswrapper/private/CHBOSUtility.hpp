#ifndef CHBOSUTILITY_HPP
#define CHBOSUTILITY_HPP

#include <time.h>
#include "framework/core/base/HBTypes.h"

class CHBOSUtility
{
public:
    typedef int ErrorCode;

    static timespec const* translateToOSTimeout(Int32 timeout, timespec& result);
    static ErrorCode const lastError();
};

#endif
