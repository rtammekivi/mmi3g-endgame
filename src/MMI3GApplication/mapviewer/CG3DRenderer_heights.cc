/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CG3DRenderer.h"

enum { NoState, CoarseState, StreamedState = 3 };

int CG3DRenderer::heightAt(float &height, SGGlobeVector position, const SG3DTile &tile, int isCoarse) const
{
    if (tile.m_level == m_level && tile.m_state && tile.m_position.x() <= position.x() && tile.m_position.y() <= position.y() && tile.m_position.x() + m_tileWidth >= position.x() && tile.m_position.y() + m_tileHeight >= position.y()) {
        if (isCoarse)
            return heightAt(height, position, (const SG3DHeightVertex *)tile.m_40, tile.m_32);
        return heightAt(height, position, (const SG3DHeightVertex *)tile.m_36, tile.m_28);
    }
    return 0;
}

int CG3DRenderer::heightAt(float &height, SGGlobeVector position) const
{
    for (int i = 0; i < m_grid.count(); i++) {
        const SG3DTile &tile = m_tiles[i];
        if (tile.m_level == m_level && tile.m_state && tile.m_position.x() <= position.x() && tile.m_position.y() <= position.y() && tile.m_position.x() + m_tileWidth >= position.x() && tile.m_position.y() + m_tileHeight >= position.y())
        {
            int isCoarse = m_isCoarse || m_isStreamed || tile.m_state == CoarseState;
            return heightAt(height, position, tile, isCoarse);
        }
    }
    return 0;
}

long long CG3DRenderer::heightHint(const SG3DCell &cell) const
{
    long long value;
    SG3DHint &hint = *(SG3DHint *)&value;
    int index = tileIndex(cell);
    hint.m_height = heightScale();
    hint.m_tile = index;
    const SG3DTile &tile = m_tiles[index];
    hint.m_state = tile.m_state;
    if (m_isStreamed || m_isCoarse || tile.m_state == CoarseState)
        hint.m_state = StreamedState;
    hint.m_level = m_level;
    return value;
}
