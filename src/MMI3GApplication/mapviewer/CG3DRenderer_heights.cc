/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CG3DRenderer.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceHeight __asm__("d_09d89fe0");
extern const char textHints[] __asm__("s_09a0aac0");
extern const char textSameHint[] __asm__("s_09a0aadc");
extern const char textOffsets[] __asm__("s_09a0aaf8");
extern const char textScaledHint[] __asm__("s_09a0ab24");
extern const char textTileHeight[] __asm__("s_09a0ab64");
extern const char textMultiply[] __asm__("s_09a0ab94");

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

int CG3DRenderer::heightAt(const SGGlobeVector &position, float &height, SG3DHint &hint) const
{
    CHBTrace trace(&traceHeight);
    SG3DCell cell = cellAt(position, m_level);
    long long value = heightHint(cell);
    SG3DHint &current = *(SG3DHint *)&value;
    do {
        trace.info(textHints, hint.value(), current.value());
    } while (0);
    if (hint.value() == current.value()) {
        do {
            trace.info(textSameHint);
        } while (0);
        return 1;
    }
    do {
        trace.info(textOffsets, m_heightScale, m_nextHeightScale);
    } while (0);
    if (((const int *)&hint)[1] == ((const int *)&current)[1] && m_heightScale == 1 && m_nextHeightScale == 1) {
        do {
            trace.info(textScaledHint, current.m_height, hint.m_height);
        } while (0);
        height *= current.m_height / hint.m_height;
        hint = current;
        return 1;
    }
    if (heightAt(height, position, tileAt(cell), current.m_state == StreamedState)) {
        do {
            trace.info(textTileHeight, height);
        } while (0);
        do {
            trace.info(textMultiply, heightScale());
        } while (0);
        height *= heightScale();
        if (height < 1)
            current.m_state = StreamedState;
        hint = current;
        return 1;
    }
    return 0;
}
