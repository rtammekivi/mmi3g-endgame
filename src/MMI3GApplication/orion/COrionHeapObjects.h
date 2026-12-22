#ifndef CORIONHEAPOBJECTS_H
#define CORIONHEAPOBJECTS_H

#pragma interface

#include "CHeapObject.h"
#include "CHeapObjectBasePointer.h"
#include "CHeapManagement.h"
#include "CHeapJobBase.h"
#include "CGnTrace.h"

typedef int Bool;
typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef unsigned UInt32;
typedef unsigned long long UInt64;

class CHeapObjectPointerBase {
public:
    CHeapObjectPointerBase() : m_object(0) {}
    CHeapObjectPointerBase(CHeapObjectBasePointer *pointer);
    CHeapObjectPointerBase(CHeapObjectBasePointer *pointer, CHeapObjectLoader *loader, CHeapJobQueue *queue,
                           void *context);
    ~CHeapObjectPointerBase();
    void assign(const CHeapObjectPointerBase &other) __asm__("FUN_08cc4914");

    CHeapObject *m_object;
};

template <class TObject>
class CHeapObjectPointer : public CHeapObjectPointerBase {
public:
    CHeapObjectPointer() {}
    CHeapObjectPointer(CHeapObjectBasePointer *pointer) : CHeapObjectPointerBase(pointer) {}
    CHeapObjectPointer(CHeapObjectBasePointer *pointer, CHeapObjectLoader *loader, CHeapJobQueue *queue,
                       void *context)
        : CHeapObjectPointerBase(pointer, loader, queue, context)
    {
    }
    CHeapObjectPointer &operator=(const CHeapObjectPointer &other)
    {
        assign(other);
        return *this;
    }
    TObject *operator->() const { return static_cast<TObject *>(m_object); }
    TObject *get() const { return static_cast<TObject *>(m_object); }
    Bool isNull() const { return m_object == 0; }
};

class CHeapLoadableMemoryPointer;
class COrionContainerObject;
class COrionDatabase;
class COrionIndex;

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

class COrionContainerObject : public CHeapObject {
public:
    enum { Type = 40 };

    COrionContainerObject(COrionDatabase &database, COrionIndex *parent, CHeapObjectBasePointer *basePointer);
    static Bool create(CHeapLoadableMemoryPointer &memory, COrionDatabase &database, COrionIndex *parent,
                       CHeapObjectBasePointer *basePointer, COrionContainerObject *&object) __asm__("FUN_08cea818");
    virtual ~COrionContainerObject();
    virtual void getDescription(char *description);
    static void operator delete(void *memory) __asm__("FUN_080b6afc");

    COrionDatabase *m_database;
    COrionIndex *m_parent;
    char m_data[8];
};

class COrionIndexLoader : public CHeapObjectLoader {
public:
    virtual bool load(CHeapObjectBasePointer *pointer, void *context);
    virtual CHeapManagement *getManagement();
};

class COrionContainerLoader : public CHeapObjectLoader {
public:
    virtual bool load(CHeapObjectBasePointer *pointer, void *context);
    virtual CHeapManagement *getManagement();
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
    char m_2c[8];
    SOrionIndexChild m_index;
};

#endif
