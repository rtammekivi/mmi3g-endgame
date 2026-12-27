#ifndef THBFORMATSTRING_HPP
#define THBFORMATSTRING_HPP

#include <stdarg.h>
#include "framework/core/base/HBTypes.h"

namespace HBFormatStringHelper
{
Int32 doVsnprintf(char* buf, Int32 count, char const* format, va_list args);
}

template <unsigned int BUFFER_SIZE = 256>
class THBFormatString
{
public:
    enum Dummy
    {
        VaList = 0
    };
    THBFormatString(char const* pFormat, ...);
    THBFormatString(Dummy, char const* pFormat, va_list argPtr);
    ~THBFormatString();
    operator char const* const() const;

private:
    char mBuffer[BUFFER_SIZE];
    THBFormatString(THBFormatString<BUFFER_SIZE> const&);
    THBFormatString<BUFFER_SIZE>& operator=(THBFormatString<BUFFER_SIZE> const&);
};

template <unsigned int BUFFER_SIZE>
THBFormatString<BUFFER_SIZE>::THBFormatString(char const* pFormat, ...)
{
    bool success = false;
    if (pFormat != 0)
    {
        va_list argPtr;
        va_start(argPtr, pFormat);
        success = HBFormatStringHelper::doVsnprintf(mBuffer, BUFFER_SIZE, pFormat, argPtr) != -1;
        va_end(argPtr);
    }
    if (!success)
    {
        mBuffer[0] = 0;
    }
}

template <unsigned int BUFFER_SIZE>
THBFormatString<BUFFER_SIZE>::THBFormatString(Dummy, char const* pFormat, va_list argPtr)
{
    bool success = false;
    if (pFormat != 0)
    {
        success = HBFormatStringHelper::doVsnprintf(mBuffer, BUFFER_SIZE, pFormat, argPtr) != -1;
    }
    if (!success)
    {
        mBuffer[0] = 0;
    }
}

template <unsigned int BUFFER_SIZE>
THBFormatString<BUFFER_SIZE>::~THBFormatString()
{
}

template <unsigned int BUFFER_SIZE>
THBFormatString<BUFFER_SIZE>::operator char const* const() const
{
    return mBuffer;
}

#endif
