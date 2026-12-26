#ifndef HBBACKTRACE_HPP
#define HBBACKTRACE_HPP

#include "framework/core/tscontainers/CHBString.hpp"

namespace HBBacktrace
{
void doBacktrace(CHBString const& reason, CHBString const& filePath, CHBString const& fileExt);
}

#endif
