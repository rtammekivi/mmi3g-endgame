#ifndef HBCOPY_HPP
#define HBCOPY_HPP

#include <string.h>
#include "framework/core/base/HBError.hpp"

namespace HB
{
template <class T>
void copy(T* pDest, T const* pSource, int number)
{
#line 51
    HB_CHEAP_ASSERT(pDest != 0 && pSource != 0 && number >= 0)
    {
        for (int i = 0; i < number; ++i)
        {
            pDest[i] = pSource[i];
        }
    }
}

template <>
inline void copy<UInt16>(UInt16* pDest, UInt16 const* pSource, Int32 number)
{
#line 131
    HB_CHEAP_ASSERT(pDest != 0 && pSource != 0 && number >= 0)
    if (number > 0)
    {
        memcpy(pDest, pSource, number * sizeof(UInt16));
    }
}

template <>
inline void copy<Int32>(Int32* pDest, Int32 const* pSource, Int32 number)
{
#line 145
    HB_CHEAP_ASSERT(pDest != 0 && pSource != 0 && number >= 0)
    if (number > 0)
    {
        memcpy(pDest, pSource, number * sizeof(Int32));
    }
}

template <>
inline void copy<UInt32>(UInt32* pDest, UInt32 const* pSource, Int32 number)
{
#line 159
    HB_CHEAP_ASSERT(pDest != 0 && pSource != 0 && number >= 0)
    if (number > 0)
    {
        memcpy(pDest, pSource, number * sizeof(UInt32));
    }
}

template <>
inline void copy<void*>(void** pDest, void* const* pSource, Int32 number)
{
#line 173
    HB_CHEAP_ASSERT(pDest != 0 && pSource != 0 && number >= 0)
    if (number > 0)
    {
        memcpy(pDest, pSource, number * sizeof(void*));
    }
}
}

#endif
