#ifndef HBMEMORY_HPP
#define HBMEMORY_HPP

#include "framework/core/base/HBTypes.h"

namespace HBMemory
{
void* alloc(UInt32 size);
void release(void* p, UInt32 size);
}

#endif
