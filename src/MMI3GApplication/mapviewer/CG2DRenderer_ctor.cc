/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV12CG2DRenderer=0x09a0cba0 _ZN12CG2DRendererC1EP14CGImageFactoryPvP8CGAGLQnxS2_iiiiP12CGSurfaceQnxS6_S6_PK7CHBListIiES6_if=0x093179dc _ZN19CGGlobeRendererBaseC2EP14CGImageFactoryP8CGAGLQnxPviP12CGSurfaceQnxS6_S6_PK7CHBListIiES6_=0x0931c1c8 _ZN13CG2DTransformC1Ev=0x08d59844 _ZN11CScreenRectC1Ev=0x080bbd60 _ZN15CGGlobeSurfacesC1Ev=0x092b2fbc _ZN15CGGlobeTileListC1Ev=0x092d2da8 _ZN12CGSurfaceQnxC1Ev=0x08d0678c _ZN11CGSyncMutexC1Ev=0x08081b74 _ZN12CG2DGroupMapC1Ev=0x0930b458 _ZN19CGGlobeBufferedRectC1Ev=0x093c76f4 _ZN15CG2DOverlayListC1Ei=0x09307b4c _ZN10SG2DBoundsC1Ev=0x08d0b728 _ZN15CG2DNamingTilesC1Ei=0x093c2cf4 _ZN10CG2DBufferC1EPv=0x09321084 _ZN15CG2DScrollStateC1Ev=0x09314c78 */
#include "CG2DRenderer.h"

CG2DRenderer::CG2DRenderer(CGImageFactory *factory, void *bufferMutex, CGAGLQnx *graphics, void *images, int bufferWidth, int margin, int bufferKind,
    int unknown, CGSurfaceQnx *device, CGSurfaceQnx *painter, CGSurfaceQnx *listener, const CHBList<int> *configurations, CGSurfaceQnx *owner,
    int isBuffered, float tileScale)
    : CGGlobeRendererBase(factory, graphics, images, unknown, device, painter, listener, configurations, owner), m_bufferWidth(bufferWidth),
      m_972(0, 0), m_3532(0), m_3536(0), m_3636(0), m_3640(0, 0), m_3648(0), m_3656(0, 0), m_3664(0, 0), m_margin(margin), m_3692(0, 0), m_scroll(0, 0),
      m_cancelFlag(0), m_3912(0), m_isBuffered(isBuffered), m_hasTiles(0), m_overlays(0), m_overlay(0), m_group(0), m_3996(0), m_namingTiles(2040),
      m_areVerticesEmpty(1), m_buffer(bufferMutex), m_4052(0), m_4056(0), m_bufferKind(bufferKind),
      m_offset(0, 0), m_scale(-1.0f), m_tileScale(tileScale), m_coverage(0), m_groupCount(0), m_4088(0, 0)
{
    m_context.m_surface->setBuffered(isBuffered);
    m_surface.m_140 = 0;
    if (isBuffered)
        m_surface.m_140 = 1;
    m_surface.setSize(CScreenSize(1, 1));
    m_halfWidth = m_bufferWidth / 2;
    if (m_margin > m_halfWidth)
        m_margin = m_halfWidth;
}
