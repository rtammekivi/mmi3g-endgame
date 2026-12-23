#ifndef CGDBROUTEPARTDESCRIPTION_H
#define CGDBROUTEPARTDESCRIPTION_H

#include "CHeapObjectPointer.h"

#pragma interface

struct TGdbBagElement {
    int m_0;
    unsigned short m_4;
    unsigned short m_index;
};

class CGdbElementBagPointer : public CHeapObjectPointer {
public:
    CGdbElementBagPointer() {}
    CGdbElementBagPointer(const CGdbElementBagPointer &other) : CHeapObjectPointer(other) {}
    int operator==(const CGdbElementBagPointer &other) const { return m_object == other.m_object; }
};

class CGdbRoutePartDescription {
public:
    enum { DirectionBackward = 0, DirectionForward = 1 };

    CGdbRoutePartDescription();
    ~CGdbRoutePartDescription();

    void clear() __asm__("FUN_08cb89c4");
    int clipStartPoint(int nodeIndex, int posX, int posY) __asm__("FUN_08cb8748");
    int clipEndPoint(int nodeIndex, int posX, int posY) __asm__("FUN_08cb8884");

    unsigned short m_firstRawRouteIndex;
    unsigned short m_numberOfRawRouteVectors;
    const TGdbBagElement *m_bagElement;
    CGdbElementBagPointer m_bag;
    CGdbElementBagPointer m_tile;
    int m_nodeStart;
    int m_nodeEnd;
    int m_x1;
    int m_y1;
    int m_x2;
    int m_y2;
    int m_40;
    int m_isStartClipped;
    int m_isEndClipped;
    short m_direction;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    int m_76[38];
    int m_228;
    int m_232;
    int m_236[8];
};

#endif
