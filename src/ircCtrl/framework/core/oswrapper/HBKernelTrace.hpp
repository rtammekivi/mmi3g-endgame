#ifndef HBKERNELTRACE_HPP
#define HBKERNELTRACE_HPP

#include "framework/core/base/HBTypes.h"

typedef int tEventCode;
typedef UInt16 tEventCodeOffset;
typedef int tEventData;

namespace HBKernelTrace
{
extern tEventCode const MOCCA_BASE_EVENT_CODE;
extern bool USE_KERNEL_EVENTS;

bool addStringUserEvent(tEventCodeOffset code, char const* pString);
}

#endif
