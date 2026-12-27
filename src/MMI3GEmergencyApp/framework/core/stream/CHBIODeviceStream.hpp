#ifndef CHBIODEVICESTREAM_HPP
#define CHBIODEVICESTREAM_HPP

#include "framework/core/oswrapper/CHBIODevice.hpp"
#include "framework/core/stream/IHBIOStream.hpp"

class CHBIODeviceStream : public IHBIOStream
{
private:
    CHBIODevice& mDevice;
    HBOSTypes::WaitTimeout mReadTimeout;
    HBOSTypes::WaitTimeout mWriteTimeout;

public:
    CHBIODeviceStream(CHBIODevice& device, HBOSTypes::WaitTimeout readTimeout, HBOSTypes::WaitTimeout writeTimeout);
    virtual ~CHBIODeviceStream();
    virtual bool waitToRead(HBOSTypes::WaitTimeout const timeout);
    virtual void ready();
    virtual void flush();
    virtual bool waitToWrite(HBOSTypes::WaitTimeout const timeout);

protected:
    virtual UInt32 const doRead(void* pBuffer, UInt32 const size) const;
    virtual UInt32 const doWrite(void const* pBuffer, UInt32 const size);
};

#endif
