#include "framework/core/tscontainers/CHBString.hpp"

CHBString::CHBString(char const* pString, UInt32 length)
    : mStrObj(&nullData)
{
    if (pString != 0)
    {
        charConstruct(pString, length);
    }
}
