#ifndef HBOPERATINGSYSTEM_HPP
#define HBOPERATINGSYSTEM_HPP

#include <stdarg.h>
#include "framework/core/base/HBTypes.h"
#include "framework/core/containers/THBVector.hpp"
#include "framework/core/oswrapper/HBOSTypes.hpp"

namespace HBOperatingSystem
{
UInt64 getClockValue(Int32 clockId);
UInt64 getMonotonicTime(UInt64* pResult = 0);
HBOSTypes::PID getCurrentPID();
Int32 waitForProcesses(THBVector<Int32>& processes);
Int32 vsnprintf(char* buf, Int32 count, char const* format, va_list arg);
}

#endif
