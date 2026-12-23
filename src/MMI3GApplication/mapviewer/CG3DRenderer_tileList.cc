/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN13SG3DMeshIndexC1Ev=0x093523f0 _ZN13SG3DMeshIndexC1ERK9SG3DPointi=0x09352406 _Z10hbListCopyI13SG3DMeshIndexEvPT_PKS1_i=0x092fff9c _ZN7CHBListI13SG3DMeshIndexE7reserveEi=0x093007a8 _ZN7CHBListI13SG3DMeshIndexE6resizeEiRKS0_=0x09300868 _ZN7CHBListI13SG3DMeshIndexE6insertEiiPKS0_=0x09300000 _ZN7CHBListI13SG3DMeshIndexE6removeEii=0x093008e4 */
#include "CG3DRenderer.h"

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, fileCG3DRenderer);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy<SG3DMeshIndex>(SG3DMeshIndex *dst, const SG3DMeshIndex *src, int n);
template void CHBList<SG3DMeshIndex>::resize(int n, const SG3DMeshIndex &fill);
template void CHBList<SG3DMeshIndex>::insert(int index, int n, const SG3DMeshIndex *values);
template void CHBList<SG3DMeshIndex>::remove(int first, int last);

void CG3DRenderer::loadedTiles(CG3DMeshIndexList &indices) const
{
    for (int i = 0; i < m_grid.count(); i++) {
        const SG3DTile &tile = m_tiles[i];
        if (tile.isLoaded())
            indices.insertSorted(SG3DMeshIndex(SG3DPoint(tile.m_cell), tile.m_level));
    }
}

int CG3DCellList::find(const SG3DPoint &cell) const
{
    int index = -1;
    if (m_count > 0) {
        index = m_count;
        while (index-- && !(cell.m_x == m_data[index].m_x && cell.m_y == m_data[index].m_y))
            ;
    }
    return index;
}
