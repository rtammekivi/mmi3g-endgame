/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV15CGGlobeRenderer=0x09a0925c _ZN15CGGlobeRendererC1EP14CGImageFactoryP8CGAGLQnxPviP12CGSurfaceQnxS6_S6_PK7CHBListIiES6_=0x092e54f8 _ZN19CGGlobeRendererBaseC2EP14CGImageFactoryP8CGAGLQnxPviP12CGSurfaceQnxS6_S6_PK7CHBListIiES6_=0x0931c1c8 _ZN15CGGlobeSurfacesC1Ev=0x092b2fbc _ZN10CGGlobeIdsC1Ev=0x08073e7c _ZN11CScreenRectC1Ev=0x080bbd60 _ZN13CGGlobeCameraC1ERK12SGGlobePointf=0x09334efc _ZN17CGGlobeVertexListC1Ev=0x081231d0 _ZN17SGGlobeHeightAreaC1ERK13SGGlobeVectorRK13SGGlobeExtent=0x092e54c8 _ZN15CGGlobeTileListC1Ev=0x092d2da8 _ZN16SGGlobeRectStateC1Ev=0x0931bb18 _ZN13SGGlobeTargetC1Ev=0x08d0678c _ZN13SGGlobeLayersC1Ev=0x092e478c _ZN13CGGlobeBufferC1Ej=0x093c2cf4 */
#include "CGGlobeRenderer.h"

struct SGGlobeViewSize : public SGGlobePoint {
    SGGlobeViewSize(int width, int height) : SGGlobePoint(width, height) {}
    ~SGGlobeViewSize() {}
};

CGGlobeRenderer::CGGlobeRenderer(CGImageFactory *factory, CGAGLQnx *graphics, void *images, int unknown, CGSurfaceQnx *device, CGSurfaceQnx *painter,
    CGSurfaceQnx *listener, const CHBList<int> *configurations, CGSurfaceQnx *owner)
    : CGGlobeRendererBase(factory, graphics, images, unknown, device, painter, listener, configurations, owner), m_3380(0), m_viewHeight(2048),
      m_textureLength(m_viewHeight / 8), m_7236(0), m_7240(0), m_7244(0), m_projection(0), m_camera(SGGlobeViewSize(-1, -1), 1.0f), m_tileWidth(-1), m_tileHeight(-1),
      m_7544(0), m_7548(-1.0f), m_vertexCount(-1), m_heightArea(SGGlobeVector(0, 0), SGGlobeExtent(0, 0)), m_7588(0, 0), m_7620(0), m_scale(0),
      m_7628(1000), m_7632(30.0f), m_7636(1.0f), m_7640(0), m_heightScale(1.0f), m_7648(0.95f), m_level(0), m_7656(0), m_shadowTexture(0), m_vertices(0),
      m_tileCount(0), m_7704(0), m_hasBuffer(1), m_verticesPerTile(1500), m_buffer(0), m_isTriangulated(0), m_fogMode(2), m_hasBufferObjects(0), m_7748(0.00867f),
      m_7752(1.0f), m_isFlat(0), m_hasLevels(1), m_firstLevel(2), m_lastLevel(0), m_deadline(0), m_7932(50000000), m_isCaptured(0), m_namingTiles(2040), m_isQuickDraw(0)
{
    m_lightX = -1.0f;
    m_lightY = -2.0f;
    m_lightZ = 2.0f;
    m_lightW = 0;
    m_3392 = TileCount;
    if (m_hasBuffer)
        m_vertexData.resize(m_verticesPerTile * 512, 0);
    else
        m_vertexData.resize(m_7628 * 16, 0);
    int levels = 1;
    for (int size = 1; size < m_viewHeight; size *= 2)
        levels++;
    if (m_hasLevels)
        m_ids.resize(levels, 0);
    else
        m_ids.resize(1, 0);
    for (int i = 0; i < TileCount; i++)
        resetTile(m_tiles[i]);
}
