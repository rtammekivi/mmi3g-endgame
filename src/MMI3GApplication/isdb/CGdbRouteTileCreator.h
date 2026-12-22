#ifndef CGDBROUTETILECREATOR_H
#define CGDBROUTETILECREATOR_H

#include "CMutex.h"

#pragma interface

struct TGdbRouteTileLine {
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

class CGdbRouteTileCreator {
public:
    enum { MinimumBufferSize = 100 };

    CGdbRouteTileCreator();
    void clear() __asm__("FUN_08cb7668");
    unsigned addPoint(int x, int y, int isReusable) __asm__("FUN_08cb7800");
    unsigned addLine(const TGdbRouteTileLine &line) __asm__("FUN_08cb796c");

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
