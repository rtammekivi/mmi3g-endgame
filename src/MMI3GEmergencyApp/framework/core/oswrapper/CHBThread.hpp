#ifndef CHBTHREAD_HPP
#define CHBTHREAD_HPP

#include "framework/core/containers/CHBCleanupVector.hpp"
#include "framework/core/oswrapper/CHBBinarySemaphore.hpp"
#include "framework/core/oswrapper/CHBCriticalSection.hpp"
#include "framework/core/oswrapper/CHBWatchdogHandler.hpp"
#include "framework/core/oswrapper/CHBWDog.hpp"
#include "framework/core/oswrapper/HBOSTypes.hpp"
#include "framework/core/oswrapper/HBTimer.hpp"

class CHBThread;
class CHBThreadAdmin;
class CHBWorkerThread;
class IHBRunnable;
class IHBThreadConfigurator;

class CHBThreadLocalStorage
{
    friend class CHBThread;

public:
    union TLSEntry
    {
        void* pointer;
        UInt32 unsignedInteger;
        Int32 signedInteger;
    };

private:
    CHBThreadLocalStorage* mpPrev;
    CHBThreadLocalStorage* mpNext;
    Int32 mIdx;
    static CHBThreadLocalStorage* spHead;
    static CHBThreadLocalStorage* spTail;
    static Int32 sNumKeys;
    static bool sClosed;

protected:
    CHBThreadLocalStorage();
    virtual ~CHBThreadLocalStorage();
    virtual void initialize(TLSEntry&);
    virtual void destroy(TLSEntry&);
    TLSEntry const* get() const;
    void set(TLSEntry const& entry);

private:
    CHBThreadLocalStorage(CHBThreadLocalStorage const&);
    CHBThreadLocalStorage& operator=(CHBThreadLocalStorage const&);
};

class CHBThreadParam
{
    friend class CHBThread;

public:
    HBOSTypes::ThreadContextID const mContextIndex;
    Int32 const mWatchdogLimit;
    Int32 const mPrio;
    Int32 const mStackSize;
    HBOSTypes::ThreadContextID const mStartThreadIndex;
    HBOSTypes::ComponentIndex const mStartComponentIndex;

    CHBThreadParam(HBOSTypes::ThreadContextID contextIndex, Int32 watchdogLimit, Int32 prio, Int32 stackSize,
        HBOSTypes::ThreadContextID startThreadIndex, HBOSTypes::ComponentIndex startComponentIndex);

private:
    CHBThreadParam(HBOSTypes::SHBThreadParam const& param, HBOSTypes::ThreadContextID contextIndex);
};

class CHBThread
{
    friend class CHBThreadLocalStorage;

public:
    struct SHBSetupParams
    {
        typedef Int32 CLIENT_CHANNEL_HANDLE;

        char const* pThreadName;
        char const* pProcessName;
        UInt32 numThreads;
        CLIENT_CHANNEL_HANDLE errorChannel;
        Int32 watchdogWarningLevel;
        HBTimer::SHBTimerServer* pTimerServer;
        bool watchdogEnabled;
        HBOSTypes::ProcessContextID processContextID;
        IHBThreadConfigurator const* pThreadConfigurator;
    };

    static HBOSTypes::ThreadContextID const currentContextID();
    static bool isFrameworkThread();
    static HBOSTypes::ThreadContextID start(void (*pFunction)(void* pArgument, CHBThread* pThread), void* pArgument,
        char const* pName);
    static Int32 join(HBOSTypes::ThreadContextID thread);
    void run(CHBWorkerThread& worker);

private:
    UInt32 mMagic;
    char mThreadName[64];
    CHBThread* mpNext;
    CHBBinarySemaphore mReadyToJoinSem;
    CHBBinarySemaphore* mpReadySem;
    HBOSTypes::TID mThreadID;
    HBOSTypes::PID mProcessID;
    HBOSTypes::ProcessContextID mProcessContextID;
    HBOSTypes::ThreadContextID mParentContextID;
    bool mTerminated;
    CHBWDog::TimerHandle mWatchdogTimerHandle;
    HBTimer::SHBTimerServer* mpTimerServer;
    CHBCriticalSection mRunnableProtect;
    IHBRunnable* mpRunnable;
    CHBThreadParam const mThreadParam;
    HBOSTypes::ThreadContextID mContextID;
    HBOSTypes::SHBThreadParam mParam;
    CHBCleanupVector mCleanups;
    CHBWatchdogHandler mWatchdogHandler;
    CHBWDog mWatchdog;
    bool mChangePriority;
    CHBThreadLocalStorage::TLSEntry mTLS[1];
    static CHBThreadParam const sInvalidThreadParam;

    HBOSTypes::ThreadContextID const getContextIndex();
    static CHBThreadLocalStorage::TLSEntry* getTLSEntry(Int32 idx);
    static CHBThread* getCurrentThread();
    ~CHBThread();
    CHBThread(CHBThread const&);
    CHBThread& operator=(CHBThread const&);
};

inline HBOSTypes::ThreadContextID const CHBThread::getContextIndex()
{
    return mContextID;
}

inline bool CHBThread::isFrameworkThread()
{
    return getCurrentThread() != 0;
}

inline CHBThreadLocalStorage::TLSEntry const* CHBThreadLocalStorage::get() const
{
    return CHBThread::getTLSEntry(mIdx);
}

#endif
