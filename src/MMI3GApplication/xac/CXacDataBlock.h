#ifndef CXACDATABLOCK_H
#define CXACDATABLOCK_H

#pragma interface

#include "CHeapManagement.h"
#include "CXacFileJob.h"
#include "CHeapObjectPointer.h"
#include "CGnTrace.h"

typedef unsigned char UInt8;
typedef unsigned short UInt16;

class CXacDb;

enum EXacSubType { XacBlock = 0, XacNames = 1, XacIndex = 2, XacMultiBlockNames = 13, XacMultiLayer1 = 14 };

struct SXacComponent {
    int m_feature;
    const char *m_data;
};

class CXacDataBlock : public CHeapObject {
public:
    enum { Type = 35 };

    CXacDataBlock(CXacDb *database, int subType, CHeapObjectBasePointer *pointer, int size, UInt16 featureAmount);
    virtual ~CXacDataBlock();
    static void *operator new(unsigned size, CHeapManagement *management, unsigned additional) throw()
        __asm__("FUN_080b7314");
    static void operator delete(void *memory) __asm__("FUN_080b6afc");
    static unsigned long getAdditionalSize(UInt16 featureAmount, int subType) __asm__("FUN_08cf461c");
    static const char *skipBlocks(const char *data, int amount) __asm__("FUN_08cf46a8");
    void *getData() __asm__("FUN_08234272");
    void moveObject(CXacDataBlock *target) __asm__("FUN_08cf46f0");
    void buildTable() __asm__("FUN_08cf4730");
    void printTable() __asm__("FUN_08cf496c");
    const char *getComponent(int kind, UInt16 feature) __asm__("FUN_08cf4a54");

    CXacDb *m_database;
    int m_subType;
    int m_dataSize;
    char *m_data;
    UInt16 m_featureAmount;
    UInt16 m_blockAmount;
    UInt16 m_nameAmount;
    SXacComponent *m_table;
};

class CXacDataBlockPointer : public CHeapObjectPointerBase {
public:
    CXacDataBlockPointer();
    CXacDataBlockPointer(CHeapObjectBasePointer *pointer);
    CXacDataBlockPointer(CHeapObjectBasePointer *pointer, CHeapObjectLoader *loader, CHeapJobQueue *queue,
                         void *context);
};

class CXacDataBlockLoader : public CHeapObjectLoader {
public:
    CXacDataBlockLoader(CXacDb *database, const char *fileName, int offset, int size, int subType,
                        UInt16 featureAmount);
    virtual bool load(CHeapObjectBasePointer *pointer, void *context);
    virtual CHeapManagement *getManagement();

    Bool loadObject(CHeapObjectBasePointer *pointer, void *context) __asm__("FUN_08cf41b8");

    CXacDb *m_database;
    const char *m_fileName;
    int m_offset;
    int m_size;
    int m_subType;
    UInt16 m_featureAmount;
};

#endif
