/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znwj=0x0807e738 memset=0x0804b7cc _ZN13CGGRTransformC1Ev=0x08d59844 _ZN17CGMapRenderTargetC1Ev=0x08d0678c _ZN14SGGRJobContextC1EP17CGMapRenderTargetPK12CGGRStopFlagPKiPK16SGGRJobTransformS9_S9_fiiiiiPK13SGGRJobTargetfi=0x092efdf8 _ZN12CGGRBuildJobC1EP13SGGRBuildTilePK13SGGRJobTargetRK16SGGRJobTransformfiii=0x092d9c48 _ZN16CGGRTileRendererC1Ev=0x092b2fbc _ZN21CGVertexBufferManagerC1Eiii=0x093c4088 _ZN14CGGRVBOBackendC1EP21CGVertexBufferManager=0x092ee93c */
#include "CGGROpenGL.h"
#include "CGGRBuildJob.h"
#include "CGGRVBOBackend.h"

extern const char fileCGGROpenGL[] __asm__("d_09a070a0");

class CGGRMapView {
public:
    float pixelsPerUnit(float scale) const __asm__("FUN_0933502c");

    int m_0[75];
    int m_scale;
    int m_304[55];
    int m_listener;
};

class CGGRTileRenderer : public SGGRJobTarget {
public:
    CGGRTileRenderer();

private:
    int m_172[587];
};

void CGGROpenGL::buildTiles(CGGRTileList &tiles, const CGGRMapView *view, int isSynchronous)
{
    CGMapRenderTarget target;
    CGGRStopFlag isStopped;
    float unit = 1.0f / view->pixelsPerUnit(view->m_scale);
    float scale = 1.0f / unit;
    CGGRTransform transform;
    transform.stretch(scale, scale);
    if (!m_tileRenderer)
        m_tileRenderer = new CGGRTileRenderer;
    if (!m_vertexBuffers)
        m_vertexBuffers = new CGVertexBufferManager(0, 0, 0);
    if (!m_backend)
        m_backend = new CGGRVBOBackend(m_vertexBuffers);
    if (isSynchronous) {
        if (m_flatRenderer)
            m_tileCache.release();
        const SGGRJobTransform *projection = m_tileRenderer->view();
        const SGGRJobTransform *screen = m_tileRenderer->screen();
        const int *device = m_tileRenderer->m_164;
        int listener = m_notifiesListener ? m_listener : 0;
        SGGRJobContext context(&target, &isStopped, device, (const SGGRJobTransform *)&transform, projection, screen, view->m_scale, (int)m_backend, 0, 0, listener, 0, m_tileRenderer, 0.0f, 0);
        unsigned count = tiles.count();
        for (unsigned i = 0; i < count; i++) {
            if (!((SGGRBuildTile *)tiles[i])->isQueued())
                buildLists((SGGRBuildTile *)tiles[i], &context);
        }
    } else {
        unsigned count = tiles.count();
        for (unsigned i = 0; i < count; i++) {
            if (!((SGGRBuildTile *)tiles[i])->isQueued()) {
                if (!tiles[i])
                    hbAssertFailed(2334, fileCGGROpenGL);
                if (!m_tileRenderer)
                    hbAssertFailed(2335, fileCGGROpenGL);
                if (!m_backend)
                    hbAssertFailed(2336, fileCGGROpenGL);
                CGGRTile *tile = tiles[i];
                int listener = m_notifiesListener ? m_listener : 0;
                m_tileCache.append(new CGGRBuildJob((SGGRBuildTile *)tile, m_tileRenderer, (const SGGRJobTransform &)transform, view->m_scale, (int)m_backend, listener, view->m_listener));
            }
        }
    }
}
