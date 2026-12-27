#include "swdl/CSwdlFlashHandle.hpp"

bool CSwdlFlashHandle::set(Int32 handle)
{
    bool isSet = false;
    if (mState == CLOSED)
    {
        mHandle = handle;
        mState = OPEN;
        isSet = true;
    }
    return isSet;
}

Int32 CSwdlFlashHandle::get() const
{
    return mState == OPEN ? mHandle : -1;
}

bool CSwdlFlashHandle::isOpen() const
{
    bool isOpen = true;
    if (mState != SHARED)
    {
        isOpen = mState == OPEN;
    }
    return isOpen;
}
