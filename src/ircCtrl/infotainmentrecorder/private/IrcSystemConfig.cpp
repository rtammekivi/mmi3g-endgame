#include <stdlib.h>

#include "framework/core/base/HBError.hpp"
#include "infotainmentrecorder/private/IrcUtil.hpp"

void doAssert(UInt32 lineNr, char const* fileName, char const*)
{
    GIrc::printError("Assertion failed\t in %s:%u\n", fileName, lineNr);
}

void doFatalError(UInt32 lineNr, char const* fileName, char const*)
{
    GIrc::printError("FATAL ERROR\t in %s:%u\n", fileName, lineNr);
    exit(-1);
}
