#include <errno.h>
#include "framework/core/oswrapper/private/CHBOSUtility.hpp"

CHBOSUtility::ErrorCode const CHBOSUtility::lastError()
{
    return errno;
}
