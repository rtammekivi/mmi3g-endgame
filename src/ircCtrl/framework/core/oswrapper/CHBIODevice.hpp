#ifndef CHBIODEVICE_HPP
#define CHBIODEVICE_HPP

#include "framework/core/oswrapper/HBOSTypes.hpp"

class CHBIODevice
{
public:
    enum AccessMode
    {
        NoAccess = 0,
        Read = 1,
        Write = 2,
        ReadWrite = 3
    };

    enum ErrorCode
    {
        NoError = 0,
        Timeout = 1,
        PCSimu = 2,
        Other = 3
    };

private:
    typedef Int32 IO_HANDLE;

    static char const* const (*spDeviceIO2MountPointFunc)(char const*);
    ErrorCode mLastError;
    IO_HANDLE mHandle;
    Int32 mServerRegistryHandle;

public:
    CHBIODevice();
    ~CHBIODevice();
    ErrorCode getLastError() const;
    bool open(char const* pName, AccessMode mode);
    bool isOpened() const;
    bool close();
    Int32 read(void* pData, Int32 nBytes, HBOSTypes::WaitTimeout timeout);
    Int32 write(void const* pData, Int32 nBytes, HBOSTypes::WaitTimeout timeout);
    bool devctl(Int32 cmd, void* pData, Int32 nBytes, Int32* pInfo, HBOSTypes::WaitTimeout timeout);

private:
    CHBIODevice(CHBIODevice const&);
    CHBIODevice& operator=(CHBIODevice const&);
};

#endif
