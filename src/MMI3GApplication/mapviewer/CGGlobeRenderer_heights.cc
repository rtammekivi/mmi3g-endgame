/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGGlobeRenderer.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceCellAt __asm__("d_09d89c34");
extern const char textCell[] __asm__("s_09a094f0");

void CGGlobeRenderer::cellAt(int &x, int &y, const SGGlobeVector &position, int level) const
{
    CHBTrace trace(&traceCellAt);
    do {
        trace.info(textCell, x, y, position.x(), position.y(), level, m_heightArea.x(), m_heightArea.y(), m_heightArea.width(), m_heightArea.height());
    } while (0);
    double width;
    double height;
    int shift = -level;
    if (level >= 0) {
        width = (double)m_heightArea.width() / (1 << level);
        height = (double)m_heightArea.height() / (1 << level);
    } else {
        width = m_heightArea.width() * (1 << shift);
        height = m_heightArea.height() * (1 << shift);
    }
    if (width != 0 && height != 0) {
        float distanceX = position.x() - m_heightArea.x();
        float distanceY = position.y() - m_heightArea.y();
        x = (int)(distanceX / width);
        y = (int)(distanceY / height);
        if (distanceX < 0)
            x--;
        if (distanceY < 0)
            y--;
    }
}

int CGGlobeRenderer::heightAt(float &height, SGGlobeVector position) const
{
    for (int i = 0; i < TileCount; i++) {
        const SGGlobeTile &tile = m_tiles[i];
        if (tile.m_level == m_level && tile.m_state <= 1 && tile.m_position.x() <= position.x() && tile.m_position.y() <= position.y() && tile.m_position.x() + m_tileWidth >= position.x() && tile.m_position.y() + m_tileHeight >= position.y()) {
            return heightAt(height, position, tile);
        }
    }
    return 0;
}

int CGGlobeRenderer::updateHeight(const SGGlobeVector &position, float &height, SGGlobeHeightKey &key) const
{
    int x, y;
    cellAt(x, y, position, m_level);
    x = wrap(x, 8);
    y = wrap(y, 8);
    SGGlobeHeightKey current;
    short index = x + (y << 3);
    current.m_scale = m_heightScale;
    current.m_tileIndex = index;
    const SGGlobeTile &tile = m_tiles[index];
    current.m_tileState = (signed char)tile.m_state;
    current.m_level = (signed char)m_level;
    if (*(long long *)&key == *(long long *)&current)
        return 1;
    if (((const int *)&key)[1] == ((const int *)&current)[1]) {
        height *= current.m_scale / key.m_scale;
        key = current;
        return 1;
    }
    if (heightAt(height, position, tile)) {
        height *= m_heightScale;
        key = current;
        return 1;
    }
    return 0;
}
