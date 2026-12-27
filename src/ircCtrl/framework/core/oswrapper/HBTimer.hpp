#ifndef HBTIMER_HPP
#define HBTIMER_HPP

#include "framework/core/oswrapper/HBOSTypes.hpp"

namespace HBTimer
{
struct SHBTimerServer;

struct SHBTimerServerInfo
{
    HBOSTypes::TID threadID;
    UInt64 cpuTime;
};
}

#endif
