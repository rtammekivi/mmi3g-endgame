#ifndef HBSTARTUPOPTIONS_HPP
#define HBSTARTUPOPTIONS_HPP

#include "framework/core/base/HBTypes.h"

namespace HBStartupOptions
{
enum MemoryTraceLevel
{
    NoMemTrace = 0,
    CountBytes = 1,
    BoundsCheck = 2,
    FillFreeBlocks = 4,
    CyclicBoundsCheck = 8,
    Default = CountBytes
};

enum DSITraceLevel
{
    NoDSITrace = 0,
    DSICommunicationTracing = 1,
    DSIDataTransferTracing = 2,
    DSIDataPayLoadTracing = 4,
    DSITraceDefault = NoDSITrace
};

bool isBreakEnabled();
UInt32 getCyclicBoundCheckDelay();
UInt32 getCyclicBoundCheckPriority();
MemoryTraceLevel getMemoryTraceLevel();
DSITraceLevel getDSITraceLevel();
}

#endif
