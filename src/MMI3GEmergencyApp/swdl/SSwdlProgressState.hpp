#ifndef SSWDLPROGRESSSTATE_HPP
#define SSWDLPROGRESSSTATE_HPP

#include "framework/core/tscontainers/CHBString.hpp"

struct SSwdlProgressState
{
    UInt8 mPercent;
    UInt8 mTotalPercent;
    UInt16 mError;
    CHBString mName;
    UInt16 mProcess;
    UInt16 mNumProcesses;
    UInt16 mLastError;

    SSwdlProgressState();
};

#endif
