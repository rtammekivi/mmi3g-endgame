#include <errno.h>
#include <sys/neutrino.h>
#include <sys/trace.h>
#include "framework/core/oswrapper/HBKernelTrace.hpp"
#include "framework/core/oswrapper/private/CHBOSUtility.hpp"

bool HBKernelTrace::addStringUserEvent(tEventCodeOffset code, char const* pString)
{
    bool ret = false;
    if (pString != 0)
    {
        ret = TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, code, pString) != -1 || CHBOSUtility::lastError() == ENOTSUP;
    }
    return ret;
}
