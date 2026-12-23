#ifndef CGRAIZROUTEEXPANDER_H
#define CGRAIZROUTEEXPANDER_H

#include "CGraIZLists.h"

class CRouteIterator;

struct SGraIZPosition {
    int m_x;
    int m_y;
};

struct SGraIZShape {
    int m_way;
    int m_length;
    signed char m_8;
    signed char m_9;
    SGraIZPosition m_ends[2];
};

struct SGraIZAreaCorner {
    int m_x;
    int m_y;
    short m_normalX;
    short m_normalY;
};

class CGraIZArea {
public:
    CGraIZArea() __asm__("FUN_08f31844");
    int create(const SGraIZPosition *corners) __asm__("FUN_08f31868");
    int contains(int x, int y) const __asm__("FUN_08f319a8");
    int contains(const SGraIZPosition *position) const __asm__("FUN_08f31a20");
    void intersect() const __asm__("FUN_08f31a44");

private:
    SGraIZAreaCorner m_corners[4];
    unsigned short m_count;
    int m_isValid;
};

#endif
