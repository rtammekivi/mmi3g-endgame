#ifndef CGDBROUTETILECREATOR_H
#define CGDBROUTETILECREATOR_H

#include "CMutex.h"

#pragma interface

struct TGdbRouteTileLine {
    enum { ExtraPoints = 0xfffe, RawRoute = 0xffff };
    enum { StartPoint = 1, EndPoint = 2 };

    int isRawRoute() const { return (short)m_bagElementIndex == -1; }
    int isStartOpen() const { return !(m_extraPoints & StartPoint); }
    int isEndOpen() const { return !(m_extraPoints & EndPoint); }

    unsigned short m_firstRawRouteIndex;
    unsigned short m_numberOfRawRouteVectors;
    unsigned short m_bagElementIndex;
    unsigned short m_firstExtraPointIndex;
    unsigned short m_firstNode;
    unsigned short m_lastNode;
    unsigned char m_extraPoints;
    unsigned char m_attribute;
    unsigned short m_14;
};

class CGdbElementBagPointer;
class CGdbRoutePartDescription;

class CGdbRouteTileCreator {
public:
    enum { MinimumBufferSize = 100, MaximumVectorAmount = 255 };

    CGdbRouteTileCreator();
    void clear() __asm__("FUN_08cb7668");
    unsigned addPoint(int x, int y, int isReusable) __asm__("FUN_08cb7800");
    void addRoutePart(const CGdbRoutePartDescription &rpd, const CGdbElementBagPointer &bagPtr) __asm__("FUN_08cb7a98");
    unsigned addLine(const TGdbRouteTileLine &line) __asm__("FUN_08cb796c");

    void addRawRouteRange(unsigned short first, unsigned short last)
    {
        if (m_lineAmount == 0) {
            m_firstRawRouteIndex = first;
            m_lastRawRouteIndex = last;
        } else {
            if (first < m_firstRawRouteIndex)
                m_firstRawRouteIndex = first;
            if (m_lastRawRouteIndex < last)
                m_lastRawRouteIndex = last;
        }
    }

    CMutex m_mutex;
    TGdbRouteTileLine *m_lines;
    unsigned m_lineCapacity;
    unsigned m_lineAmount;
    int *m_points;
    unsigned m_pointCapacity;
    unsigned m_pointAmount;
    TGdbRouteTileLine m_extraLine;
    int m_hasExtraVectorAtStart;
    unsigned short m_firstRawRouteIndex;
    unsigned short m_lastRawRouteIndex;
};

#endif
