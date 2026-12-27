#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "framework/core/base/THBStartupCaller.hpp"
#include "framework/core/oswrapper/HBStartupOptions.hpp"

extern char** _argv;
extern int _argc;

struct SHBModuleData
{
    bool breakEnabled;
    HBStartupOptions::MemoryTraceLevel memoryTraceLevel;
    HBStartupOptions::DSITraceLevel dsiTraceLevel;
    UInt32 memoryCyclicBoundCheckDelay;
    UInt32 memoryCyclicBoundCheckPriority;
};

static SHBModuleData sModuleData = {true, HBStartupOptions::Default, HBStartupOptions::DSITraceDefault, 5000, 10};

static SHBModuleData* spModuleData = 0;

static SHBModuleData const* initializeStartupOptions()
{
    SHBModuleData* p = spModuleData;
    if (p == 0)
    {
        spModuleData = &sModuleData;
        p = &sModuleData;
        char** argv = _argv;
        p->breakEnabled = true;
        p->memoryTraceLevel = HBStartupOptions::Default;
        p->dsiTraceLevel = HBStartupOptions::DSITraceDefault;
        for (Int32 i = 0; i < _argc && argv != 0 && argv[i] != 0; ++i)
        {
            if (strcmp(argv[i], "--nobreak") == 0)
            {
                p->breakEnabled = false;
            }
            else if (strncmp(argv[i], "--memtrace=", 11) == 0)
            {
                UInt32 result = 0;
                UInt32 const maxLevel = 15;
                if (sscanf(argv[i] + 11, "%u", &result) == 1 && result <= maxLevel)
                {
                    if (result != 0)
                    {
                        result |= HBStartupOptions::CountBytes;
                    }
                    p->memoryTraceLevel = static_cast<HBStartupOptions::MemoryTraceLevel>(result);
                }
            }
            else if (strncmp(argv[i], "--cyclicboundcheckdelay=", 24) == 0)
            {
                UInt32 result = 0;
                UInt32 const minDelay = 100;
                if (sscanf(argv[i] + 24, "%u", &result) == 1 && result >= minDelay)
                {
                    p->memoryCyclicBoundCheckDelay = result;
                }
            }
            else if (strncmp(argv[i], "--cyclicboundcheckpriority=", 27) == 0)
            {
                UInt32 iPriority = 0;
                UInt32 const maxPriority = 62;
                if (sscanf(argv[i] + 27, "%u", &iPriority) == 1 && iPriority > 0 && iPriority <= maxPriority)
                {
                    p->memoryCyclicBoundCheckPriority = iPriority;
                }
            }
            else if (strncmp(argv[i], "--dsitrace=", 11) == 0)
            {
                UInt32 result = 0;
                UInt32 const maxLevel = 7;
                if (sscanf(argv[i] + 11, "%u", &result) == 1 && result <= maxLevel)
                {
                    p->dsiTraceLevel = static_cast<HBStartupOptions::DSITraceLevel>(result);
                }
            }
        }
    }
    char* environment = getenv("MOCCA_MEMTRACE");
    if (environment != 0)
    {
        UInt32 result = atoi(environment);
        UInt32 const maxLevel = 15;
        if (result <= maxLevel)
        {
            if (result != 0)
            {
                result |= HBStartupOptions::CountBytes;
            }
            p->memoryTraceLevel = static_cast<HBStartupOptions::MemoryTraceLevel>(result);
        }
    }
    environment = getenv("MOCCA_DSITRACE");
    if (environment != 0)
    {
        UInt32 result = atoi(environment);
        UInt32 const maxLevel = 7;
        if (result <= maxLevel)
        {
            p->dsiTraceLevel = static_cast<HBStartupOptions::DSITraceLevel>(result);
        }
    }
    environment = getenv("MOCCA_CYCLICBOUNDCHECKDELAY");
    if (environment != 0)
    {
        UInt32 const minDelay = 100;
        UInt32 result = atoi(environment);
        if (result >= minDelay)
        {
            p->memoryCyclicBoundCheckDelay = result;
        }
    }
    environment = getenv("MOCCA_CYCLICBOUNDCHECKPRIORTY");
    if (environment != 0)
    {
        UInt32 iPriority = atoi(environment);
        UInt32 const maxPriority = 62;
        if (iPriority <= maxPriority)
        {
            p->memoryCyclicBoundCheckPriority = iPriority;
        }
    }
    return p;
}

typedef SHBModuleData const* (*startupOptionsInitFuncPtr)();

static THBStartupCaller<startupOptionsInitFuncPtr> const sStartupCalled(initializeStartupOptions);

bool HBStartupOptions::isBreakEnabled()
{
    SHBModuleData const* p = spModuleData;
    if (p == 0)
    {
        p = initializeStartupOptions();
    }
    return p->breakEnabled;
}

HBStartupOptions::MemoryTraceLevel HBStartupOptions::getMemoryTraceLevel()
{
    SHBModuleData const* p = spModuleData;
    if (p == 0)
    {
        p = initializeStartupOptions();
    }
    return p->memoryTraceLevel;
}
