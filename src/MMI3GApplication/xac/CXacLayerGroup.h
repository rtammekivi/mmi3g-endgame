#ifndef CXACLAYERGROUP_H
#define CXACLAYERGROUP_H

#pragma interface

#include "CXacDataBlock.h"
#include "CHeapObject.h"

void *operator new(unsigned, void *memory) throw();

struct SXacLayerGroupEntry {
    int isFree() const { return !m_pointer.m_object || m_pointer.m_object->isFree(); }
    SXacLayerGroupEntry(int offset, int size, int feature);

    int m_offset;
    int m_size;
    UInt16 m_feature;
    CHeapObjectBasePointer m_pointer;
};

class CXacLayerGroup : public CHeapObject {
public:
    enum { Type = 35, HeaderSize = 24, EntrySize = 16 };

    CXacLayerGroup(CXacDb *database, CHeapObjectBasePointer *pointer, int group, int layer, UInt16 featureAmount);
    virtual ~CXacLayerGroup();
    virtual int isFree();
    static void *operator new(unsigned size, CHeapManagement *management, unsigned additional) throw()
        __asm__("FUN_080b7314");
    static void operator delete(void *memory) __asm__("FUN_080b6afc");
    static CXacLayerGroup *create(CXacDb *database, CHeapObjectBasePointer *pointer, int group, int layer,
                                  int featureAmount) __asm__("FUN_08cf0efc");
    static int getAdditionalSize(int featureAmount) __asm__("FUN_08cf0ea0") __attribute__((const));
    int getFeatureAmount() const __asm__("FUN_08cf1804");
    int checkIsFree() __asm__("FUN_08cf12b4");
    void initialize(CHeapJobBase *job) __asm__("FUN_08cf10d4");
    bool recoverPointers(int offset) __asm__("FUN_08cf1250");
    void resetPointers() __asm__("FUN_08cf1364");
    void moveObject(CXacLayerGroup *target) __asm__("FUN_08cf13b8");
    SXacLayerGroupEntry *find(SXacLayerGroupEntry *entries, UInt16 feature) __asm__("FUN_08cf143c");
    CXacDataBlockPointer getBlock(int feature, Bool loadAndWait) __asm__("FUN_08cf1514");
    CXacDataBlockPointer getNames(int feature, Bool loadAndWait) __asm__("FUN_08cf1638");

    CXacDb *m_database;
    UInt16 m_group;
    UInt16 m_layer;
    UInt16 m_featureAmount;
    SXacLayerGroupEntry *m_blocks;
    SXacLayerGroupEntry *m_names;
    int m_48;
};

class CXacLayerGroupPointer : public CHeapObjectPointerBase {
public:
    CXacLayerGroupPointer();
    CXacLayerGroupPointer(const CXacLayerGroupPointer &other) : CHeapObjectPointerBase(other) {}
    CXacLayerGroupPointer(CHeapObjectBasePointer *pointer);
    CXacLayerGroupPointer(CHeapObjectBasePointer *pointer, CHeapObjectLoader *loader, CHeapJobQueue *queue,
                          void *context);
    CXacLayerGroupPointer &operator=(const CXacLayerGroupPointer &other) __asm__("FUN_08cc4914");
    Bool isValid() const { return m_object != 0; }
    CXacLayerGroup *get() const __asm__("FUN_08234282");
};

class CXacLayerGroupLoader : public CHeapObjectLoader {
public:
    CXacLayerGroupLoader(CXacDb *database, int group, int layer, int featureAmount);
    virtual bool load(CHeapObjectBasePointer *pointer, void *context);
    virtual CHeapManagement *getManagement();
    Bool loadObject(CHeapObjectBasePointer *pointer, void *context) __asm__("FUN_08cf106c");

    CXacDb *m_database;
    int m_group;
    int m_layer;
    int m_featureAmount;
};

#endif
