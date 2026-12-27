#ifndef HBMEMORY_HPP
#define HBMEMORY_HPP

#include "framework/core/base/HBTypes.h"

namespace HBMemory
{
void* alloc(size_t n);
void release(void* p);
void release(void* p, size_t);
}

#endif
