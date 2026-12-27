#include "swdl/CASWDLFlashAccess.hpp"
#include "swdl/SwdlAssert.hpp"

CHBMutex CASWDLFlashAccess::sCounterMutex(true, false);
CHBMutex CASWDLFlashAccess::sSharedMemoryMutex(true, false);
CHBMutex CASWDLFlashAccess::sFlashMutex(true, false);
Int32 CASWDLFlashAccess::sNumFlashUsers = 0;
Int32 CASWDLFlashAccess::sNumSharedMemoryUsers = 0;

CASWDLFlashAccess::CASWDLFlashAccess(bool sharedMemory, bool flash, bool exclusiveSharedMemory, bool exclusiveFlash)
    : mHasSharedMemory(false),
      mHasFlash(false),
      mHasExclusiveSharedMemory(false),
      mHasExclusiveFlash(false)
{
    CSwdlLock lock(sCounterMutex);
    if (sharedMemory)
    {
#line 64
        HB_CHEAP_VERIFY(!flash);
        lockSharedMemory();
    }
    if (flash)
    {
        lockFlash();
    }
    if (exclusiveSharedMemory)
    {
        lockExclusiveSharedMemory();
    }
    if (exclusiveFlash)
    {
        lockExclusiveFlash();
    }
}

CASWDLFlashAccess::~CASWDLFlashAccess()
{
    CSwdlLock lock(sCounterMutex);
    unlock();
}

void CASWDLFlashAccess::lockSharedMemory()
{
    CSwdlLock lock(sCounterMutex);
    if (sNumSharedMemoryUsers == 0)
    {
        sSharedMemoryMutex.lock(true);
    }
    mHasSharedMemory = true;
    ++sNumSharedMemoryUsers;
}

void CASWDLFlashAccess::lockFlash()
{
    CSwdlLock lock(sCounterMutex);
    if (sNumFlashUsers == 0)
    {
        sFlashMutex.lock(true);
    }
    mHasFlash = true;
    ++sNumFlashUsers;
}

void CASWDLFlashAccess::lockExclusiveSharedMemory()
{
    CSwdlLock lock(sCounterMutex);
    sSharedMemoryMutex.lock(true);
    mHasExclusiveSharedMemory = true;
}

void CASWDLFlashAccess::lockExclusiveFlash()
{
    CSwdlLock lock(sCounterMutex);
    sFlashMutex.lock(true);
    mHasExclusiveFlash = true;
}

void CASWDLFlashAccess::unlockSharedMemory()
{
    CSwdlLock lock(sCounterMutex);
    if (--sNumSharedMemoryUsers == 0)
    {
        sSharedMemoryMutex.unlock();
    }
}

void CASWDLFlashAccess::unlockExclusiveSharedMemory()
{
    CSwdlLock lock(sCounterMutex);
    sSharedMemoryMutex.unlock();
    mHasExclusiveSharedMemory = false;
}

void CASWDLFlashAccess::unlockFlash()
{
    CSwdlLock lock(sCounterMutex);
    if (--sNumFlashUsers == 0)
    {
        sFlashMutex.unlock();
    }
}

void CASWDLFlashAccess::unlockExclusiveFlash()
{
    CSwdlLock lock(sCounterMutex);
    sFlashMutex.unlock();
    mHasExclusiveFlash = false;
}

void CASWDLFlashAccess::unlock()
{
    CSwdlLock lock(sCounterMutex);
    if (mHasSharedMemory)
    {
        unlockSharedMemory();
    }
    if (mHasFlash)
    {
        unlockFlash();
    }
    if (mHasExclusiveSharedMemory)
    {
        unlockExclusiveSharedMemory();
    }
    if (mHasExclusiveFlash)
    {
        unlockExclusiveFlash();
    }
}
