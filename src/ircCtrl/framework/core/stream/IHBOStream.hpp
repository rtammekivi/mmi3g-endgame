#ifndef IHBOSTREAM_HPP
#define IHBOSTREAM_HPP

#include "framework/core/base/HBTypes.h"
#include "framework/core/oswrapper/HBOSTypes.hpp"

class IHBOStream
{
public:
    virtual ~IHBOStream();
    UInt32 const write(void const* const buffer, UInt32 const size);
    virtual void flush() = 0;
    virtual bool waitToWrite(HBOSTypes::WaitTimeout const timeout) = 0;
    virtual void align(UInt32 alignment);

protected:
    IHBOStream();
    virtual UInt32 const doWrite(void const* pBuffer, UInt32 const bufSize) = 0;
};

inline void IHBOStream::align(UInt32)
{
}

inline UInt32 const IHBOStream::write(void const* const buffer, UInt32 const size)
{
    return doWrite(buffer, size);
}

#endif
