#include "framework/core/containers/THBMap.hpp"
#include "framework/core/oswrapper/CHBCriticalSection.hpp"
#include "framework/core/oswrapper/IHBIODeviceServer.hpp"
#include "framework/core/oswrapper/THBLock.hpp"
#include "framework/core/oswrapper/private/HBIODeviceServerRegistry.hpp"
#include "framework/core/tscontainers/CHBString.hpp"

typedef THBLock<CHBCriticalSection> CHBCriticalSectionLock;

static CHBCriticalSection sCriticalSection;
static THBMap<Int32, THBPair<CHBString, IHBIODeviceServer*> > sRegistry;

static IHBIODeviceServer* getIODevice(Int32& handle)
{
    IHBIODeviceServer* pIODeviceServer = 0;
    if (sRegistry.size() > 0)
    {
        Int32 const pos = sRegistry.find(handle);
        if (pos != -1)
        {
            pIODeviceServer = sRegistry.getValue(pos).second();
        }
    }
    return pIODeviceServer;
}

CHBIODevice::ErrorCode HBIODeviceServerRegistry::onGetLastError(Int32& handle)
{
    CHBIODevice::ErrorCode errorCode = CHBIODevice::Other;
    CHBCriticalSectionLock lock(sCriticalSection);
    IHBIODeviceServer* pIODeviceServer = getIODevice(handle);
    if (pIODeviceServer != 0)
    {
        errorCode = pIODeviceServer->onGetLastError(handle);
    }
    return errorCode;
}
