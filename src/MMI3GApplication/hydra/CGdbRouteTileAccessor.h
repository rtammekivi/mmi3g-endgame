#ifndef CGDBROUTETILEACCESSOR_H
#define CGDBROUTETILEACCESSOR_H

#pragma interface

#include "CGdbTileElements.h"
#include "CTileAccessor.h"

struct SGdbMapPoint;

struct SGdbRouteVector {
    int m_0;
    int m_x;
    int m_y;
};

struct SGdbRouteContent {
    const SGdbRouteVector &getVector(int index) const
    {
        return reinterpret_cast<const SGdbRouteVector *>(reinterpret_cast<const char *>(this) + m_vectorOffset)[index];
    }

    int m_0[29];
    int m_vectorOffset;
};

struct SGdbRouteLine {
    enum { RouteVectors = -1, RoutePoints = -2 };

    unsigned short getEnd() const __asm__("FUN_08cba868");
    int hasVectors() const { return m_element == RouteVectors; }
    int hasPoints() const { return m_element == RoutePoints; }
    int hasElement() const { return m_element >= 0; }
    int isStartMoved() const { return m_flags & 1; }
    int isEndMoved() const { return m_flags >> 1 & 1; }

    unsigned short m_first;
    unsigned short m_last;
    short m_element;
    unsigned short m_firstPoint;
    unsigned short m_from;
    unsigned short m_to;
    unsigned char m_flags;
    unsigned char m_kind;
    unsigned short m_14;
};

class CGdbRouteTileElements {
public:
    const SGdbRouteLine *getLine(unsigned index) const __asm__("FUN_09250a28");
    int getPoint(unsigned index, int *x, int *y) const __asm__("FUN_09250b14");

    int hasGap(unsigned index) const __asm__("FUN_09250bbc");
    unsigned getFirstUnconverted() const { return static_cast<unsigned short>(m_firstUnconverted); }
    unsigned getFirstVector() const { return m_firstVector; }
    unsigned getEndVector() const { return m_endVector; }
    int isUnconverted() const { return m_firstUnconverted != -1; }

    int m_0[4];
    int m_isOutdated;
    int m_20;
    short m_firstUnconverted;
    unsigned short m_firstVector;
    unsigned short m_endVector;
    unsigned short m_numberOfLines;
    int m_linesOffset;
};

class CGdbRouteTileAccessor : public CTileAccessor {
public:
    CGdbRouteTileAccessor(const void *tile, const CGdbTileElements *elements, const CGdbRouteTileElements *routeTile,
                          const SGdbRouteContent *route);
    int readForm(unsigned elementIndex) const __asm__("FUN_0924d7cc");
    void readBasicAttributes(unsigned elementIndex, STileBasicAttributes &attributes) const __asm__("FUN_0924d844");
    void readBoundings(unsigned elementIndex, STileRect &rect) const __asm__("FUN_0924da54");
    unsigned short readNumberOfPoints(unsigned elementIndex) const __asm__("FUN_0924dd34");
    unsigned short copyPoints(unsigned elementIndex, unsigned short first, unsigned step,
                              IPointsReceiver &receiver) const __asm__("FUN_0924ddf8");
    int findPosition(unsigned vectorIndex, STilePoint &position, unsigned short &line, unsigned short &first,
                     unsigned short &last, SGdbMapPoint *mapPosition) const __asm__("FUN_0924e6ec");

    int m_4;
    const void *m_tile;
    const CGdbTileElements *m_elements;
    const CGdbRouteTileElements *m_routeTile;
    const SGdbRouteContent *m_route;
    unsigned short m_numberOfElements;
};

#endif
