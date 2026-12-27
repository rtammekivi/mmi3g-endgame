#ifndef IHBIODEVICESERVER_HPP
#define IHBIODEVICESERVER_HPP

#include "framework/core/oswrapper/CHBIODevice.hpp"

class IHBIODeviceServer
{
public:
    virtual ~IHBIODeviceServer();
    virtual CHBIODevice::ErrorCode onGetLastError(Int32& handle) = 0;
};

#endif
