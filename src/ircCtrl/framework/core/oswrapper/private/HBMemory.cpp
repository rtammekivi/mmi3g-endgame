#include <errno.h>
#include <new>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include "framework/core/base/HBError.hpp"
#include "framework/core/base/THBStartupCaller.hpp"
#include "framework/core/oswrapper/HBAtomic.hpp"
#include "framework/core/oswrapper/HBMemory.hpp"
#include "framework/core/oswrapper/HBOSTypes.hpp"
#include "framework/core/oswrapper/HBStartupOptions.hpp"
#include "framework/core/oswrapper/private/CHBMemoryTracer.hpp"
#include "framework/core/oswrapper/private/HBBacktrace.hpp"

CHBMemoryTracer sMemoryTracer;

struct SHBMallocLinker
{
    SHBMallocLinker* pPrev;
    SHBMallocLinker* pNext;
};

struct SHBMemTraceData
{
    HBStartupOptions::MemoryTraceLevel traceLevel;
    UInt32 allocatedBytes;
    UInt32 additionalBytes;
    UInt32 fillBytes;
    void* (*allocator)(void*, UInt32, SHBMemTraceData&);
    void* (*deallocator)(void*, SHBMemTraceData&);
    UInt32 startTag;
    UInt32 endTag;
    UInt32 fillMem;
    Int32 fillByte;
    pthread_mutex_t cyclicBoundsCheckSync;
    SHBMallocLinker* cyclicBoundsCheckFirst;
    SHBMallocLinker* cyclicBoundsCheckLast;
    HBOSTypes::TID threadID;
    bool bRun;
    HBOSTypes::SEMHANDLE mTrigger;
};

static void* countBytesAllocator(void* p, UInt32 nBytes, SHBMemTraceData& traceData);
static void* countBytesDeallocator(void* p, SHBMemTraceData& traceData);

static SHBMemTraceData sMemTraceData = {
    HBStartupOptions::Default,
    0,
    sizeof(UInt32),
    sizeof(UInt32),
    countBytesAllocator,
    countBytesDeallocator,
    0xabbaaffe,
    0xdeadbeef,
    0,
    0xcd,
    PTHREAD_MUTEX_INITIALIZER,
    0,
    0,
    0,
    false,
    HBOSTypes::sInvalidSemHandle};

static SHBMemTraceData* spMemTraceData = 0;

static void* countBytesAllocator(void* p, UInt32 nBytes, SHBMemTraceData& traceData)
{
    UInt32* mem = static_cast<UInt32*>(p);
    if (p != 0)
    {
        *mem++ = nBytes;
        HBAtomic::addValue(&traceData.allocatedBytes, nBytes);
    }
    return mem;
}

static void* countBytesDeallocator(void* p, SHBMemTraceData& traceData)
{
    UInt32* mem = static_cast<UInt32*>(p);
    if (p != 0)
    {
        UInt32 const blockSize = *--mem;
        HBAtomic::subValue(&traceData.allocatedBytes, blockSize);
        memset(mem, traceData.fillByte, (blockSize + traceData.fillBytes) * traceData.fillMem);
    }
    return mem;
}

static void* boundsCheckAllocator(void* p, UInt32 nBytes, SHBMemTraceData& traceData)
{
    UInt32* mem = static_cast<UInt32*>(p);
    if (p != 0)
    {
        *mem++ = nBytes;
        *mem++ = traceData.startTag;
        memcpy(reinterpret_cast<char*>(mem) + nBytes, &traceData.endTag, sizeof(traceData.endTag));
        HBAtomic::addValue(&traceData.allocatedBytes, nBytes);
    }
    return mem;
}

static void* boundsCheckDeallocator(void* p, SHBMemTraceData& traceData)
{
    UInt32* mem = static_cast<UInt32*>(p);
    if (p != 0)
    {
        UInt32 const startTag = *--mem;
        UInt32 const blockSize = *--mem;
        if (startTag != traceData.startTag ||
            memcmp(static_cast<char*>(p) + blockSize, &traceData.endTag, sizeof(traceData.endTag)) != 0)
        {
            HBError::fatalError(0, "corrupted memory block detected");
        }
        HBAtomic::subValue(&traceData.allocatedBytes, blockSize);
        memset(mem, traceData.fillByte, (blockSize + traceData.fillBytes) * traceData.fillMem);
    }
    return mem;
}

static void* cyclicBoundsCheckAllocator(void* p, UInt32 nBytes, SHBMemTraceData& traceData)
{
    SHBMallocLinker* ptr = static_cast<SHBMallocLinker*>(p);
    if (p != 0)
    {
        pthread_mutex_lock(&traceData.cyclicBoundsCheckSync);
        ptr->pNext = 0;
        ptr->pPrev = 0;
        if (traceData.cyclicBoundsCheckFirst == 0)
        {
            traceData.cyclicBoundsCheckFirst = ptr;
            traceData.cyclicBoundsCheckLast = ptr;
        }
        else
        {
            traceData.cyclicBoundsCheckLast->pNext = ptr;
            ptr->pPrev = traceData.cyclicBoundsCheckLast;
            traceData.cyclicBoundsCheckLast = ptr;
        }
        p = boundsCheckAllocator(ptr + 1, nBytes, traceData);
        pthread_mutex_unlock(&traceData.cyclicBoundsCheckSync);
    }
    return p;
}

