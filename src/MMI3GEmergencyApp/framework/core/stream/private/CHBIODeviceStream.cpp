#include "framework/core/base/HBError.hpp"
#include "framework/core/stream/CHBIODeviceStream.hpp"

CHBIODeviceStream::~CHBIODeviceStream()
{
}

UInt32 const CHBIODeviceStream::doRead(void* pBuffer, UInt32 const size) const
{
    Int32 isMissing = pBuffer == 0;
#line 64
    HB_CHEAP_ASSERT(!(pBuffer == 0 && size != 0));
    Int32 count = 0;
    if (mDevice.isOpened() && isMissing <= 0)
    {
        count = mDevice.read(pBuffer, size, mReadTimeout);
        if (count < 0)
        {
            count = 0;
        }
    }
    return count;
}

bool CHBIODeviceStream::waitToWrite(HBOSTypes::WaitTimeout const timeout)
{
    return true;
}

bool CHBIODeviceStream::waitToRead(HBOSTypes::WaitTimeout const timeout)
{
    return true;
}

void CHBIODeviceStream::flush()
{
}

void CHBIODeviceStream::ready()
{
}

UInt32 const CHBIODeviceStream::doWrite(void const* pBuffer, UInt32 const size)
{
    Int32 isMissing = pBuffer == 0;
#line 102
    HB_CHEAP_ASSERT(!(pBuffer == 0 && size != 0));
    Int32 count = 0;
    if (mDevice.isOpened() && isMissing <= 0)
    {
        count = mDevice.write(pBuffer, size, mWriteTimeout);
        if (count < 0)
        {
            count = 0;
        }
    }
    return count;
}
