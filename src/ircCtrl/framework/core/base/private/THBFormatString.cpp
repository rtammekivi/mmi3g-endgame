#include "framework/core/base/THBFormatString.hpp"
#include "framework/core/oswrapper/HBOperatingSystem.hpp"

Int32 HBFormatStringHelper::doVsnprintf(char* buf, Int32 count, char const* format, va_list args)
{
    return HBOperatingSystem::vsnprintf(buf, count, format, args);
}
