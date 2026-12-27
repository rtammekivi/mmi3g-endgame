#ifndef CORIONHEAPOBJECTS_H
#define CORIONHEAPOBJECTS_H

#pragma interface

#include "CHeapObject.h"
#include "CHeapObjectBasePointer.h"
#include "CHeapTypedPointer.h"
#include "CHeapManagement.h"
#include "CHeapJobBase.h"
#include "CGnTrace.h"
#include "CMutex.h"

typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef unsigned UInt32;
typedef unsigned long long UInt64;

class CHeapLoadableMemoryPointer;
class COrionContainerObject;
class COrionDatabase;
class COrionIndex;
struct SOrionContainerContents;

typedef CHeapObjectPointer<COrionIndex> COrionIndexPointer;
typedef CHeapObjectPointer<COrionContainerObject> COrionContainerPointer;

struct SOrionDatabaseVersion {
    UInt8 m_major;
    UInt8 m_minor;
    UInt16 m_revision;
};

struct SOrionDatabaseIndex {
    char m_identification[16];
    UInt32 m_size;
    SOrionDatabaseVersion m_version;
    UInt8 m_kind;
    UInt8 m_amountShift;
    UInt16 m_smallAmount;
    UInt32 m_largeAmount;
};

class COrionBasePointer : public CHeapObjectBasePointer {
public:
    COrionBasePointer();
};

struct SOrionIndexChild {
    SOrionIndexChild()
    {
        m_offset = 0;
        m_size = 0;
    }
    static void *operator new(unsigned size, void *memory) { return memory; }

    UInt64 m_offset;
    UInt32 m_size;
    COrionBasePointer m_pointer;
};

struct SOrionLoadContext {
    SOrionLoadContext(SOrionIndexChild *child, COrionIndex *parent) : m_child(child), m_parent(parent) {}

    SOrionIndexChild *m_child;
    COrionIndex *m_parent;
};

class IOrionContainerVisitor {
public:
    virtual ~IOrionContainerVisitor();
    virtual void visit(UInt64 container) = 0;
};

class COrionIndex : public CHeapObject {
public:
    enum { Type = 39 };
    enum { Kind_Index = 1, Kind_Container = 2 };

    COrionIndex(COrionDatabase &database, COrionIndex *parent, CHeapObjectBasePointer *basePointer);
    virtual ~COrionIndex();
    virtual int isFree();
    virtual void getDescription(char *description);
    static void *operator new(unsigned size, CHeapManagement *management, unsigned additional) throw()
        __asm__("FUN_080b7314");
    static void operator delete(void *memory) __asm__("FUN_080b6afc");
    static Bool create(SOrionDatabaseIndex &databaseIndex, COrionDatabase &database, COrionIndex *parent,
                       CHeapObjectBasePointer *basePointer, COrionIndex *&index) __asm__("FUN_08ce1688");
    Bool getContainersInRange(UInt64 from, IOrionContainerVisitor *visitor, UInt64 to) __asm__("FUN_08ce1a1c");
    Bool getContainer(UInt64 container, COrionContainerPointer &pointer, Bool wait) __asm__("FUN_08ce1bfc");

    COrionDatabase *m_database;
    COrionIndex *m_parent;
    int m_childAmount;
    UInt8 m_kind;
    UInt32 m_amount;
    UInt64 *m_offsets;
    SOrionIndexChild *m_children;
};

class COrionIndexLoader : public CHeapObjectLoader {
public:
    virtual int load(CHeapObjectBasePointer *pointer, void *context);
    virtual CHeapManagement *getManagement();
};

class COrionContainerLoader : public CHeapObjectLoader {
public:
    virtual int load(CHeapObjectBasePointer *pointer, void *context);
    virtual CHeapManagement *getManagement();
};

class CSqueezer {
public:
    UInt32 uncompress(const UInt8 *source, UInt32 size, UInt32 &uncompressedSize, UInt8 *target, UInt32 targetSize)
        __asm__("FUN_0924b384");
};

class COrionDatabase {
public:
    Bool getContainersInRange(UInt64 from, IOrionContainerVisitor *visitor, UInt64 to) __asm__("FUN_08ce09f0");
    Bool getContainer(UInt64 container, COrionContainerPointer &pointer, Bool wait) __asm__("FUN_08ce0a78");

    char m_0[28];
    CHeapManagement *m_management;
    CHeapManagement *m_loadManagement;
    COrionIndexLoader m_indexLoader;
    COrionContainerLoader m_containerLoader;
    SOrionContainerContents *m_contents;
    char m_30[4];
    SOrionIndexChild m_index;
    CSqueezer *m_squeezer;
    CMutex m_squeezerMutex;
};

#endif
