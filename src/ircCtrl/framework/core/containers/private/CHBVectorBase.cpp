#include <stdio.h>
#include "framework/core/base/HBError.hpp"
#include "framework/core/containers/private/CHBVectorBase.hpp"

CHBVectorBase::CHBVectorBase(Int32 initialCapacityValue)
    : mSize(0),
      mCapacity(initialCapacityValue)
{
    if (mCapacity <= 0)
    {
        mCapacity = 1;
    }
}

bool CHBVectorBase::checkInsert(Int32 pos, void const* p, UInt32 lineNumber) const
{
    bool result = true;
    if (pos < 0 || pos > mSize)
    {
        char buffer[256];
        sprintf(buffer, "checkInsert pos(%d) mSize(%d)", pos, mSize);
        doAssert(lineNumber, "THBVector.hpp", buffer);
        result = false;
    }
    else if (p == 0)
    {
        doAssert(lineNumber, "THBVector.hpp", "checkInsert p==0");
        result = false;
    }
    return result;
}

bool CHBVectorBase::checkErase(Int32 first, Int32 last, UInt32 lineNumber) const
{
    bool result = true;
    if (first < 0 || last >= mSize)
    {
        char buffer[256];
        sprintf(buffer, "checkErase first(%d) last(%d) mSize(%d)", first, last, mSize);
        doAssert(lineNumber, "THBVector.hpp", buffer);
        result = false;
    }
    else if (first > last)
    {
        char buffer[256];
        sprintf(buffer, "checkErase first(%d) > last(%d)", first, last);
        doAssert(lineNumber, "THBVector.hpp", buffer);
        result = false;
    }
    return result;
}

bool CHBVectorBase::checkResize(Int32 newSize, UInt32 lineNumber) const
{
    bool const result = newSize >= 0;
    if (!result)
    {
        doAssert(lineNumber, "THBVector.hpp", "checkResize newSize<0");
    }
    return result;
}

bool CHBVectorBase::checkGet(Int32 pos, UInt32 lineNumber) const
{
    bool const result = pos >= 0 && pos < mSize;
    if (!result)
    {
        char buffer[256];
        sprintf(buffer, "checkGet pos(%d) mSize(%d)", pos, mSize);
        doAssert(lineNumber, "THBVector.hpp", buffer);
    }
    return result;
}

Int32 CHBVectorBase::calcNewCapacity(Int32 newSize) const
{
    Int32 newCapacity = mCapacity;
    if (newCapacity < newSize)
    {
        if (newCapacity <= 0)
        {
            newCapacity = 1;
        }
        while (newCapacity < newSize)
        {
            newCapacity *= 2;
        }
    }
    return newCapacity;
}
