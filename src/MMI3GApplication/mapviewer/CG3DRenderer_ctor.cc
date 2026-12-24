/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV12CG3DRenderer=0x09a0a3d8 _ZN12CG3DRendererC1EP14CGImageFactoryPvP8CGAGLQnxS2_iiP12CGSurfaceQnxP13SGGlobeTargetS6_S6_PK7CHBListIiES6_iii=0x092fb27c _ZN19CGGlobeRendererBaseC2EP14CGImageFactoryP8CGAGLQnxPviP12CGSurfaceQnxS6_S6_PK7CHBListIiES6_=0x0931c1c8 _ZN15CGGlobeSurfacesC1Ev=0x092b2fbc _ZN14CG3DTextureIdsC1Ev=0x08073e7c _ZN16SGGlobePixelRectC1Ev=0x080bbd60 _ZN12CG3DTileListC1Ev=0x092f463c _ZN13CGGlobeCameraC1ERK12SGGlobePointf=0x09334efc _ZN16CG3DVertexCountsC1Ev=0x081231d0 _ZN17SGGlobeHeightAreaC1ERK13SGGlobeVectorRK13SGGlobeExtent=0x092e54c8 _ZN15CGGlobeTileListC1Ev=0x092d2da8 _ZN16SGGlobeRectStateC1Ev=0x0931bb18 _ZN13SGGlobeTargetC1Ev=0x08d0678c _ZN13SGGlobeLayersC1Ev=0x092e478c _ZN11CG3DIndicesC1Ej=0x093c2cf4 _ZN11SG3DHeightsC1ERK9SG3DPointi=0x09353534 _ZN13CG3DModelViewC1EPv=0x09321084 _ZN11CGSyncMutexC1Ev=0x08081b74 _ZN11CG3DFrustumC1Ev=0x092fa6bc _ZN7CHBListI8SG3DTileE7reserveEi=0x092f7400 _ZN7CHBListI8SG3DTileE6resizeEiRKS0_=0x092f74d0 */
#include "CG3DRenderer.h"

template <> void CHBList<SG3DTile>::reserve(int n);
template <> void CHBList<SG3DTile>::resize(int n, const SG3DTile &fill);

enum { StripedKind = 2 };

struct SGGlobeViewSize : public SGGlobePoint {
    SGGlobeViewSize(int width, int height) : SGGlobePoint(width, height) {}
    ~SGGlobeViewSize() {}
};

CG3DRenderer::CG3DRenderer(CGImageFactory *factory, void *const bufferMutex, CGAGLQnx *graphics, void *const images, int const bufferKind, int unknown,
    CGSurfaceQnx *device, SGGlobeTarget *const target, CGSurfaceQnx *painter, CGSurfaceQnx *listener, const CHBList<int> *configurations,
    CGSurfaceQnx *owner, int textureLength, int stripeCount, int isDrawingUnloaded)
    : CGGlobeRendererBase(factory, graphics, images, unknown, device, painter, listener, configurations, owner), m_nearWidth(0),
      m_textureLength(textureLength), m_grid(12, 8), m_stripeSize((double)m_textureLength / m_grid.columns(), (double)m_textureLength / m_grid.rows()), m_3492(0), m_scaledHeight(0),
      m_projection(0), m_camera(SGGlobeViewSize(-1, -1), 1.0f), m_tileWidth(-1), m_tileHeight(-1), m_3796(0), m_depth(-1.0f),
      m_heightArea(SGGlobeVector(-792000.0f, 3444444.5f), SGGlobeExtent(1966080.25f, 3034074.25f)), m_height(0), m_mapScale(0), m_scale(1.0f), m_level(0), m_viewScale(0),
      m_shadowTexture(0), m_meshSource(0), m_3912(0), m_terrain(0), m_cornerCount(224), m_borderCount(6), m_buffer(0), m_fogKind(1),
      m_hasBuffer(0), m_3956(0.00867f), m_3960(1.0f), m_device(target), m_isPerspective(0), m_hasLevels(1), m_firstLevel(0), m_lastLevel(0),
      m_buffered(0), m_4420(0), m_indices(2040), m_4428(0), m_4432(0), m_heightFactor(1.0f), m_isStreamed(0), m_fogTexture(0),
      m_fogStyle(0), m_heights(SG3DPoint(256, 128), 8), m_isCoarse(0), m_modelView(bufferMutex), m_bufferMutex(bufferMutex), m_4524(0), m_5088(0),
      m_faceRenderer(reinterpret_cast<CGFaceRenderer *>(bufferKind)), m_isFlat(0), m_isDrawing(0), m_isImageListChanged(0), m_stripeCount(1), m_isDrawingUnloaded(isDrawingUnloaded),
      m_heightScale(1.0f), m_nextHeightScale(1.0f), m_tunnelHeight(0), m_5128(1)
{
    if (m_context.m_surface->kind() == StripedKind)
        m_stripeCount = stripeCount;
    m_lightX = -1.0f;
    m_lightY = -2.0f;
    m_lightZ = 2.0f;
    m_lightW = 0;
    int count = 187;
    if (m_stripeCount != 1)
        count = 176;
    m_tiles.reserve(count);
    m_tiles.resize(count, SG3DTile());
    m_vertexCounts.reserve((m_cornerCount + m_borderCount) * count * 8);
    m_vertexCounts.resize((m_cornerCount + m_borderCount) * count * 8, 0);
    int levels = 1;
    for (int size = 1; size < m_textureLength; size *= 2)
        levels++;
    if (m_hasLevels)
        m_ids.resize(levels * m_stripeCount, 0);
    else
        m_ids.resize(m_stripeCount, 0);
}
