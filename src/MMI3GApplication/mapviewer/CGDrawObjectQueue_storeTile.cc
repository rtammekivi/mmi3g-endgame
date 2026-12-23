/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN10CGDrawTileC1Ev=0x092a30a4 _ZN17CGDrawTilePointerD1Ev=0x0925a654 */
#include "CGDrawJob.h"

void CGDrawObjectQueue::storeTile(const CGDrawTile &tile, unsigned index)
{
    while (m_capacity <= index) {
        if (index - m_capacity > 999)
            hbAssertFailed(202, drawJobFile);
        CGDrawTile *tiles = m_tiles;
        m_capacity *= 2;
        m_tiles = new CGDrawTile[m_capacity];
        for (int i = 0; i < m_capacity / 2; i++)
            m_tiles[i] = tiles[i];
        delete[] tiles;
    }
    m_tiles[index] = tile;
}
