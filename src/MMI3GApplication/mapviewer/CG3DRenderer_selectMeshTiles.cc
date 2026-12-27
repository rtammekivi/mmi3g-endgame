/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListIP8SG3DTileE6insertEiiPKS1_=0x092ff920 _ZN7CHBListIP8SG3DTileE6resizeEiRKS1_=0x092ffe3c */
#include "CG3DRenderer.h"

template <> void CHBList<SG3DTile *>::insert(int index, int count, SG3DTile *const *values);
template <> void CHBList<SG3DTile *>::resize(int count, SG3DTile *const &value);

static inline int find(const CG3DTilePointers &tiles, SG3DTile *tile)
{
    return findTile(&tiles, &tile);
}

static inline void append(CG3DTilePointers &tiles, SG3DTile *tile)
{
    tiles.insert(tiles.count(), 1, &tile);
}

static inline int isMissing(int value)
{
    return !value;
}

void CG3DRenderer::selectMeshTiles(CG3DTilePointers &tiles, CG3DMeshIndexList &coarse, const CG3DMeshIndexList &fine)
{
    int isCoarseFilled = fillArrays(coarse);
    int i = 0;
    if (fillArrays(fine) && isCoarseFilled)
        i = 1;
    if (isMissing(i)) {
        if (!m_terrain->reset()) {
            m_isCoarse = 1;
            tiles.resize(0, 0);
            for (i = 0; i < m_grid.count(); i++) {
                SG3DTile &tile = m_tiles[i];
                if (tile.m_32 == -1 && tile.isLoaded() && find(tiles, &tile) == -1)
                    append(tiles, &tile);
            }
        } else {
            fillArrays(coarse);
            fillArrays(fine);
        }
    }
}
