#ifndef HBERROR_HPP
#define HBERROR_HPP

#include "framework/core/base/HBTypes.h"

extern "C" void doAssert(UInt32 lineNr, char const* fileName, char const* pMsg);
extern "C" void doFatalError(UInt32 lineNr, char const* fileName, char const* pMsg);
extern "C" void doCheapAssert(UInt32 lineNr, char const* fileName);
extern "C" void doCheapFatalError(UInt32 lineNr, char const* fileName);

namespace HBError
{
void criticalError(Int32 appID, char const* pFmt, ...) __attribute__((noreturn));
void fatalError(Int32 appID, char const* pMsg) __attribute__((noreturn));
}

#define HB_CHEAP_ASSERT(condition) \
    if (!(condition)) \
    { \
        doCheapAssert(__LINE__, HB_SOURCE_FILE); \
    } \
    else

#endif
