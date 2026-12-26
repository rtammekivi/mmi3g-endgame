#include <errno.h>
#include <stdio.h>
#include <sys/neutrino.h>
#include <time.h>
#include <unistd.h>
#include "framework/core/base/HBError.hpp"
#include "framework/core/oswrapper/HBOperatingSystem.hpp"
#include "framework/core/trace/CHBTraceScope.hpp"

TRACE_SCOPE_DEF(framework_core_oswrapper_HBOperatingSystem_waitForProcesses);

bool setKernelTimer(UInt64 timeout, Int32 flags)
{
    Int32 errCode = TimerTimeout(CLOCK_MONOTONIC, flags, 0, &timeout, 0);
    return errCode != -1;
}

UInt64 HBOperatingSystem::getClockValue(Int32 clockId)
{
    UInt64 result = 0;
    bool const error = ClockTime(clockId, 0, &result) == -1;
    if (result == 0)
    {
        ++result;
    }
    return error ? 0 : result;
}

UInt64 HBOperatingSystem::getMonotonicTime(UInt64* pResult)
{
    UInt64 const v = getClockValue(CLOCK_MONOTONIC);
    Int32 const errorCode = errno;
#line 199
    HB_CHEAP_ASSERT(v != 0);
    errno = errorCode;
    if (pResult != 0)
    {
        *pResult = v;
    }
    return v;
}

HBOSTypes::PID HBOperatingSystem::getCurrentPID()
{
    return getpid();
}

Int32 HBOperatingSystem::vsnprintf(char* buf, Int32 count, char const* format, va_list arg)
{
    Int32 ret = 0;
#line 298
    HB_CHEAP_ASSERT(buf != 0 || count == 0)
    if (count != 0)
    {
        ret = ::vsnprintf(buf, count, format, arg);
        if (count < ret)
        {
            ret = count - 1;
        }
    }
    return ret;
}
