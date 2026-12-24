/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListIiEixEi=0x0805f3e4 _ZN7CHBListIiEaSERKS0_=0x0842bea0 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 */
#include "CG25DRenderer.h"
#include "CGGRTile.h"
#include "CHBTrace.h"

extern "C" double floor(double value) __asm__("FUN_08049558");
extern "C" double ceil(double value) __asm__("FUN_080494b0");

extern const CHBTraceInfo traceRenderTextures __asm__("d_09d8a340");
extern const char textNewTile[] __asm__("s_09a0c738");

template <> int &CHBList<int>::operator[](int index);
template <> CHBList<int> &CHBList<int>::operator=(const CHBList<int> &other);

struct SG25DContext {
    int fontCache() const { return m_hasFonts ? m_fontCache : 0; }
    int flags() const { return m_flags; }
    float minimumScale() const { return m_minimumScale; }

    int m_0[6];
    int m_hasFonts;
    int m_28[336];
    int m_fontCache;
    int m_flags;
    int m_1380[3];
    float m_minimumScale;
};

static inline const SG25DContext *contextOf(const SGGlobeContext &context)
{
    return reinterpret_cast<const SG25DContext *>(context.m_factory);
}

void CG25DRenderer::renderTextures()
{
    CHBTrace trace(&traceRenderTextures);
    for (int i = 0; i < m_visibleTiles.count(); i++) {
        CGGRTile *tile = reinterpret_cast<CGGRTile *>(m_visibleTiles[i]);
        if (!tile || !tile->isReady() || tile->m_68)
            continue;
        const SGGRTileInfo &id = tile->m_info;
        trace.info(textNewTile, i, id.m_level, id.m_tile, tile->m_info.m_isEmpty, tile);
        const CGGRTransform &transform = tile->m_transform;
        SGGRPoint from = transform * SGGRPoint(tile->m_limits.m_from.x(), tile->m_limits.m_from.y());
        SGGRPoint to = transform * SGGRPoint(tile->m_limits.m_to.x(), tile->m_limits.m_to.y());
        if (from.m_x < to.m_x && from.m_y < to.m_y) {
            CScreenPoint topLeft((int)floor(from.m_x), (int)floor(from.m_y));
            CScreenPoint bottomRight((int)ceil(to.m_x), (int)ceil(to.m_y));
            m_tiles.setArea(CScreenRect(topLeft, CScreenSize(bottomRight.m_x - topLeft.m_x, bottomRight.m_y - topLeft.m_y)));
        }
    }
    m_buffers.m_tiles = m_visibleTiles;
    m_buffers.m_highlightWidth = m_styles ? m_styles->m_style->m_highlightWidth : 0;
    float zoom = m_styles ? m_styles->m_camera.pose().zoom() : 1.0f;
    m_buffers.m_models = m_models;
    m_isTextureUpdated = m_tiles.update(&m_buffers, zoom, m_corners, m_textureCorners, m_texturePosition, m_textureSize, m_tileCount, 0, contextOf(m_context)->fontCache(), contextOf(m_context)->minimumScale(), contextOf(m_context)->flags(), m_styles ? m_styles->m_viewKind : 0, m_592);
}
