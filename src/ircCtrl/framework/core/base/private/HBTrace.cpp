#include "framework/core/base/HBError.hpp"

void doCheapAssert(UInt32 const lineNr, char const* pFileName)
{
    doAssert(lineNr, pFileName, 0);
}

void doCheapFatalError(UInt32 const lineNr, char const* pFileName)
{
    doFatalError(lineNr, pFileName, 0);
}
