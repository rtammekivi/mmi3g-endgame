#ifndef CGDBROUTEKNOTKILLER_H
#define CGDBROUTEKNOTKILLER_H

#pragma interface

#include "CGdbRawRoute.h"

struct TGdbRouteContentLine {
    enum { StateUnknown = -1, StateSlimmed = -2 };

    unsigned short m_start;
    unsigned short m_length;
    short m_state;
    unsigned short m_twid;
    short m_type;
    unsigned short m_level;
    int m_reserved;
};

struct TGdbRouteRectangle {
    int m_left;
    int m_right;
    int m_bottom;
    int m_top;
};

class CGdbRouteKnotKiller {
public:
    CGdbRouteKnotKiller(int mode, int level, unsigned scale, const CGdbRawRoutePointer *route, TGdbRouteContentLine **lines,
                        unsigned numberOfLines, const TGdbRouteRectangle &rectangle, int flags) __asm__("FUN_08cba878");

    ~CGdbRouteKnotKiller();

    static unsigned short getEnd(const TGdbRouteContentLine *line) __asm__("FUN_08cba868");
    double getScaledDistance(const double &distance) const __asm__("FUN_08cba8b0");
    double getDistance(const TGdbRawRouteVector *point, const TGdbRawRouteVector *first, const TGdbRawRouteVector *last) const
        __asm__("FUN_08cba8e4");
    int getPointCount(const TGdbRouteContentLine *line) const __asm__("FUN_08cba954");
    int getCoordinates(const TGdbRouteContentLine *line, unsigned index, TGdbRawRouteVector *point) const __asm__("FUN_08cba974");
    int isInside(const TGdbRawRouteVector *point) const __asm__("FUN_08cbaa28");
    int isUsed(unsigned index, const TGdbRouteContentLine *line) const __asm__("FUN_08cbaa50");
    void findRange(const TGdbRouteContentLine *line, int *first, int *last) const __asm__("FUN_08cbaac4");
    float getTolerance(unsigned scale) const __asm__("FUN_08cbab6c");
    TGdbRouteContentLine *getLine(unsigned index) const __asm__("FUN_08cbabc4");
    unsigned short getTwid(const TGdbRawRouteVector *point) const __asm__("FUN_08cbac48");
    void slimPart(TGdbRouteContentLine *&line, unsigned first, unsigned last, double tolerance, TGdbRawRouteVector *point)
        __asm__("FUN_08cbac64");
    void slimLine(TGdbRouteContentLine *&line) __asm__("FUN_08cbae18");
    int slimRoute() __asm__("FUN_08cbaf34");

    int m_mode;
    int m_level;
    unsigned m_scale;
    const CGdbRawRoutePointer *m_route;
    TGdbRouteContentLine **m_lines;
    unsigned m_numberOfLines;
    TGdbRouteRectangle m_rectangle;
    int m_flags;
};

unsigned getGdbTwid(int x, int y, int level) __asm__("FUN_08cb7954");

#endif
