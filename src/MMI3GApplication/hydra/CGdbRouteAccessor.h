#ifndef CGDBROUTEACCESSOR_H
#define CGDBROUTEACCESSOR_H

#pragma interface

#include "CGHydraInterface.h"

class CGdbRawRouteContent {
public:
    int findVector(int id, int x, int y, int isNear, int start) const __asm__("FUN_08ca9820");
    int moveAlong(unsigned id, int isExact, int index, int x, int y, int distance, int isOnRoute, int *movedIndex,
                  int *movedX, int *movedY) const __asm__("FUN_08ca99b4");
};

class CGRouteAccessor {
public:
    CGRouteAccessor();
    virtual ~CGRouteAccessor();

private:
    int m_4;
};

class CGdbRouteAccessor : public CGRouteAccessor {
public:
    CGdbRouteAccessor(const void *route);
    virtual ~CGdbRouteAccessor();
    int findVector(int id, const SGPoint &position, int isNear, int start) const __asm__("FUN_0924f144");
    void movePosition(int distance, int &index, SGPoint &position) const __asm__("FUN_0924f168");

private:
    const CGdbRawRouteContent *m_route;
};

#endif
