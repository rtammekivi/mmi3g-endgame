#ifndef CXACFILEJOB_H
#define CXACFILEJOB_H

#pragma interface

#include "CHeapJob.h"
#include "CHeapManagement.h"
#include "CGnTrace.h"

typedef int Bool;
typedef unsigned UInt32;
typedef long long Int64;
typedef unsigned long long UInt64;

enum { MaximumPathSize = 260 };

class CXacFileJob;

class CXacHeapFileLoader {
public:
    virtual bool load(CXacFileJob *job) = 0;
    virtual int getSize(const char *name) = 0;
    virtual void getDirectory(char *directory, int size) = 0;
};

class CXacFileJob : public CHeapJob {
public:
    enum { NameSize = 30 };

    CXacFileJob();
    virtual ~CXacFileJob();
    virtual void start();
    virtual void invalidateDataBuffer();
    virtual void onData(const void *data, UInt64 offset, UInt32 size);
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    static void operator delete(void *memory) __asm__("FUN_0807e414");
    static CXacFileJob *create(CXacHeapFileLoader *loader, const char *name, UInt64 offset, UInt32 size, void *memory)
        __asm__("FUN_08cf50f0");
    static Bool readFromFile(CXacHeapFileLoader *loader, CHeapJobQueue *queue, const char *name, UInt32 size,
                             UInt64 offset, void *memory) __asm__("FUN_08cf5170");
    void initialize(int jobId, CXacHeapFileLoader *loader, int isFree) __asm__("FUN_08cf4d4c");
    void startLoading() __asm__("FUN_08cf4e7c");
    void addData(const void *data, UInt64 offset, UInt32 size) __asm__("FUN_08cf4f54");
    void handleJobFail(int error) __asm__("FUN_08cf4de0");

    CXacHeapFileLoader *m_loader;
    void *m_memory;
    UInt64 m_offset;
    UInt32 m_size;
    char m_name[NameSize];
    UInt32 m_loadedSize;
    int m_264;
};

class IXacFileJobFactory {
public:
    virtual CHeapJobBase *createJob() = 0;
};

class CHeapFileJobPool {
public:
    CHeapFileJobPool(int amount, int reserve, IXacFileJobFactory *factory);
    virtual ~CHeapFileJobPool();

    char m_state[48];
};

class CXacFileJobPool : public CHeapFileJobPool, public IXacFileJobFactory {
public:
    CXacFileJobPool(int amount, int reserve);
    virtual ~CXacFileJobPool();
    virtual CHeapJobBase *createJob();
    static CHeapJobBase *createFileJob() __asm__("FUN_08cf5324");
    CXacFileJobPool *getPool() __asm__("FUN_08cf5078");
    CXacFileJob *getJob(CXacHeapFileLoader *loader) __asm__("FUN_08cf50c4");
};

extern CXacFileJobPool xacFileJobs __asm__("d_09d0b40c");

#endif
