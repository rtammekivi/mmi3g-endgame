/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK7CHBListI13SG3DMeshIndexEixEi=0x092fa7c4 _ZN13SG3DMeshIndexC1ERK9SG3DPointi=0x09352406 _ZN7CHBListIP8SG3DTileE6insertEiiPKS1_=0x092ff920 */
#include "CG3DRenderer.h"

extern const CHBTraceInfo traceFillArrays __asm__("d_09d8a124");
extern const char textSetValid[] __asm__("s_09a0abb8");
extern const char textSetInvalid[] __asm__("s_09a0abe0");
extern const char textWasValid[] __asm__("s_09a0ac0c");

static inline void append(CG3DTilePointers &tiles, SG3DTile *tile)
{
    tiles.insert(tiles.count(), 1, &tile);
}

static inline int find(const CG3DTilePointers &tiles, SG3DTile *tile)
{
    return findTile(&tiles, &tile);
}

int CG3DRenderer::fillArrays(const CG3DMeshIndexList &indices)
{
    CHBTrace trace(&traceFillArrays);
    int isFilled = 1;
    if (indices.count()) {
        if (!m_meshSource) {
            hbAssertFailed(4140, fileCG3DRenderer);
        } else {
            for (int i = 0; i < indices.count(); i++) {
                const SG3DMeshIndex &index = indices[i];
                if (!m_heights.isValid(index)) {
                    m_heights.prepare(index);
                    m_meshSource->fill(m_heights, index);
                    if (m_meshSource->m_isFilled) {
                        m_heights.setValid(index);
                        trace.info(textSetValid, index.x(), index.y(), index.level());
                    } else {
                        trace.info(textSetInvalid, index.x(), index.y(), index.level());
                        isFilled = 0;
                    }
                } else {
                    trace.info(textWasValid, index.x(), index.y(), index.level());
                }
            }
        }
    }
    return isFilled;
}

void CG3DRenderer::selectTiles(CG3DTilePointers &tiles, CG3DMeshIndexList &indices)
{
    unsigned short levelCount = 0;
    if (!m_terrain)
        hbAssertFailed(2882, fileCG3DRenderer);
    else
        m_terrain->levelCount(levelCount);
    for (int i = 0; i < m_grid.count(); i++) {
        SG3DTile &tile = m_tiles[i];
        if (tile.m_flags >> 5 & 1 && tile.isLoaded() && find(tiles, &tile) == -1) {
            append(tiles, &tile);
            SG3DMeshIndex index(SG3DPoint(tile.m_cell), tile.m_level);
            if (index.isValid() && levelCount >= tile.m_level) {
                index.coarsen(levelCount - 3);
                indices.insertSorted(index);
            }
        }
    }
}
