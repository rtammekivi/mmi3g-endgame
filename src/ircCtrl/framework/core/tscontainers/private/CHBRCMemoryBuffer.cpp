#include <string.h>
#include "framework/core/oswrapper/HBAtomic.hpp"
#include "framework/core/oswrapper/HBMemory.hpp"
#include "framework/core/tscontainers/CHBRCMemoryBuffer.hpp"

CHBRCMemoryBuffer::RCMemBuffer CHBRCMemoryBuffer::sNullBuffer = {1, 0, 0};

void CHBRCMemoryBuffer::addRef()
{
    if (mpRCBuffer != &sNullBuffer)
    {
        HBAtomic::increment(mpRCBuffer->refCnt);
    }
}

void CHBRCMemoryBuffer::removeRef()
{
    if (mpRCBuffer != &sNullBuffer)
    {
        if (!HBAtomic::testDecrement(mpRCBuffer->refCnt))
        {
            UInt32 const u = (mpRCBuffer->size + sizeof(Align) - 1) / sizeof(Align);
            HBMemory::release(mpRCBuffer, sizeof(RCMemBuffer) + u * sizeof(Align));
        }
    }
    mpRCBuffer = &sNullBuffer;
}

CHBRCMemoryBuffer::CHBRCMemoryBuffer()
    : mpRCBuffer(&sNullBuffer)
{
}

CHBRCMemoryBuffer::CHBRCMemoryBuffer(UInt32 size)
    : mpRCBuffer(&sNullBuffer)
{
    if (size > 0)
    {
        UInt32 const u = (size + sizeof(Align) - 1) / sizeof(Align);
        Int32 const offsetOfBuffer = sizeof(RCMemBuffer);
        AllocationType* p = static_cast<AllocationType*>(HBMemory::alloc(offsetOfBuffer + u * sizeof(Align)));
        if (p != 0)
        {
            p->memBuffer.refCnt = 1;
            p->memBuffer.size = size;
            p->memBuffer.pMem = reinterpret_cast<char*>(p) + offsetOfBuffer;
            mpRCBuffer = &p->memBuffer;
        }
    }
}

CHBRCMemoryBuffer::CHBRCMemoryBuffer(CHBRCMemoryBuffer const& src)
    : mpRCBuffer(src.mpRCBuffer)
{
    addRef();
}

CHBRCMemoryBuffer::~CHBRCMemoryBuffer()
{
    removeRef();
    mpRCBuffer = 0;
}

CHBRCMemoryBuffer& CHBRCMemoryBuffer::operator=(CHBRCMemoryBuffer const& rhs)
{
    if (mpRCBuffer != rhs.mpRCBuffer)
    {
        removeRef();
        mpRCBuffer = rhs.mpRCBuffer;
        addRef();
    }
    return *this;
}

bool CHBRCMemoryBuffer::operator==(CHBRCMemoryBuffer const& other) const
{
    bool ret = true;
    if (mpRCBuffer != other.mpRCBuffer)
    {
        ret = getSize() == other.getSize() && memcmp(getBuffer(), other.getBuffer(), getSize()) == 0;
    }
    return ret;
}

bool CHBRCMemoryBuffer::operator!=(CHBRCMemoryBuffer const& other) const
{
    return !(*this == other);
}
