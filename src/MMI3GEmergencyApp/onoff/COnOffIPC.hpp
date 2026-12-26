#ifndef CONOFFIPC_HPP
#define CONOFFIPC_HPP

#include "framework/core/base/HBTypes.h"
#include "framework/core/oswrapper/HBOSTypes.hpp"

class SOnOffIpcStatus
{
private:
    UInt8 mVersion;
    UInt8 mReserved0[11];
    UInt8 mState;
    UInt8 mHwSample;
    UInt8 mHwVariant;
    UInt8 mReserved1[3];
    UInt8 mFinalShutdown;
    UInt8 mReserved2;

public:
    UInt8 getVersion() const { return mVersion; }
    UInt8 getState() const { return mState; }
    UInt8 getHwSample() const { return mHwSample; }
    UInt8 getHwVariant() const { return mHwVariant; }
    UInt8 getFinalShutdown() const { return mFinalShutdown; }
};

struct SOnOffIpcCommand
{
    UInt8 mVersion;
    UInt8 mResetReason;
    UInt8 mDisplayStatus;
    UInt8 mRequest;
    UInt8 mReserved0;
    UInt8 mReserved1;
    UInt8 mReserved2;
    UInt8 mWatchdogMode;
    UInt8 mReserved3;
    UInt8 mShutdownStatus;
};

class CIpcDevice
{
private:
    Int32 mData[3];

public:
    CIpcDevice();
    ~CIpcDevice();
    bool open(char const* pName, Int32 mode);
    bool isOpen() const;
    bool close();
    Int32 lastError() const;
    Int32 read(void* pBuffer, UInt32 size, Int32 timeoutMs);
    Int32 write(void const* pBuffer, UInt32 size, Int32 timeoutMs);
};

class CHBEvent
{
private:
    Int32 mData[4];

public:
    CHBEvent();
    virtual ~CHBEvent();
};

class COnOffIPCEvent : public CHBEvent
{
public:
    SOnOffIpcStatus mStatus;

    static COnOffIPCEvent* create(SOnOffIpcStatus const& status);
    virtual ~COnOffIPCEvent();
    virtual void dispatch(void* pClient);
    virtual void send();
};

class CHBWorkerThread
{
private:
    Int32 mData[10];

public:
    CHBWorkerThread();
    virtual ~CHBWorkerThread();
    virtual void run();
    virtual void stop();
    virtual Int32 wakeUp();
    virtual Int32 execute() = 0;
};

class CHBThread
{
public:
    static HBOSTypes::ThreadContextID start(void (*pFunction)(void* pArgument, CHBThread* pThread), void* pArgument, char const* pName);
    static Int32 join(HBOSTypes::ThreadContextID thread);
    void run(CHBWorkerThread& worker);
};

class COnOffIPC : public CHBWorkerThread
{
private:
    CIpcDevice mDevice;

public:
    COnOffIPC();
    virtual ~COnOffIPC();
    virtual Int32 execute();
};

#endif
