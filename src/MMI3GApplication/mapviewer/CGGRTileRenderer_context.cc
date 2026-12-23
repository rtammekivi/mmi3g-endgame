/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14SGGRJobContextC1EP17CGMapRenderTargetPK12CGGRStopFlagPKiPK16SGGRJobTransformS9_S9_fiiiiiPK13SGGRJobTargetfi=0x092efdf8 */
#include "CGGRJobContext.h"
#include "CGGRTileRenderer.h"

SGGRJobContext CGGRTileRenderer::createContext(const CGGRTransform &transform, CGGRTileSource *source, CGMapRenderTarget *target, float scale, const CGGRStopFlag *isStopped, CGGRGraphics *const graphics, int flags, int kind, int level, int width, float longest, int features)
{
    if (!transform.hasSameScale(m_projection))
        setScale(transform, target);
    m_projection = transform;
    int i = m_tiles.count() - 1;
    graphics->begin(target);
    SGGRJobContext context(target, isStopped, (const int *)&m_lineRenderer, (const SGGRJobTransform *)&transform, (const SGGRJobTransform *)&m_view, (const SGGRJobTransform *)&m_screen, scale, (int)graphics, flags, kind, level, width, (const SGGRJobTarget *)this, longest, features);
    for (; i != -1; i--)
        m_tiles[i]->prepare(&context, source);
    return context;
}
