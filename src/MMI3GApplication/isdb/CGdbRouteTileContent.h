#ifndef CGDBROUTETILECONTENT_H
#define CGDBROUTETILECONTENT_H

#include "CGdbRouteKnotKiller.h"

#pragma interface

struct TGdbRouteTileBox {
    int m_left;
    int m_bottom;
    int m_right;
    int m_top;
};

struct TGdbRouteTilePoint {
    void clear()
    {
        m_y = 0;
        m_x = 0;
    }

    void set(int x, int y)
    {
        m_x = x;
        m_y = y;
    }

    int m_x;
    int m_y;
};

class CGdbRouteTileContent {
public:
    CGdbRouteTileContent();
    void setBox(const TGdbRouteTileBox &box) __asm__("FUN_08cb7564");
    void setIsComplete(int isComplete) { m_isComplete = isComplete; }
    void setRawRouteRange(unsigned short firstRawRouteIndex, unsigned short lastRawRouteIndex) __asm__("FUN_0925081c");
    void setLineArray(TGdbRouteContentLine *lines, unsigned short numberOfLines) __asm__("FUN_09250898");
    void setPointArray(int *points, unsigned numberOfPointPairs) __asm__("FUN_09250968");
    const TGdbRouteContentLine &getLine(unsigned lineIndex) const __asm__("FUN_09250a28");
    void setCurrentPoint(unsigned pointIndex) __asm__("FUN_09250ab4");
    bool getPoint(unsigned pointIndex, int &outX, int &outY) const __asm__("FUN_09250b14");

private:
    const int *getPoints() const
    {
        return reinterpret_cast<const int *>(reinterpret_cast<const char *>(this) + m_offsetToPoints);
    }

    TGdbRouteTilePoint m_lowerLeft;
    TGdbRouteTilePoint m_upperRight;
    int m_16;
    int m_isComplete;
    unsigned short m_currentLine;
    unsigned short m_firstRawRouteIndex;
    unsigned short m_lastRawRouteIndex;
    unsigned short m_numberOfLines;
    int m_offsetToLines;
    unsigned m_numberOfPoints;
    int m_offsetToPoints;
};

#endif
