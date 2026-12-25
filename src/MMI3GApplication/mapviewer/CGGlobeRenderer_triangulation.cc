/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListIP11SGGlobeTileEC1Ev=0x092e2248 _ZN7CHBListIP11SGGlobeTileED1Ev=0x092e1468 _ZN7CHBListIP11SGGlobeTileEixEi=0x092e5434 _ZNK7CHBListIP11SGGlobeTileEixEi=0x092e5400 _ZN7CHBListIP11SGGlobeTileE6insertEiiPKS1_=0x092e765c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGGlobeRenderer.h"
#include "CHBTrace.h"

unsigned long long hbClockTime(unsigned long long *time) __asm__("FUN_080807f0");

extern const CHBTraceInfo traceDoTriangulation __asm__("d_09d89c4c");
extern const char textTilesToTriangulate[] __asm__("s_09a09754");
extern const char textTileFlags[] __asm__("s_09a09774");
extern int renderOptions __asm__("d_09a5f64c");
extern void (*glBindBufferOES)(unsigned target, unsigned buffer) __asm__("d_09a5af78");
extern void (*glBufferSubDataOES)(unsigned target, int offset, int size, const void *data) __asm__("d_09a5af70");

template <> CHBList<SGGlobeTile *>::CHBList();
template <> CHBList<SGGlobeTile *>::~CHBList();
template <> SGGlobeTile *&CHBList<SGGlobeTile *>::operator[](int index);
template <> SGGlobeTile *const &CHBList<SGGlobeTile *>::operator[](int index) const;
template <> void CHBList<SGGlobeTile *>::insert(int index, int count, SGGlobeTile *const *tiles);

enum { GL_ARRAY_BUFFER = 0x8892 };
enum { SplitTriangulation = 0x40 };

inline void CGGlobeRenderer::bindBuffer()
{
    if (m_hasBuffer && m_hasBufferObjects)
        glBindBufferOES(GL_ARRAY_BUFFER, m_buffer);
}

inline void CGGlobeRenderer::unbindBuffer()
{
    if (m_hasBuffer && m_hasBufferObjects)
        glBindBufferOES(GL_ARRAY_BUFFER, 0);
}

inline void CGGlobeRenderer::upload(SGGlobeTile *tile)
{
    if (tile && m_hasBuffer && tile->needsUpload() && tile->m_vertexCount) {
        if (m_hasBufferObjects)
            glBufferSubDataOES(GL_ARRAY_BUFFER, tile->m_vertexOffset * 4, tile->m_vertexCount * 32, tile->m_vertices);
        if (--tile->m_state == 0)
            tile->clearFlags(SGGlobeTile::NeedsUpload);
    }
}

void CGGlobeRenderer::doTriangulation(float, const CHBList<SGGlobeTile *> &tiles, int isForced)
{
    CHBTrace trace(&traceDoTriangulation);
    CHBList<SGGlobeTile *> triangulated;
    CHBList<SGGlobeTile *> removed;
    m_vertexCount = 0;
    trace.info(textTilesToTriangulate, tiles.count());
    for (int i = 0; i < tiles.count(); i++) {
        if (!isForced) {
            if (i > 0) {
                unsigned long long now;
                hbClockTime(&now);
                if (now > m_deadline) {
                    m_isTriangulated = 0;
                    break;
                }
            }
        }
        SGGlobeTile *tile = tiles[i];
        if (!tile)
            continue;
        if (tile->isVisible() && m_hasBuffer && tile->needsUpload()) {
            if (isForced ? tile->m_state == 2 : tile->m_state == 1) {
                if ((renderOptions & SplitTriangulation) <= 0)
                    triangulate(tile);
                else
                    triangulate(tile);
                triangulated.insert(triangulated.count(), 1, &tile);
            }
        } else {
            trace.info(textTileFlags, (int)tile->m_position.x(), (int)tile->m_position.y(), tile->m_flags);
        }
    }
    bindBuffer();
    if (m_hasBuffer) {
        int i;
        for (i = 0; i < removed.count(); i++)
            removed[i];
        for (i = 0; i < triangulated.count(); i++)
            upload(triangulated[i]);
        unbindBuffer();
    }
}
