/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN15CGRouteAccessorC2Ev=0x093c2f8c _ZTV17CGdbRouteAccessor=0x099f4250 _ZN17CGdbRouteAccessorC1EPKv=0x0924f074 */
#include "CGdbRouteAccessor.h"

CGdbRouteAccessor::CGdbRouteAccessor(const void *route) : m_route(static_cast<const CGdbRawRouteContent *>(route))
{
}

int CGdbRouteAccessor::findVector(int id, const SGPoint &position, int isNear, int start) const
{
    return m_route->findVector(id, position.m_x, position.m_y, isNear, start);
}

void CGdbRouteAccessor::movePosition(int distance, int &index, SGPoint &position) const
{
    int movedIndex = 0;
    int x = 0;
    int y = 0;
    if (m_route->moveAlong(0, 0, index, position.m_x, position.m_y, distance, 1, &movedIndex, &x, &y)) {
        position.m_x = x;
        position.m_y = y;
        index = movedIndex;
    }
}
