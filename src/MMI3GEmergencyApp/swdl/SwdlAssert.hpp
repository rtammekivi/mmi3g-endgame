#ifndef SWDLASSERT_HPP
#define SWDLASSERT_HPP

#include "framework/core/base/HBError.hpp"

#define HB_CHEAP_VERIFY(condition) ((condition) ? true : (doCheapAssert(__LINE__, HB_SOURCE_FILE), false))

#endif
