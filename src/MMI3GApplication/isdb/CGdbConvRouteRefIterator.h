#ifndef CGDBCONVROUTEREFITERATOR_H
#define CGDBCONVROUTEREFITERATOR_H

#include "CGdbConvRoute.h"

#pragma interface

class CGdbConvRouteRefIterator : public CGdbLineRef {
public:
    CGdbConvRouteRefIterator();

    void reset() __asm__("FUN_08cbf594");
    void setRoute(const CGdbConvRoutePointer &route, int rawVectorAmount) __asm__("FUN_08cbf5a0");
    CGdbLineRef *getOriginalCurrent() const __asm__("FUN_08cbf5e0");
    int moveToFirst() __asm__("FUN_08cbf668");
    int moveToRest() __asm__("FUN_08cbf6b0");
    void moveBeforeStart() __asm__("FUN_08cbf728");
    void moveBehindEnd() __asm__("FUN_08cbf760");
    void skipAllRawVectorsBeforePos(int rawPos) __asm__("FUN_08cbf79c");
    int getCurrentUnsortedPosition() const __asm__("FUN_08cbf994");
    int getNextPosition() const __asm__("FUN_08cbfa28");
    void calcCorrectRawRouteCount() __asm__("FUN_08cbfa60");
    int moveToNext(int tileId) __asm__("FUN_08cbfba0");
    int find(const CGdbLineRef &reference) __asm__("FUN_08cbfc30");
    int findFirst(int tileId) __asm__("FUN_08cbff5c");
    int calculateDirection(CGdb *gdb, int level, const CGdbRawRoutePointer *rawRoute, int loadAndWait)
        __asm__("FUN_08cbffc8");

    CGdbConvRoutePointer &getRoutePointer() { return m_route; }
    int getCurrentRawPos() const { return m_rawRoutePos + m_subPos; }
    void setRawVectorAmount(int rawVectorAmount) { m_rawVectorAmount = rawVectorAmount; }

private:
    CGdbConvRoute *getRoute() const { return (CGdbConvRoute *)m_route.m_object; }

    CGdbConvRoutePointer m_route;
    int m_rawVectorAmount;
    int m_pos;
    int m_subPos;
    int m_correctedRawRouteCount;
};

#endif
