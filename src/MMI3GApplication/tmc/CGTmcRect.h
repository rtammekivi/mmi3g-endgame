#ifndef CGTMCRECT_H
#define CGTMCRECT_H

#pragma interface

#include "CHBString.h"
#include "CHBList.h"

class CGTmcCoord {
public:
    CGTmcCoord();
    CGTmcCoord(int x, int y);
    int operator==(const CGTmcCoord &other) const __asm__("FUN_08d624d8");
    int isEmpty() const __asm__("FUN_08d624c8");
    int x() const __asm__("FUN_08d6174c");
    int y() const __asm__("FUN_08d6175c");
    CHBString toString() const __asm__("FUN_08d6250c");

protected:
    int m_isEmpty;
    int m_x;
    int m_y;
};

class CGTmcRect {
public:
    enum EOverlap {
        eIdentical,
        eDisjoint,
        eTopLeft,
        eTopRight,
        eBottomRight,
        eBottomLeft,
        eInside,
        eAround
    };

    CGTmcRect();
    CGTmcRect(const CGTmcCoord &bottomLeft, const CGTmcCoord &topRight);
    CGTmcRect(const CGTmcCoord &center, int radius);
    const CGTmcCoord &bottomLeft() const __asm__("FUN_08d6176c");
    const CGTmcCoord &topRight() const __asm__("FUN_08d6177c");
    int hasArea() const __asm__("FUN_08d61840");
    int contains(const CGTmcCoord &coord) const __asm__("FUN_08d61898");
    int isOutside(const CGTmcCoord &coord) const __asm__("FUN_08d61ab0");
    unsigned overlap(const CGTmcRect &other) const __asm__("FUN_08d61914");
    int isEmpty() const __asm__("FUN_08d61a74");
    void addedParts(CHBList<CGTmcRect> &parts, const CGTmcRect &other) const __asm__("FUN_08d61d1c");
    void remainingParts(CHBList<CGTmcRect> &parts, const CGTmcRect &other) const __asm__("FUN_08d620c8");
    CHBString toString() const __asm__("FUN_08d61b50");

private:
    CGTmcCoord m_bottomLeft;
    CGTmcCoord m_topRight;
};

#endif
