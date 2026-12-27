#include "framework/core/oswrapper/CHBMutex.hpp"

CHBMutex::CHBMutex(bool const isAvailable, bool const isProcessShareable)
{
    HBMutexAccess::create(mMtxHandle, isAvailable, isProcessShareable);
}

CHBMutex::~CHBMutex()
{
    HBMutexAccess::destroy(mMtxHandle);
}
