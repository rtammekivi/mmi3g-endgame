#ifndef HBOSTYPES_HPP
#define HBOSTYPES_HPP

#include <pthread.h>
#include "framework/core/base/HBTypes.h"

namespace HBOSTypes
{
struct SEMHANDLE
{
    Int32 initialized;
    pthread_mutex_t mutex;
    pthread_cond_t condvar;
    UInt32 count;
    UInt32 maxCount;
    UInt32 waiters;
};

typedef pid_t PROCESS_HANDLE;
typedef pid_t PID;
typedef pthread_t TID;
typedef Int32 ThreadPriority;
typedef UInt16 ThreadContextID;
typedef Int32 ProcessContextID;
typedef UInt16 ComponentIndex;

ThreadContextID const noThreadContextID = 32767;
ComponentIndex const noComponentIndex = 32767;

typedef Int32 WaitTimeout;

enum SignalMaskMode
{
    BlockSignals = 0,
    UnblockSignals = 1,
    SetSignalMask = 2
};

struct SHBThreadInfo
{
    ThreadContextID threadContextID;
    ProcessContextID processContextID;
    TID threadID;
    PID processID;
    UInt64 cpuTime;
    char const* processName;
    char name[65];
};

struct SHBErrorMessage
{
    Int32 command;
    union
    {
        ThreadContextID threadContextID;
    } arguments;
};

struct SHBThreadParam
{
    Int32 watchdogLimit;
    Int32 priority;
    Int32 stackSize;
    ThreadContextID parentThreadID;
    ComponentIndex componentID;
};

extern SEMHANDLE const sInvalidSemHandle;
}

#endif
