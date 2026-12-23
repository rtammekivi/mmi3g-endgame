/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CG3DRenderer.h"
#include "CHBTrace.h"

extern "C" void glClear(unsigned mask) __asm__("FUN_0804c47c");
extern "C" void glClearStencil(int value) __asm__("FUN_08049edc");
extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");

extern const CHBTraceInfo traceSetViewType __asm__("d_09d8a0ac");
extern const char textBirdView[] __asm__("s_09a0a734");
extern const char textUnknownView[] __asm__("s_09a0a74c");
extern const char fileCG3DRenderer[] __asm__("s_09a0a6d0");

enum {
    GL_DEPTH_BUFFER_BIT = 0x100,
    GL_STENCIL_BUFFER_BIT = 0x400,
    GL_COLOR_BUFFER_BIT = 0x4000,
    GL_STENCIL_TEST = 0xb90
};

void CG3DRenderer::clear()
{
    if (m_hasStencil) {
        glClearStencil(0);
        glEnable(GL_STENCIL_TEST);
        glClear(GL_COLOR_BUFFER_BIT | GL_STENCIL_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glDisable(GL_STENCIL_TEST);
    } else {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }
}

void CG3DRenderer::setViewType(unsigned type)
{
    CHBTrace trace(&traceSetViewType);
    switch (type) {
    case 0:
        m_isPerspective = 1;
        break;
    case 1:
        trace.warning(textBirdView);
        break;
    case 2:
        m_isPerspective = 0;
        break;
    case 3:
        break;
    default:
        trace.warning(textUnknownView);
        break;
    }
}

void CG3DRenderer::setVisible(const SGGlobePosition &topLeft, const SGGlobePosition &bottomRight, int isVisible)
{
    for (int i = 0; i < m_grid.count(); i++) {
        SG3DTile &tile = m_tiles[i];
        if ((tile.isUnlocked() || isVisible) && m_tiles[i].m_level == m_level && m_tiles[i].m_vertices
            && topLeft.x() <= tile.m_position.x() + m_tileWidth && bottomRight.x() >= tile.m_position.x()
            && topLeft.y() <= tile.m_position.y() + m_tileHeight && bottomRight.y() >= tile.m_position.y()) {
            if (!isVisible) {
                tile.m_vertices = 0;
                tile.m_flags &= ~SG3DTile::Hidden;
            } else {
                if (!tile.m_vertices)
                    hbAssertFailed(1119, fileCG3DRenderer);
                tile.m_flags |= SG3DTile::Hidden;
            }
            tile.m_flags |= SG3DTile::Visible;
        }
    }
}

void CG3DRenderer::setVisible(const SGGlobeWindow &window)
{
    setVisible(SGGlobePosition(window.m_x, window.m_y),
               SGGlobePosition(window.m_x + window.m_width, window.m_y + window.m_height), 1);
}

void CG3DRenderer::unlockTiles()
{
    for (int i = 0; i < m_grid.count(); i++) {
        SG3DTile &tile = m_tiles[i];
        if (tile.m_flags & SG3DTile::Loaded)
            tile.m_60 = 0;
    }
}
