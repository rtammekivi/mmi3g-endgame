#ifndef CSOARTERRAIN_H
#define CSOARTERRAIN_H

#pragma interface

#include "CHeapManagement.h"
#include "CHeapObjectPointer.h"
#include "CGnTrace.h"

typedef unsigned char UInt8;
typedef unsigned UInt32;
typedef unsigned long long UInt64;

struct SSoarVersion {
    UInt8 m_major;
    UInt8 m_minor;
};

struct SSoarTileRange {
    UInt32 m_levelCount;
    int m_minX;
    int m_maxX;
    int m_minY;
    int m_maxY;
};

class CSoarTerrainHeader {
public:
    CSoarTerrainHeader();
    bool isValid(const SSoarVersion &version) const __asm__("FUN_08cf03b0");
    UInt64 getDataOffset() const { return m_dataOffset; }

    int m_size;
    char m_magic[12];
    SSoarVersion m_version;
    int m_20;
    int m_24;
    UInt64 m_28;
    UInt64 m_dataOffset;
    double m_resolution;
    UInt32 m_width;
    UInt32 m_height;
    UInt32 m_exponent;
    SSoarTileRange m_range;
};

class CFileRange {
public:
    CFileRange(UInt32 type, UInt64 offset, UInt64 size);
    ~CFileRange();

    UInt32 m_type;
    UInt64 m_offset;
    UInt64 m_size;
};

class CSoarTerrainContainer : public CHeapObject {
public:
    enum { Type = 37, RangeType = 20 };

    CSoarTerrainContainer(CHeapObjectBasePointer *basePointer, UInt64 offset, UInt64 size);
    virtual ~CSoarTerrainContainer();
    static void *operator new(unsigned size, CHeapManagement *management, unsigned additional) throw()
        __asm__("FUN_080b7314");
    static void operator delete(void *memory) __asm__("FUN_080b6afc");

    CFileRange m_range;
};

typedef CHeapObjectPointer<CSoarTerrainContainer> CSoarTerrainContainerPointer;

class CHeapSingleFileJob;

class IHeapSingleFileLoader {
public:
    virtual ~IHeapSingleFileLoader();
    virtual void slot2() = 0;
    virtual bool isLoadable(UInt64 offset, UInt32 size) = 0;
};

CHeapJobBase *createSingleFileJob(IHeapSingleFileLoader *loader, UInt64 offset, UInt32 size, void *memory)
    __asm__("FUN_08cc4630");

class CSoarEntryPointer : public CHeapObjectBasePointer {
public:
    CSoarEntryPointer();
    ~CSoarEntryPointer();

    Bool isLoadingLocked()
    {
        lock();
        Bool result = m_loadJobId != 0;
        unlock();
        return result;
    }
};

struct SSoarTerrainEntry {
    UInt64 m_index;
    CSoarEntryPointer m_pointer;
};

class CSoarTerrain;

typedef CHeapObjectPointer<CSoarTerrain> CSoarTerrainPointer;

class CSoarTerrain : public CHeapObject, public CHeapObjectLoader {
public:
    enum { Type = 36, EntryAmount = 256, SampleAmount = 0x2000 };

    CSoarTerrain(CHeapManagement &heap, IHeapSingleFileLoader &loader, const CSoarTerrainHeader &header);
    virtual ~CSoarTerrain();
    static void *operator new(unsigned size, CHeapManagement *management, unsigned additional) throw()
        __asm__("FUN_080b7314");
    static void operator delete(void *memory) __asm__("FUN_080b6afc");
    static Bool create(CHeapManagement &heap, IHeapSingleFileLoader &loader, const CSoarTerrainHeader &header,
                       CSoarTerrainPointer &pointer) __asm__("FUN_08cf05d8");
    virtual bool load(CHeapObjectBasePointer *pointer, void *context);
    virtual CHeapManagement *getManagement();
    Bool loadObject(CHeapObjectBasePointer *pointer, void *context) __asm__("FUN_08cf06b8");
    Bool initialize() __asm__("FUN_08cf092c");
    CSoarTerrainContainerPointer getContainer(UInt64 index) __asm__("FUN_08cf093c");

    CHeapManagement *m_heap;
    IHeapSingleFileLoader *m_loader;
    UInt32 m_sampleAmount;
    SSoarTerrainEntry m_entries[EntryAmount];
    CSoarTerrainHeader m_header;
};

#endif
