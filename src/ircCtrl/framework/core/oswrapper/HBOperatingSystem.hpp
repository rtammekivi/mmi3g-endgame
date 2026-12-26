#ifndef HBOPERATINGSYSTEM_HPP
#define HBOPERATINGSYSTEM_HPP

#include <stdarg.h>
#include "framework/core/base/HBTypes.h"
#include "framework/core/containers/THBVector.hpp"
#include "framework/core/oswrapper/HBOSTypes.hpp"

namespace HBOperatingSystem
{
Int32 vsnprintf(char* buf, Int32 count, char const* format, va_list args);
}

#endif
