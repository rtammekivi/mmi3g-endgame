#ifndef CLITPOITILEDB_H
#define CLITPOITILEDB_H

#include "CISLitDatabaseIterator.h"
#include "CLitPoiTileSubDirectory.h"

#pragma interface

struct TLitPoint {
    int m_x;
    int m_y;
};

struct TLitRectangle {
    TLitPoint m_lower;
    TLitPoint m_upper;
};

struct CLitPoiLayer {
    unsigned short m_maxScale;
    unsigned short m_typeAmount;
    unsigned short m_styleAmount;
    const unsigned short *m_styles;
    CISLitLocation m_location;
    TLitRectangle m_boundRect;
};

struct CLitPoiType {
    unsigned short m_type;
    unsigned short m_maxScale;
    unsigned short m_layer;
    unsigned short m_iconAmount;
    char m_priority;
    CISLitLocation m_nameLocation;
    short m_nameLength;
};

class CLitPoiTileDbPointer;

class CLitPoiTileDb : public CHeapObject {
public:
    CLitPoiTileDb(CISLitDatabaseIterator &iterator, unsigned tileAmount, unsigned subDirectoryAmount, unsigned layerAmount,
                  unsigned typeAmount, const char *styles, unsigned stylesSize, const CISLitLocation &header);
    virtual ~CLitPoiTileDb();
    virtual void getDescription(char *description) __asm__("FUN_08cdd4ec");

    static CLitPoiTileDbPointer create(CISLitDatabase *database, CHeapManagement *management) __asm__("FUN_08cde808");
    int getNumberOfLayers() const __asm__("FUN_08c9c720");
    int getMaxScaleOfType(int type) const __asm__("FUN_08cdd528");
    int findType(int type) const __asm__("FUN_08cdd56c");
    int getPriorityOfType(int type) const __asm__("FUN_08cdd598");
    int isEmptyLayer(unsigned layerIndex) const __asm__("FUN_08cdd5cc");
    int getMaxScaleOfLayer(unsigned short layerIndex) const __asm__("FUN_08cdd5fc");
    void getBoundRectOfLayer(unsigned short layerIndex, TLitRectangle &outBoundRect) const __asm__("FUN_08cdd6ac");
    int getTypesOfLayer(unsigned short layerIndex, unsigned maxTypes, unsigned short *outTypes, unsigned short startAtIndex) const
        __asm__("FUN_08cdd75c");
    int getNumberOfStylesOfLayer(unsigned short layerIndex) const __asm__("FUN_08cdd888");
    const unsigned short *getStylesOfLayer(unsigned short layerIndex) const __asm__("FUN_08cdd938");
    int getTilesInRect(unsigned layerIndex, const TLitRectangle &rect, CISLitDatabaseIterator &iterator, unsigned startAt,
                       unsigned short maxTiles, int *outBlocks, TLitRectangle *outRects, short *outIndices, short *outAmounts) const
        __asm__("FUN_08cddd1c");
    CLitPoiTilePointer getTile(int blockIndex, CISLitDatabaseIterator &iterator, CHeapManagement &management) __asm__("FUN_08cdeb70");
    CLitPoiTilePointer getLoadedTile(unsigned tileNumber) const __asm__("FUN_08cdedf0");

    CISLitLocation m_header;
    int m_id;
    unsigned m_firstTile;
    unsigned m_tileAmount;
    int m_isEncoded;
    int m_52;
    CISLitLocation m_nameLocation;
    short m_nameLength;
    TLitRectangle m_boundRect;
    unsigned short m_subDirectoryAmount;
    CHeapObjectBasePointer *m_subDirectories;
    unsigned short mNumberOfLayers;
    CLitPoiLayer *mLayers;
    unsigned short m_numberOfTypes;
    CLitPoiType *m_types;
};

class CLitPoiTileDbPointer : public CHeapObjectPointer {
public:
    CLitPoiTileDbPointer();
    CLitPoiTileDbPointer(const CLitPoiTileDbPointer &other);
};

int collectLitPoiTiles(const TLitRectangle &rect, CISLitDatabaseIterator &iterator, const CISLitLocation &first, const CISLitLocation &last,
                       unsigned &startAt, unsigned short maxTiles, int *outBlocks, TLitRectangle *outRects, short *outIndices,
                       short *outAmounts) __asm__("FUN_08cdd9e4");

#endif
