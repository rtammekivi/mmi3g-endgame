#ifndef HBMEMUTILITIES_HPP
#define HBMEMUTILITIES_HPP

#include "framework/core/base/HBTypes.h"

namespace HBMemUtilities
{
inline UInt32 readBigEndian(UInt32 const* p)
{
    UInt32 const value = *p;
    return ((value & 0xff) << 24) | ((value & 0xff00) << 8) | ((value & 0xff0000) >> 8) | (value >> 24);
}

inline UInt16 readBigEndian(UInt16 const* p)
{
    UInt16 const value = *p;
    return (value << 8) | (value >> 8);
}

inline Int32 readBigEndian(Int32 const* p)
{
    Int32 const value = *p;
    return ((value & 0xff) << 24) | ((value & 0xff00) << 8) | ((value & 0xff0000) >> 8) | ((value >> 24) & 0xff);
}

inline void writeBigEndian(UInt32* pDest, UInt32 value)
{
    *pDest = ((value & 0xff) << 24) | ((value & 0xff00) << 8) | ((value & 0xff0000) >> 8) | (value >> 24);
}

inline void writeBigEndian(UInt16* pDest, UInt16 value)
{
    *pDest = (value << 8) | (value >> 8);
}

inline void writeBigEndian(Int32* pDest, Int32 value)
{
    *pDest = ((value & 0xff) << 24) | ((value & 0xff00) << 8) | ((value & 0xff0000) >> 8) | ((value >> 24) & 0xff);
}
}

#endif
