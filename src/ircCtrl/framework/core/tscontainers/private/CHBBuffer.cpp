#include <string.h>
#include "framework/core/tscontainers/CHBBuffer.hpp"

CHBBuffer::CHBBuffer()
{
}

CHBBuffer::CHBBuffer(UInt32 const size)
    : mBuffer(size)
{
}

CHBBuffer::CHBBuffer(CHBBuffer const& other)
    : mBuffer(other.mBuffer)
{
}

UInt32 const CHBBuffer::getSize() const
{
    return mBuffer.getSize();
}

CHBBuffer::~CHBBuffer()
{
}

void CHBBuffer::reserve(UInt32 const newSize, bool const forceNewBuffer)
{
    if (newSize > mBuffer.getSize() || forceNewBuffer)
    {
        resize(newSize > mBuffer.getSize() ? newSize : mBuffer.getSize(), forceNewBuffer);
    }
}

void CHBBuffer::reserve(UInt32 const newSize)
{
    reserve(newSize, false);
}

void CHBBuffer::resize(UInt32 const newSize, bool const forceNewBuffer)
{
    if (newSize != mBuffer.getSize() || forceNewBuffer)
    {
        CHBRCMemoryBuffer tmp(newSize);
        UInt32 bytesToCopy = newSize < mBuffer.getSize() ? newSize : mBuffer.getSize();
        if (bytesToCopy > 0)
        {
            memcpy(tmp.getBuffer(), mBuffer.getBuffer(), bytesToCopy);
        }
        mBuffer = tmp;
    }
}

void CHBBuffer::resize(UInt32 const newSize)
{
    resize(newSize, false);
}

UInt32 CHBBuffer::copyTo(void const* const pBuffer, UInt32 const len, UInt32 const offset)
{
    if (pBuffer != 0)
    {
        reserve(len + offset, mBuffer.isShared());
        memcpy(static_cast<char*>(mBuffer.getBuffer()) + offset, pBuffer, len);
        return len;
    }
    return 0;
}

UInt32 CHBBuffer::copyFrom(void* pBuffer, UInt32 const len, UInt32 const offset) const
{
    UInt32 bytesToCopy = 0;
    if (mBuffer.getSize() > offset && pBuffer != 0)
    {
        UInt32 const bytesAvailable = mBuffer.getSize() - offset;
        bytesToCopy = bytesAvailable;
        if (bytesToCopy > len)
        {
            bytesToCopy = len;
        }
        if (bytesToCopy > 0)
        {
            memcpy(pBuffer, static_cast<char const*>(mBuffer.getBuffer()) + offset, bytesToCopy);
        }
    }
    return bytesToCopy;
}

CHBBuffer& CHBBuffer::operator=(CHBBuffer const& other)
{
    if (this != &other)
    {
        mBuffer = other.mBuffer;
    }
    return *this;
}

bool CHBBuffer::operator==(CHBBuffer const& other) const
{
    bool ret = true;
    if (this != &other)
    {
        ret = mBuffer == other.mBuffer;
    }
    return ret;
}

bool CHBBuffer::operator!=(CHBBuffer const& other) const
{
    return !(*this == other);
}
