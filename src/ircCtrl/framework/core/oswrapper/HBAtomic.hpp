#ifndef HBATOMIC_HPP
#define HBATOMIC_HPP

#include <atomic.h>
#include "framework/core/base/HBTypes.h"

namespace HBAtomic
{
inline UInt32 addValue(UInt32* p, UInt32 v)
{
    return atomic_add_value(p, v);
}

inline UInt32 subValue(UInt32* p, UInt32 v)
{
    return atomic_sub_value(p, v);
}

inline void add(UInt32* p, UInt32 v)
{
    atomic_add(p, v);
}

inline void increment(UInt32& counterValue)
{
    add(&counterValue, 1);
}

inline bool testDecrement(UInt32& counterValue)
{
    return subValue(&counterValue, 1) != 1;
}
}

#endif
