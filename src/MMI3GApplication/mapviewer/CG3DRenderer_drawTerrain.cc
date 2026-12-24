/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CG3DRenderer.h"
#include "CHBTrace.h"

extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glBindTexture(unsigned target, unsigned texture) __asm__("FUN_0804c1a4");
extern "C" void glTexCoordPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_08048c44");
extern "C" void glNormalPointer(unsigned type, int stride, const void *pointer) __asm__("FUN_0804c9a0");
extern "C" void glVertexPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_0804b5b8");
extern "C" void glDrawArrays(unsigned mode, int first, int count) __asm__("FUN_08049e50");
extern void (*glBindBufferOES)(unsigned target, unsigned buffer) __asm__("d_09a5af78");
extern void (*glSetVolumeClippingQNX)(float left, float right, float bottom, float top) __asm__("d_09a5af60");
void setTextureParameter(int target, int name, int value) __asm__("FUN_08cf9290");
void setTextureEnvironment(int target, int name, int value) __asm__("FUN_08cf92a4");

extern const CHBTraceInfo traceCG3DRendererDrawTerrain __asm__("d_09d8a058");
extern const char textTilesDrawn[] __asm__("s_09a0a7f4");

enum {
    GL_TRIANGLE_STRIP = 5,
    GL_LIGHTING = 0xb50,
    GL_TEXTURE_2D = 0xde1,
    GL_FLOAT = 0x1406,
    GL_REPLACE = 0x1e01,
    GL_MODULATE = 0x2100,
    GL_TEXTURE_ENV_MODE = 0x2200,
    GL_TEXTURE_ENV = 0x2300,
    GL_LINEAR = 0x2601,
    GL_LINEAR_MIPMAP_LINEAR = 0x2703,
    GL_TEXTURE_MIN_FILTER = 0x2801,
    GL_ARRAY_BUFFER = 0x8892
};

enum { VertexStride = 32, NormalOffset = 8, PositionOffset = 20 };

void CG3DRenderer::drawTerrain()
{
    CHBTrace trace(&traceCG3DRendererDrawTerrain);
    glEnable(GL_TEXTURE_2D);
    if (m_hasBuffer)
        glBindBufferOES(GL_ARRAY_BUFFER, m_buffer);
    if (glSetVolumeClippingQNX)
        glSetVolumeClippingQNX(-100.0f, 100.0f, -100.0f, 100.0f);
    setTextureEnvironment(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    int drawn = 0;
    if (m_isPerspective)
        glDisable(GL_LIGHTING);
    for (int i = 0; i < m_grid.count(); i++) {
        SG3DTile &tile = m_tiles[i];
        if (m_isDrawingUnloaded || tile.isLoaded()) {
            trace.info(textTilesDrawn, drawn);
            drawn++;
            int isCoarse = m_isCoarse;
            if (tile.m_28 == -1)
                continue;
            if (m_buffered) {
                glBindTexture(GL_TEXTURE_2D, m_4420);
            } else {
                int stripe = 0;
                int stripeCount = m_stripeCount;
                if (stripeCount > 1) {
                    int columns = m_grid.columns();
                    stripe = wrap(tile.m_cell.m_x, columns) / (columns / stripeCount);
                }
                int texture = (m_lastLevel + 1) * stripe;
                if (tile.m_textureState == 1) {
                    glBindTexture(GL_TEXTURE_2D, m_ids[texture + m_firstLevel]);
                    setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                } else if (tile.m_textureState == 2) {
                    glBindTexture(GL_TEXTURE_2D, m_ids[texture]);
                    setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                } else if (m_hasLevels) {
                    glBindTexture(GL_TEXTURE_2D, m_ids[texture + tile.m_60]);
                } else {
                    glBindTexture(GL_TEXTURE_2D, m_ids[texture]);
                    setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
                }
            }
            if (m_hasBuffer) {
                if (isCoarse) {
                    glTexCoordPointer(2, GL_FLOAT, VertexStride, (const char *)(tile.m_40 - (int)&m_vertexCounts[0]));
                    glNormalPointer(GL_FLOAT, VertexStride, (const char *)(tile.m_40 - (int)&m_vertexCounts[0]) + NormalOffset);
                    glVertexPointer(3, GL_FLOAT, VertexStride, (const char *)(tile.m_40 - (int)&m_vertexCounts[0]) + PositionOffset);
                } else {
                    glTexCoordPointer(2, GL_FLOAT, VertexStride, (const char *)(tile.m_36 - (int)&m_vertexCounts[0]));
                    glNormalPointer(GL_FLOAT, VertexStride, (const char *)(tile.m_36 - (int)&m_vertexCounts[0]) + NormalOffset);
                    glVertexPointer(3, GL_FLOAT, VertexStride, (const char *)(tile.m_36 - (int)&m_vertexCounts[0]) + PositionOffset);
                }
            } else {
                if (isCoarse) {
                    glTexCoordPointer(2, GL_FLOAT, VertexStride, (const char *)tile.m_40);
                    glNormalPointer(GL_FLOAT, VertexStride, (const char *)tile.m_40 + NormalOffset);
                    glVertexPointer(3, GL_FLOAT, VertexStride, (const char *)tile.m_40 + PositionOffset);
                } else {
                    glTexCoordPointer(2, GL_FLOAT, VertexStride, (const char *)tile.m_36);
                    glNormalPointer(GL_FLOAT, VertexStride, (const char *)tile.m_36 + NormalOffset);
                    glVertexPointer(3, GL_FLOAT, VertexStride, (const char *)tile.m_36 + PositionOffset);
                }
            }
            if (isCoarse)
                glDrawArrays(GL_TRIANGLE_STRIP, 0, tile.m_32);
            else
                glDrawArrays(GL_TRIANGLE_STRIP, 0, tile.m_28);
        }
    }
    if (m_isPerspective)
        glEnable(GL_LIGHTING);
    setTextureEnvironment(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
    if (m_hasBuffer)
        glBindBufferOES(GL_ARRAY_BUFFER, 0);
    glDisable(GL_TEXTURE_2D);
}
