#ifndef CXACFE_H
#define CXACFE_H

#pragma interface

#include "CXacDb.h"

class CXacBasePointer : public CHeapObjectBasePointer {
public:
    CXacBasePointer();
    ~CXacBasePointer();
};

struct SXacFeEntry {
    SXacFeEntry();
    static void *operator new(unsigned, void *memory) throw() { return memory; }

    int m_offset;
    int m_size;
    CXacBasePointer m_pointer;
};

class CXacFe : public CHeapObject {
public:
    enum { Type = 34, EntryAmount = 8 };

    CXacFe(CXacDb *database, SXacFeature *feature);
    virtual ~CXacFe();
    virtual int isFree() __asm__("FUN_08cf57ac");
    virtual void moveObject(CHeapObject *target) __asm__("FUN_08cf60b4");
    virtual void onLoaded(CHeapJobBase *job) __asm__("FUN_08cf5520");
    virtual void getDescription(char *description);
    static void *operator new(unsigned size, CHeapManagement *management, unsigned additional) throw()
        __asm__("FUN_080b7314");
    static void operator delete(void *memory) __asm__("FUN_080b6afc");
    static CXacFe *create(CXacDb *database, SXacFeature *feature, const char *name, int offset, int size)
        __asm__("FUN_08cf541c");
    Bool recoverPointers(int offset) __asm__("FUN_08cf56d0");
    CXacDataBlockPointer getVectorBlock(int block, Bool loadAndWait) __asm__("FUN_08cf58d8");
    CXacDataBlockPointer getZfnBlock(int layer, Bool loadAndWait) __asm__("FUN_08cf5be4");
    CXacDataBlockPointer getLayer1Blocks(Bool loadAndWait) __asm__("FUN_08cf5d5c");
    CXacDataBlockPointer getLayer0Blocks(Bool loadAndWait) __asm__("FUN_08cf5e0c");
    CXacDataBlockPointer getLayer1Index(Bool loadAndWait) __asm__("FUN_08cf5ebc");
    CXacDataBlockPointer getEntry(int entry, Bool loadAndWait) __asm__("FUN_08cf5f6c");
    void resetPointers() __asm__("FUN_08cf6020");

    CXacDb *m_database;
    SXacFeature *m_feature;
    char m_name[4];
    int m_minX;
    int m_maxX;
    int m_minY;
    int m_maxY;
    int m_56;
    int m_60;
    SXacFeEntry m_entries[EntryAmount];
    SXacFeEntry *m_vectorBlocks;
    int m_lastVectorBlock;
    CXacBasePointer m_zfnBlocks[2];
    CXacBasePointer m_layer0Blocks;
    CXacBasePointer m_layer1Blocks;
    CXacBasePointer m_layer1Index;
};

#endif
