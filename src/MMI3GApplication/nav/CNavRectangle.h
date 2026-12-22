#ifndef CNAVRECTANGLE_H
#define CNAVRECTANGLE_H

#include "CNavCoordinate.h"

#pragma interface

struct SWgsRectangle {
    SNavPoint m_minimum;
    SNavPoint m_maximum;
};

class CNavRectangle {
public:
    int isEmpty() const __asm__("FUN_08209a38");
    void extend(const CNavCoordinate &position) __asm__("FUN_08209a70");
    SWgsRectangle toWgs() const __asm__("FUN_08209b00");
    bool contains(const CNavCoordinate &position) const __asm__("FUN_08209b60");

private:
    CNavCoordinate m_minimum;
    CNavCoordinate m_maximum;
};

#endif
