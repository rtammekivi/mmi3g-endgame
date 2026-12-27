#ifndef IHBISTREAM_HPP
#define IHBISTREAM_HPP

#include "framework/core/base/HBTypes.h"
#include "framework/core/oswrapper/HBOSTypes.hpp"

class IHBIStream
{
public:
    virtual ~IHBIStream();
    UInt32 const read(void* pBuffer, UInt32 const size) const;
    virtual bool waitToRead(HBOSTypes::WaitTimeout const timeout) = 0;
    virtual void ready() = 0;
    virtual void align(UInt32 alignment) const;

protected:
    IHBIStream();
    virtual UInt32 const doRead(void* buffer, UInt32 const bufSize) const = 0;
};

inline void IHBIStream::align(UInt32) const
{
}

inline UInt32 const IHBIStream::read(void* pBuffer, UInt32 const size) const
{
    return doRead(pBuffer, size);
}

#endif
