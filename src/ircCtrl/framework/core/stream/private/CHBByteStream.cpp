#include <new>
#include <string.h>
#include "framework/core/base/HBError.hpp"
#include "framework/core/stream/CHBByteStream.hpp"

CHBByteStream::CHBByteStream()
    : mpData(CHBData::create(0)), mCapacity(0), mWriteIdx(0), mReadIdx(0)
{
}

CHBByteStream::CHBByteStream(UInt32 const initialCapacity)
    : mpData(CHBData::create(initialCapacity)), mCapacity(initialCapacity), mWriteIdx(0), mReadIdx(0)
{
}

CHBByteStream::~CHBByteStream()
{
    mpData.reset();
    mCapacity = 0;
    mWriteIdx = 0;
    mReadIdx = 0;
}

UInt32 const CHBByteStream::doWrite(void const* pBuffer, UInt32 const bufSize)
{
    UInt32 ret = 0;
    if (bufSize != 0)
    {
#line 103
        HB_CHEAP_ASSERT(pBuffer != 0)
        {
            reserve(mWriteIdx + bufSize, mpData->getRefCount() > 1);
#line 106
            HB_CHEAP_ASSERT(mpData != 0)
            {
                memcpy(mpData->mBuffer + mWriteIdx, pBuffer, bufSize);
                mWriteIdx += bufSize;
                ret = bufSize;
            }
        }
    }
    return ret;
}

UInt32 const CHBByteStream::doRead(void* buffer, UInt32 const bufSize) const
{
    UInt32 bytesRead = 0;
    if (bufSize != 0)
    {
#line 123
        HB_CHEAP_ASSERT(buffer != 0)
        if (mpData != 0)
        {
            if (mReadIdx + bufSize <= mWriteIdx)
            {
                bytesRead = bufSize;
                memcpy(buffer, mpData->mBuffer + mReadIdx, bufSize);
            }
            else
            {
                if (mWriteIdx > mReadIdx)
                {
                    bytesRead = mWriteIdx - mReadIdx;
                    memcpy(buffer, mpData->mBuffer + mReadIdx, bytesRead);
                }
                memset(static_cast<UInt8*>(buffer) + bytesRead, 0, bufSize - bytesRead);
            }
            mReadIdx += bytesRead;
        }
    }
    return bytesRead;
}

void CHBByteStream::reserve(UInt32 newCapacity, bool forceClone)
{
    if (capacity() < newCapacity || forceClone)
    {
        THBRefCountPointer<CHBData> oldDataPtr(mpData);
        mpData = CHBData::create(newCapacity);
#line 181
        HB_CHEAP_ASSERT(mpData != 0)
        {
            if (mCapacity < newCapacity)
            {
                memset(mpData->mBuffer + mCapacity, 0, newCapacity - mCapacity);
                if (oldDataPtr != 0 && mCapacity != 0)
                {
                    memcpy(mpData->mBuffer, oldDataPtr->mBuffer, mCapacity);
                }
            }
            else if (oldDataPtr != 0 && newCapacity != 0)
            {
                memcpy(mpData->mBuffer, oldDataPtr->mBuffer, newCapacity);
            }
            mCapacity = newCapacity;
        }
    }
}

void CHBByteStream::flush()
{
}

bool CHBByteStream::waitToWrite(HBOSTypes::WaitTimeout const)
{
    return true;
}

bool CHBByteStream::waitToRead(HBOSTypes::WaitTimeout const)
{
    return mReadIdx < mWriteIdx;
}

void CHBByteStream::ready()
{
}

CHBByteStream::CHBData CHBByteStream::CHBData::sNullData;

CHBByteStream::CHBData::CHBData()
{
    mBuffer[0] = 0;
}

CHBByteStream::CHBData::~CHBData()
{
}

void CHBByteStream::CHBData::lastReferenceRemoved()
{
    if (this != &sNullData)
    {
        delete[] reinterpret_cast<UInt8*>(this);
    }
}

CHBByteStream::CHBData* CHBByteStream::CHBData::create(UInt32 initialSize)
{
    CHBData* pRet = &sNullData;
    if (initialSize != 0)
    {
        UInt8* pNewMemory = new UInt8[sizeof(CHBData) + initialSize];
        pRet = new (pNewMemory) CHBData;
    }
    return pRet;
}