static void* cyclicBoundsCheckDeallocator(void* p, SHBMemTraceData& traceData)
{
    if (p != 0)
    {
        pthread_mutex_lock(&traceData.cyclicBoundsCheckSync);
        SHBMallocLinker* ptr = static_cast<SHBMallocLinker*>(boundsCheckDeallocator(p, traceData)) - 1;
        if (traceData.cyclicBoundsCheckLast != 0 && traceData.cyclicBoundsCheckFirst != 0 && ptr->pNext == 0 &&
            ptr->pPrev == 0)
        {
            HBError::fatalError(0, "duplicated free");
        }
        if (ptr->pNext != 0)
        {
            ptr->pNext->pPrev = ptr->pPrev;
        }
        else
        {
            traceData.cyclicBoundsCheckLast = ptr->pPrev;
        }
        if (ptr->pPrev != 0)
        {
            ptr->pPrev->pNext = ptr->pNext;
        }
        else
        {
            traceData.cyclicBoundsCheckFirst = ptr->pNext;
        }
        ptr->pNext = 0;
        ptr->pPrev = 0;
        p = ptr;
        pthread_mutex_unlock(&traceData.cyclicBoundsCheckSync);
    }
    return p;
}

static SHBMemTraceData* initMemTraceData()
{
    SHBMemTraceData* p = spMemTraceData;
    if (p == 0)
    {
        spMemTraceData = &sMemTraceData;
        p = &sMemTraceData;
        p->allocatedBytes = 0;
        p->traceLevel = HBStartupOptions::getMemoryTraceLevel();
        p->additionalBytes = 0;
        p->fillBytes = 0;
        p->allocator = 0;
        p->deallocator = 0;
        p->fillMem = 0;
        p->fillByte = 0xcd;
        if (p->traceLevel != HBStartupOptions::NoMemTrace)
        {
            p->startTag = 0xabbaaffe;
            p->endTag = 0xdeadbeef;
            p->additionalBytes = sizeof(UInt32);
            p->fillBytes = sizeof(UInt32);
            p->allocator = countBytesAllocator;
            p->deallocator = countBytesDeallocator;
            if ((p->traceLevel & HBStartupOptions::BoundsCheck) != 0)
            {
                p->additionalBytes = 3 * sizeof(UInt32);
                p->fillBytes = 3 * sizeof(UInt32);
                p->allocator = boundsCheckAllocator;
                p->deallocator = boundsCheckDeallocator;
            }
            if ((p->traceLevel & HBStartupOptions::CyclicBoundsCheck) != 0)
            {
                p->additionalBytes = 3 * sizeof(UInt32) + sizeof(SHBMallocLinker);
                p->fillBytes = 3 * sizeof(UInt32);
                p->allocator = cyclicBoundsCheckAllocator;
                p->deallocator = cyclicBoundsCheckDeallocator;
            }
            if ((p->traceLevel & HBStartupOptions::FillFreeBlocks) != 0)
            {
                p->fillMem = 1;
            }
        }
    }
    return p;
}

typedef SHBMemTraceData* (*startupMemTraceData)();

static THBStartupCaller<startupMemTraceData> const sStartupCaller(initMemTraceData);

void* HBMemory::alloc(size_t n)
{
    void* pAllocated = 0;
    errno = 0;
    if (n != 0)
    {
        SHBMemTraceData* pTraceData = spMemTraceData;
        if (pTraceData == 0)
        {
            pTraceData = initMemTraceData();
        }
        pAllocated = malloc(n + pTraceData->additionalBytes);
        if (pTraceData->allocator != 0)
        {
            pAllocated = pTraceData->allocator(pAllocated, n, *pTraceData);
        }
    }
    return pAllocated;
}

void HBMemory::release(void* p)
{
    if (p != 0)
    {
        SHBMemTraceData* pTraceData = spMemTraceData;
        if (pTraceData == 0)
        {
            pTraceData = initMemTraceData();
        }
        if (pTraceData->deallocator != 0)
        {
            p = pTraceData->deallocator(p, *pTraceData);
        }
        free(p);
    }
}

void HBMemory::release(void* p, size_t)
{
    if (p != 0)
    {
        SHBMemTraceData* pTraceData = spMemTraceData;
        if (pTraceData == 0)
        {
            pTraceData = initMemTraceData();
        }
        if (pTraceData->deallocator != 0)
        {
            p = pTraceData->deallocator(p, *pTraceData);
        }
        free(p);
    }
}

std::nothrow_t const std::nothrow = {};

static void* checkedAlloc(size_t n)
{
    void* p = HBMemory::alloc(n);
    if (p == 0 && n != 0)
    {
        {
            CHBString filePath("/dev/shmem");
            CHBString fileExt("ass");
            CHBString reason;
            reason.format("failed to allocate %u bytes", n);
            HBBacktrace::doBacktrace(reason, filePath, fileExt);
        }
        HBError::criticalError(0, "failed to allocate %u bytes", n);
    }
    return p;
}

void* operator new(size_t n)
{
    return checkedAlloc(n);
}

void* operator new(size_t n, std::nothrow_t const&)
{
    return HBMemory::alloc(n);
}

void* operator new[](size_t n)
{
    return checkedAlloc(n);
}

void* operator new[](size_t n, std::nothrow_t const&)
{
    return HBMemory::alloc(n);
}

void operator delete(void* p)
{
    HBMemory::release(p);
}

void operator delete(void* p, std::nothrow_t const&)
{
    HBMemory::release(p);
}

void operator delete[](void* p)
{
    HBMemory::release(p);
}

void operator delete[](void* p, std::nothrow_t const&)
{
    HBMemory::release(p);
}
