/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CG25DRenderer.h"
#include "CGTexTileRenderer.h"
#include "CHBTrace.h"

extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glEnableClientState(unsigned array) __asm__("FUN_080499d4");
extern "C" void glDisableClientState(unsigned array) __asm__("FUN_0804c658");
extern "C" void glColor4f(float red, float green, float blue, float alpha) __asm__("FUN_0804cf18");
extern "C" void glBindTexture(unsigned target, unsigned texture) __asm__("FUN_0804c1a4");
extern "C" void glTexCoordPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_08048c44");
extern "C" void glVertexPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_0804b5b8");
extern "C" void glDrawArrays(unsigned mode, int first, int count) __asm__("FUN_08049e50");
extern void (*glSetVolumeClippingQNX)(float left, float right, float bottom, float top) __asm__("d_09a5af60");
void setTextureParameter(int target, int name, int value) __asm__("FUN_08cf9290");

extern int rendererFlags __asm__("d_09a5f68c");
extern const CHBTraceInfo traceRenderMapWithTextures __asm__("d_09d8a31c");
extern const char textRenderingTexture[] __asm__("s_09a0c588");

enum {
    GL_LINE_LOOP = 2,
    GL_TRIANGLE_STRIP = 5,
    GL_DEPTH_TEST = 0xb71,
    GL_TEXTURE_2D = 0xde1,
    GL_FLOAT = 0x1406,
    GL_LINEAR = 0x2601,
    GL_LINEAR_MIPMAP_LINEAR = 0x2703,
    GL_TEXTURE_MAG_FILTER = 0x2800,
    GL_TEXTURE_MIN_FILTER = 0x2801,
    GL_TEXTURE_WRAP_S = 0x2802,
    GL_TEXTURE_WRAP_T = 0x2803,
    GL_TEXTURE_COORD_ARRAY = 0x8078,
    GL_CLAMP_TO_EDGE = 0x812f
};

enum { ShowTileBorders = 0x20, NoMipmaps = 0x80 };

struct SG25DTileQuad {
    float m_texture[4][2];
    float m_position[4][2];
};

void CG25DRenderer::drawTextures()
{
    CHBTrace trace(&traceRenderMapWithTextures);
    glEnable(GL_TEXTURE_2D);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    if (glSetVolumeClippingQNX)
        glSetVolumeClippingQNX(-100.0f, 100.0f, -100.0f, 100.0f);
    int left = m_tiles.viewArea().left();
    int top = m_tiles.viewArea().top();
    int columns = m_tiles.viewArea().width();
    int rows = m_tiles.viewArea().height();
    for (int row = 0; row < rows; row++) {
        for (int column = 0; column < columns; column++) {
            const CGTextureTile &tile = m_tiles.tile(CGTilePoint(left + column, top + row));
            if (tile.isUsed() || ((rendererFlags & ShowTileBorders) > 0 && tile.m_flags.isLocked())) {
                glBindTexture(GL_TEXTURE_2D, tile.m_texture);
                setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, m_4700 && !((rendererFlags & NoMipmaps) > 0) ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
                setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
                setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
                int x = tile.m_area.m_corner.m_x;
                int y = tile.m_area.m_corner.m_y;
                int right = x + tile.m_area.m_size.m_width;
                int bottom = y + tile.m_area.m_size.m_height;
                float inset = m_tiles.borderSize() * 0.5f / m_tiles.tileSize();
                trace.info(textRenderingTexture, inset);
                SG25DTileQuad quad = {
                    { { inset, inset }, { 1.0f - inset, inset }, { inset, 1.0f - inset }, { 1.0f - inset, 1.0f - inset } },
                    { { x, y }, { right, y }, { x, bottom }, { right, bottom } }
                };
                glTexCoordPointer(2, GL_FLOAT, 0, quad.m_texture);
                glVertexPointer(2, GL_FLOAT, 0, quad.m_position);
                glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
                if ((rendererFlags & ShowTileBorders) > 0) {
                    glDisable(GL_TEXTURE_2D);
                    float border[4][2] = { { x, y }, { right, y }, { right, bottom }, { x, bottom } };
                    if (tile.m_flags.isFree())
                        glColor4f(0.0f, 1.0f, 1.0f, 1.0f);
                    glVertexPointer(2, GL_FLOAT, 0, border);
                    glDrawArrays(GL_LINE_LOOP, 0, 4);
                    glEnable(GL_TEXTURE_2D);
                    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
                }
            }
        }
    }
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_TEXTURE_2D);
    glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    if (glSetVolumeClippingQNX)
        glSetVolumeClippingQNX(-1.0f, 1.0f, -1.0f, 1.0f);
}
