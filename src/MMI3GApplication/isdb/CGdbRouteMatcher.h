#ifndef CGDBROUTEMATCHER_H
#define CGDBROUTEMATCHER_H

#pragma interface

#include "CGdb.h"
#include "CGdbConvRouteRefIterator.h"
#include "CGdbRefFinder.h"
#include "CGdbRouteAdministration.h"
#include "CGdbRoutePosition.h"

class CGdbCoordinateRectSet {
public:
    CGdbCoordinateRectSet();

    void clear() __asm__("FUN_08cae8d8");
    void add(long xMin, long yMin, long xMax, long yMax) __asm__("FUN_08cae910");
    void getBounds(long &xMin, long &yMin, long &xMax, long &yMax) const __asm__("FUN_08caebf8");
    int isEmpty() const __asm__("FUN_08cb8a54");

    int m_0[7];
};

struct TGdbTileElement {
    int isPassable() const __asm__("FUN_0924f5ac");
    int getLeft() const __asm__("FUN_08cb3d04");
    int getBottom() const __asm__("FUN_08cb3d08");
    int getRight() const __asm__("FUN_08cb3d0c");
    int getTop() const __asm__("FUN_08cb3d10");

    unsigned char m_form;
    unsigned char m_1[11];
    unsigned short m_pointAmount;
};

class CGdbElementBag : public CHeapObject {
public:
    CGdbElementBag();
    virtual ~CGdbElementBag();

    struct Elements {
        const TGdbBagElement *getElement(int index) const __asm__("FUN_08caabac");
        unsigned short getNumberOfElements() const { return m_numberOfElements; }
        int getFirstLineIndex() const { return m_firstLineIndex; }
        int getFirstAreaIndex() const { return m_firstAreaIndex; }
        int getLastLineIndex() const { return m_lastLineIndex; }

        int m_0;
        unsigned short m_4;
        unsigned short m_numberOfElements;
        int m_8;
        unsigned short m_12;
        unsigned short m_firstLineIndex;
        unsigned short m_firstAreaIndex;
        unsigned short m_18[3];
        unsigned short m_lastLineIndex;
        int m_28;
    };

    Elements m_elements;
};

class CGdbRouteMatcher {
public:
    CGdbRouteMatcher(CGdb *gdb);

    void setVisibleBox(int left, int bottom, int right, int top) __asm__("FUN_08cb75d0");
    void startRouteDrawing(const CRouteIdentifier &identifier, CGdbRouteAdministration &administration,
                           int level, int waitForData) __asm__("FUN_08cb8c24");
    void finishRouteDrawing() __asm__("FUN_08cb8f64");
    void setTile(const CGdbTilePointer &tile, const CGdbElementBagPointer &bag) __asm__("FUN_08cb9040");
    void clearTile() __asm__("FUN_08cb90bc");
    int isVisible(int x1, int y1, int x2, int y2, int margin) const __asm__("FUN_08cb9108");
    int getTileBagAndElement(const CGdbLineRef &reference, CGdbTilePointer &tile, CGdbElementBagPointer &bag,
                             const TGdbBagElement *&element) __asm__("FUN_08cb9168");
    int getElementFromReference(const CGdbLineRef &reference, CGdbRoutePartDescription &part, int isDirectionNeeded)
        __asm__("FUN_08cb9370");
    int findRawRouteElementByCoord(int rawRoutePos, int isMetaRoute, CGdbRoutePartDescription &part)
        __asm__("FUN_08cb9664");
    int clipRoutePart(CGdbRoutePartDescription &part) __asm__("FUN_08cb981c");
    int getEndRoutePart(CGdbRoutePartDescription &part) __asm__("FUN_08cb993c");
    void getElementFromRawRoute(int rawRoutePos, CGdbRoutePartDescription &part) __asm__("FUN_08cb9b78");
    int getCurrentElementInTile(CGdbRoutePartDescription &part) __asm__("FUN_08cb9cb8");
    int getNextRoutePart(CGdbRoutePartDescription &part) __asm__("FUN_08cb9f80");
    int getFirstRoutePart(CGdbRoutePartDescription &part) __asm__("FUN_08cba054");
    int skipRawRouteElementsByCoordBoundings(CGdbRoutePartDescription &part) __asm__("FUN_08cba110");
    int getNextUnconvertedRoutePart(CGdbRoutePartDescription &part) __asm__("FUN_08cba464");
    int getFirstUnconvertedRoutePart(CGdbRoutePartDescription &part) __asm__("FUN_08cba5f0");
    int isRouteComplete()
    {
        int isComplete = 0;
        if (m_iterator.getRoutePointer().isValid())
            isComplete = ((CGdbConvRoute *)m_iterator.getRoutePointer().m_object)->m_isComplete;
        return isComplete;
    }

private:
    CGdb *m_gdb;
    int m_useLastPosition;
    int m_waitForData;
    int m_lastX;
    int m_lastY;
    int m_lastRawPos;
    int m_24;
    unsigned char m_endState;
    int m_startId;
    int m_destinationId;
    CGdbRoutePosition *m_startPosition;
    CGdbRoutePosition *m_endPosition;
    CGdbRoutePosition m_start;
    CGdbRoutePosition m_end;
    CGdbRawRoutePointer m_rawRoute;
    int m_level;
    CGdbConvRouteRefIterator m_iterator;
    CGdbCoordinateRectSet m_convertedTiles;
    CGdbCoordinateRectSet m_unconvertedTiles;
    TGdbRouteBox m_visibleBox;
    CGdbTilePointer m_tile;
    CGdbElementBagPointer m_bag;
    CGdbConvRoutePointer m_emptyRoute;
    int m_visibleBlock;
    int m_lastRawVector;
    CGdbLineRefCache m_cache;
    CGdbLineRef m_references[2];
    int m_referenceAmount;
    int m_nextReference;
    int m_currentReference;
};

#endif
