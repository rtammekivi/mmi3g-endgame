#ifndef CORIONJOBS_H
#define CORIONJOBS_H

#pragma interface

#include "CHeapJob.h"
#include "COrionHeapObjects.h"

class CHeapLoadableMemory : public CHeapObject {
public:
    CHeapLoadableMemory(unsigned char type, CHeapObjectBasePointer *basePointer);
    virtual UInt32 getSize() const = 0;
    virtual void *getMemory() = 0;
};

class CHeapLoadableMemoryPointer {
public:
    CHeapLoadableMemoryPointer() : m_object(0) {}
    ~CHeapLoadableMemoryPointer();
    CHeapLoadableMemoryPointer &operator=(const CHeapLoadableMemoryPointer &other) __asm__("FUN_08cc4914");
    CHeapLoadableMemory *operator->() const { return m_object; }

    CHeapLoadableMemory *m_object;
};

Bool createLoadableMemory(UInt32 size, CHeapManagement *management, CHeapManagement *loadManagement,
                          CHeapLoadableMemoryPointer &memory) __asm__("FUN_092536c4");
Bool loadMemory(CHeapLoadableMemory *memory, UInt64 offset, UInt32 size) __asm__("FUN_09253780");

struct SOrionDatabaseContainer {
    char m_identification[16];
    UInt32 m_size;
    SOrionDatabaseVersion m_version;
};

class COrionContainerJob : public CHeapJob {
public:
    COrionContainerJob(COrionDatabase &database, COrionIndex *parent);
    virtual ~COrionContainerJob();
    virtual void start();
    virtual bool waitJob(CMutex *unlockBefore);
    virtual void invalidateDataBuffer();
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    static void operator delete(void *memory) __asm__("FUN_0807e414");
    static Bool create(UInt64 offset, UInt32 size, COrionDatabase &database, COrionIndex *parent,
                       COrionContainerJob *&containerJob) __asm__("FUN_08ce0c00");

    COrionDatabase *m_database;
    COrionIndex *m_parent;
    UInt64 m_offset;
    UInt32 m_size;
    UInt8 m_references;
};

class COrionIndexJob : public CHeapJob {
public:
    COrionIndexJob(COrionDatabase &database, COrionIndex *parent);
    virtual ~COrionIndexJob();
    virtual void start();
    virtual bool waitJob(CMutex *unlockBefore);
    virtual void invalidateDataBuffer();
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    static void operator delete(void *memory) __asm__("FUN_0807e414");
    static Bool create(UInt64 offset, UInt32 size, COrionDatabase &database, COrionIndex *parent,
                       COrionIndexJob *&indexJob) __asm__("FUN_08ce1144");

    COrionDatabase *m_database;
    COrionIndex *m_parent;
    UInt64 m_offset;
    UInt32 m_size;
    UInt8 m_references;
};

#define ORION_VERSION_SUPPORTED(version) \
    ((version).m_major == 1 || (version).m_major == 2 || ((version).m_major == 3 && (version).m_minor <= 5) || \
     ((version).m_major == 4 && (version).m_minor <= 4))

#endif
