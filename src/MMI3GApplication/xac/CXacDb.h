#ifndef CXACDB_H
#define CXACDB_H

#pragma interface

#include "CXacLayerGroup.h"

class CXacFe;

class CXacFePointer : public CHeapObjectPointerBase {
public:
    CXacFePointer();
    CXacFePointer(CHeapObjectBasePointer *pointer);
    CXacFePointer(CHeapObjectBasePointer *pointer, CHeapObjectLoader *loader, CHeapJobQueue *queue, void *context);
    CXacFePointer &operator=(const CXacFePointer &other) __asm__("FUN_08cc4914");
    Bool isValid() const { return m_object != 0; }
    CXacFe *get() const __asm__("FUN_08234262");
};

struct SXacFileRange {
    int m_offset;
    int m_size;
};

struct SXacFeatureLayer {
    UInt16 m_blockAmount;
    UInt16 m_firstBlock;
    SXacFileRange m_blocks;
    SXacFileRange m_names;
    SXacFileRange m_index;
};

struct SXacFeature {
    enum { LayerAmount = 4 };

    SXacFeature();

    SXacFeatureLayer m_layers[LayerAmount];
    int m_bounds[4];
    int m_featureGroup;
    int m_level3Group;
    CHeapObjectBasePointer m_pointer;
};

struct SXacFeatureGroup {
    CHeapObjectBasePointer m_places;
    CHeapObjectBasePointer m_poi;
    CHeapObjectBasePointer m_postalCodes;
};

struct SXacGroupLayer {
    CHeapObjectBasePointer m_blocks;
    CHeapObjectBasePointer m_level1;
    CHeapObjectBasePointer m_layerGroup;
};

struct SXacLevel3Group {
    int m_featureAmount;
    SXacGroupLayer m_layers[2];
};

struct SXacGridFeature {
    int m_feature;
    int m_amount;
};

struct SXacGridNeighbours {
    enum { Amount = 9 };

    SXacGridFeature m_features[Amount];
};

class CXacBuffer {
public:
    CXacBuffer(unsigned size);
    ~CXacBuffer();
    Bool resize(unsigned size) __asm__("FUN_0924b5a0");
    unsigned getSize() const __asm__("FUN_0924b5f8");
    char *getData() const __asm__("FUN_0924b5fc");

    char *m_data;
    unsigned m_size;
};

class CXacGrid {
public:
    CXacGrid();

    int m_minX;
    int m_minY;
    int m_maxX;
    int m_maxY;
    int m_columns;
    int m_rows;
    int m_cellWidth;
    int m_cellHeight;
    int m_lastCell;
    int m_currentCell;
    SXacGridNeighbours m_neighbours;
    CMutex m_mutex;
};

class CXacDb : public CHeapObject, public CHeapObjectLoader {
public:
    enum { Type = 32, SectionAmount = 8 };

    CXacDb(void *header, int featureAmount, int blockAmount, CHeapManagement *heap, CXacHeapFileLoader *fileLoader);
    virtual ~CXacDb();
    virtual int isFree();
    virtual void onRemove();
    virtual void getDescription(char *description);
    virtual CHeapManagement *getManagement();
    virtual int load(CHeapObjectBasePointer *pointer, void *context);
    static void *operator new(unsigned size, CHeapManagement *management, unsigned additional) throw()
        __asm__("FUN_080b7314");
    static void operator delete(void *memory) __asm__("FUN_080b6afc");
    void shrinkTo(unsigned size, CHeapManagement *management) __asm__("FUN_080b744c");
    static CXacDb *create(CHeapManagement *heap, CXacHeapFileLoader *fileLoader) __asm__("FUN_08cf4014");
    static int getAdditionalSize(int featureAmount, int blockAmount, int featureGroupAmount, int level3GroupAmount)
        __asm__("FUN_08cf186c");
    const char *getFileName() const __asm__("FUN_08235f60");
    CXacHeapFileLoader *getFileLoader() const __asm__("FUN_08cf0e50");
    void countMove() __asm__("FUN_08cf455a");
    SXacGridNeighbours getFeAtGeoPos(int x, int y) __asm__("FUN_08cf1904");
    Bool findSections(void *header) __asm__("FUN_08cf1d8c");
    Bool recoverPointers(int offset) __asm__("FUN_08cf1e84");
    CXacFePointer getFe(int feature, Bool loadAndWait) __asm__("FUN_08cf20ac");
    void getBlockInfoOfFeLayer(int feature, int layer, int &firstBlock, int &blockAmount) __asm__("FUN_08cf2170");
    void getFeNumberAndLayerOfBlockNumber(int block, int &feature, int &layer) __asm__("FUN_08cf2230");
    int getLevel3GroupOfFe(int feature) __asm__("FUN_08cf22fc");
    CXacDataBlockPointer getGlobalPlaces(int group, Bool loadAndWait) __asm__("FUN_08cf2394");
    CXacDataBlockPointer getGlobalPoi(int group, Bool loadAndWait) __asm__("FUN_08cf24c0");
    CXacDataBlockPointer getGlobalPostalCodes(int group, Bool loadAndWait) __asm__("FUN_08cf25ec");
    CXacDataBlockPointer getGlobalBlock(int group, int layer, Bool loadAndWait) __asm__("FUN_08cf271c");
    CXacDataBlockPointer getGlobalLevel1(int group, int layer, Bool loadAndWait) __asm__("FUN_08cf28b8");
    CXacLayerGroupPointer getLayerGroup(int group, int layer, Bool loadAndWait) __asm__("FUN_08cf2a5c");
    void destroyPointers() __asm__("FUN_08cf2c18");
    Bool loadObject(CHeapObjectBasePointer *pointer, int feature) __asm__("FUN_08cf2ec8");
    Bool checkIsFree() __asm__("FUN_08cf2fb8");
    void describe(char *description) __asm__("FUN_08cf3160");
    Bool initFeTable() __asm__("FUN_08cf31f8");

    CHeapManagement *m_heap;
    CXacHeapFileLoader *m_fileLoader;
    char m_name[MaximumPathSize];
    Bool m_isValid;
    int m_moveAmount;
    int m_sections[SectionAmount];
    short m_featureEntrySize;
    UInt16 m_featureGroupAmount;
    UInt16 m_level3GroupAmount;
    UInt16 m_featureAmount;
    SXacFeature *m_features;
    int m_blockAmount;
    UInt16 *m_blockFeatures;
    SXacFeatureGroup *m_featureGroups;
    SXacLevel3Group *m_level3Groups;
    Bool m_hasLayerGroups;
    CXacGrid m_grid;
};

#endif
