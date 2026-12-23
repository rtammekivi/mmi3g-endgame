/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -fno-gcse -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN6CGAreaC1Ev=0x09261e98 _ZN6CGAreaD1Ev=0x09261e80 _ZN7CHBListI12CScreenPointE6insertEiiPKS0_=0x08d16108 _ZN7CHBListI12CScreenPointE6resizeEiRKS0_=0x0925c85c _ZN7CHBListI12CScreenPointEixEi=0x08d136b0 */
#include "CGLayer.h"

int CGLayer::isTileInDrawArea(const SGContainerElement &tile)
{
    CGArea area;
    area.m_points.resize(0, CScreenPoint());
    area.append(CScreenPoint(tile.m_area.m_from.m_x, tile.m_area.m_from.m_y));
    area.append(CScreenPoint(tile.m_area.m_to.m_x, tile.m_area.m_from.m_y));
    area.append(CScreenPoint(tile.m_area.m_to.m_x, tile.m_area.m_to.m_y));
    area.append(CScreenPoint(tile.m_area.m_from.m_x, tile.m_area.m_to.m_y));
    int next = 0;
    int i = m_area.count();
    while (--i != -1) {
        int nextCorner = 0;
        int corner = area.count();
        while (--corner != -1) {
            if (area.isIntersecting(m_drawArea[i].x(), m_drawArea[i].y(), m_drawArea[next].x(), m_drawArea[next].y(), area[corner].x(),
                                    area[corner].y(), area[nextCorner].x(), area[nextCorner].y()))
                return 1;
            nextCorner = corner;
        }
        next = i;
    }
    if (m_drawArea.contains(area[0].x(), area[0].y()))
        return 1;
    if (area.contains(m_drawArea[0].x(), m_drawArea[0].y()))
        return 1;
    return 0;
}
