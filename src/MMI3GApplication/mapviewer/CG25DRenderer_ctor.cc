/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV13CG25DRenderer=0x09a0c3dc _ZN13CG25DRendererC1EP14CGImageFactoryiP8CGAGLQnxPvP14CGFaceRendereriP12CGSurfaceQnxS8_S8_S8_PK7CHBListIiES8_=0x093124fc _ZN19CGGlobeRendererBaseC2EP14CGImageFactoryP8CGAGLQnxPviP12CGSurfaceQnxS6_S6_PK7CHBListIiES6_=0x0931c1c8 _ZN15CGGlobeSurfacesC1Ev=0x092b2fbc _ZN12CG25DBuffersC1EP12CGSurfaceQnxP15CGGlobeSurfacesP8CGAGLQnx=0x09312440 _ZN14CG25DTileCacheC1EP8CGAGLQnxP12CGSurfaceQnxS3_=0x09323b64 _ZN11SG25DMatrixC1Ev=0x093c6644 _ZN13CGGlobeCameraC1ERK12SGGlobePointf=0x09334efc _ZN13SGGlobeLayersC1Ev=0x092e478c _ZN7CHBListIiEC2Ev=0x0805f2ec _ZN7CHBListI18SG25DInstanceGroupEC1Ev=0x0930c43c _ZN16SG25DNamingStateC1Ev=0x0931bb18 _ZN11CScreenRectC1Ev=0x080bbd60 memset=0x0804b7cc */
#include "CG25DRenderer.h"

CG25DRenderer::CG25DRenderer(CGImageFactory *factory, int kind, CGAGLQnx *graphics, void *const images, CGFaceRenderer *faceRenderer, int unknown,
    CGSurfaceQnx *device, CGSurfaceQnx *surface, CGSurfaceQnx *painter, CGSurfaceQnx *const listener, const CHBList<int> *const configurations,
    CGSurfaceQnx *const owner)
    : CGGlobeRendererBase(factory, graphics, images, unknown, device, painter, listener, configurations, owner), m_824(kind),
      m_buffers(painter, &m_surfaces, graphics), m_3496(0), m_tiles(graphics, painter, surface), m_isTextureUpdated(1), m_3648(0), m_3668(0),
      m_mapScale(0), m_fogLevel(0), m_3680(0), m_3684(0), m_aspect(0), m_slope(0), m_eyeHeight(0), m_lightPosition(0), m_texturePosition(0, 0), m_textureSize(0, 0),
      m_3988(0, 0), m_textureScale(0), m_skyScale(90), m_projection(SGGlobePoint(-1, -1), 1), m_4560(0, 0), m_isRendering(0), m_isAreaChanged(0), m_fade(0),
      m_isFading(0), m_4700(0), m_stencilTexture(0), m_tileCount(0), m_faceRenderer(faceRenderer)
{
    m_newGroup.m_group = 0;
    m_newGroup.m_position.set(0, 0);
    m_newGroup.m_size.set(0, 0);
}
