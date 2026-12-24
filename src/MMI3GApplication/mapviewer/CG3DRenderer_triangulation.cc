/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListIP8SG3DTileEC1Ev=0x092f68a0 _ZN7CHBListIP8SG3DTileED1Ev=0x092f5014 _ZN7CHBListIP8SG3DTileEixEi=0x092faa20 _ZNK7CHBListIP8SG3DTileEixEi=0x092fa9ec _ZN7CHBListIP8SG3DTileE6insertEiiPKS1_=0x092ff920 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CG3DRenderer.h"
#include "CHBTrace.h"

extern void (*glBindBufferOES)(unsigned target, unsigned buffer) __asm__("d_09a5af78");
extern void (*glBufferSubDataOES)(unsigned target, int offset, int size, const void *data) __asm__("d_09a5af70");

extern const CHBTraceInfo traceCG3DRendererDoTriangulation __asm__("d_09d8a0b8");
extern const char textRenderTiles[] __asm__("s_09a0ae50");
extern const char textOutsideTerrain[] __asm__("s_09a0ae70");
extern const char textFallbackUsed[] __asm__("s_09a0aeb0");
extern const char textMakeDrawArrays[] __asm__("s_09a0aec8");
extern const char textFast[] __asm__("s_09a0aee0");
extern const char textFallback[] __asm__("s_09a0af00");
extern const char textFine[] __asm__("s_09a0af24");

template <> CG3DTilePointers::CHBList();
template <> CG3DTilePointers::~CHBList();
template <> SG3DTile *&CG3DTilePointers::operator[](int index);
template <> SG3DTile *const &CG3DTilePointers::operator[](int index) const;

enum { GL_ARRAY_BUFFER = 0x8892 };
enum { FineTerrain = 2, FallbackTerrain };

void CG3DRenderer::doTriangulation(const CG3DTilePointers &tiles, int isFast)
{
    CHBTrace trace(&traceCG3DRendererDoTriangulation);
    if (!tiles.count())
        return;
    CG3DTilePointers triangulated;
    if (m_styles)
        m_heights.m_scale = m_styles->m_style->m_heightScale;
    trace.info(textRenderTiles, tiles.count());
    for (int i = 0; i < tiles.count(); i++) {
        SG3DTile *tile = tiles[i];
        if (!tile) {
            hbAssertFailed(6820, fileCG3DRenderer);
        } else {
            if (tile->isUnloaded())
                hbAssertFailed(6822, fileCG3DRenderer);
            if (tile->isTriangulated() && !m_isCoarse)
                hbAssertFailed(6825, fileCG3DRenderer);
            if ((!m_isCoarse || tile->m_32 != -1) && tile->m_state == FineTerrain)
                hbAssertFailed(6829, fileCG3DRenderer);
            if (!isInside(*tile)) {
                trace.info(textOutsideTerrain, m_isCoarse);
                makeDummyDrawArrays(tile, 0);
            } else if (m_isCoarse) {
                trace.info(textFallbackUsed);
                makeDummyDrawArrays(tile, 1);
            } else {
                trace.info(textMakeDrawArrays);
                tile->m_64 = makeDrawArraysFromSoar(tile, isFast);
            }
        }
        triangulated.insert(triangulated.count(), 1, &tile);
    }
    m_context.m_device->m_mutex.lock();
    m_context.m_surface->prepare(m_context.m_device->m_size);
    if (m_hasBuffer)
        glBindBufferOES(GL_ARRAY_BUFFER, m_buffer);
    for (int i = 0; i < triangulated.count(); i++) {
        SG3DTile *tile = triangulated[i];
        if (!tile) {
            hbAssertFailed(6883, fileCG3DRenderer);
            continue;
        }
        if (tile->isTriangulated() && !m_isCoarse)
            hbAssertFailed(6887, fileCG3DRenderer);
        if (m_hasBuffer) {
            trace.info(textFast, isFast, m_isCoarse);
            if (isFast || m_isCoarse) {
                glBufferSubDataOES(GL_ARRAY_BUFFER, tile->m_40 - (int)&m_vertexCounts[0], tile->m_32 * 32, (const void *)tile->m_40);
            } else {
                if ((const float *)tile->m_36 - &m_vertexCounts[0] != tile->m_44)
                    hbAssertFailed(6906, fileCG3DRenderer);
                glBufferSubDataOES(GL_ARRAY_BUFFER, tile->m_44 * 4, tile->m_28 * 32, (const void *)tile->m_36);
            }
        }
        if (m_isCoarse && tile->m_state != FineTerrain) {
            trace.info(textFallback);
            tile->m_state = FallbackTerrain;
        } else {
            trace.info(textFine);
            tile->m_state = FineTerrain;
            if (!tile->m_64)
                hbAssertFailed(6976, fileCG3DRenderer);
            tile->m_flags &= ~SG3DTile::Changed;
        }
    }
    if (m_hasBuffer)
        glBindBufferOES(GL_ARRAY_BUFFER, 0);
    m_context.m_device->m_mutex.unlock();
}
