/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CGGROpenGLD1Ev=0x092d660c _ZN10CGGROpenGLD0Ev=0x092d62d8 _ZTV10CGGROpenGL=0x09a06f64 _ZN18CGGRGraphicsDeviceD2Ev=0x093367d0 _ZN13CGGRTileCacheD1Ev=0x0931dcf4 _ZN8CGGRJobsD1Ev=0x08c779a4 _ZN18CGGRSortedTileListD1Ev=0x092d4a2c _ZN11CGGRSurfaceD1Ev=0x08d0844c _ZN16CGGRRendererListD1Ev=0x092d2d40 _ZN13CGGRMapStylesD1Ev=0x092d2d80 _ZN14CGGRFrameQueueD1Ev=0x092ee554 _ZN13CGGRSemaphoreD1Ev=0x08084844 _ZN13CGGRMutexDataD1Ev=0x080847ec _ZN17CGGRGraphicsStateD1Ev=0x093c60d0 _ZN17CGGRSurfaceStylesD1Ev=0x093c4ff4 _ZN12CGGRTileListD1Ev=0x08d33c3c _ZN14CGGRSurfaceIdsD1Ev=0x0804d504 _ZN15CGGRCaptureListD1Ev=0x092a5df0 _ZN15CGGRVertexStoreD1Ev=0x092ad444 _ZdlPv=0x0807e414 _ZN13CHBSortedListIP13CGGRLineStyle14CHBCompareKeysIS1_EED1Ev=0x092d4974 _ZN13CHBSortedListIP13CGGRFillStyle14CHBCompareKeysIS1_EED1Ev=0x092d49f0 _ZN13CHBSortedListIP9CGGRImage14CHBCompareKeysIS1_EED1Ev=0x092d4aa8 _ZN7CHBListIP13CGGRLineStyleEixEi=0x092d4cb8 _ZN7CHBListIP13CGGRFillStyleEixEi=0x092d4d54 */
#include "CGGROpenGL.h"

int isValid(const SGGRPosition &size) __asm__("FUN_08d067f0");

CGGROpenGL::~CGGROpenGL()
{
    m_tile = 0;
    m_releasedTiles = 0;
    while (m_lineStyles.count() > 0)
        removeLineStyle(m_lineStyles[0]);
    while (m_areaStyles.count() > 0)
        removeAreaStyle(m_areaStyles[0]);
    if (m_flatRenderer)
        m_tileCache.release();
    if (m_flatRenderer)
        m_flatRenderer->releaseData();
    if (m_perspectiveRenderer)
        m_perspectiveRenderer->releaseData();
    if (m_detailRenderer)
        m_detailRenderer->releaseData();
    delete m_flatRenderer;
    delete m_perspectiveRenderer;
    delete m_detailRenderer;
    if (m_frameOwner)
        m_frameOwner->release();
    delete m_frameListener;
    if (m_smoothShader != m_plainShader && m_smoothShader != m_texturedShader)
        delete m_smoothShader;
    if (m_texturedShader != m_plainShader)
        delete m_texturedShader;
    delete m_plainShader;
    if (m_vertexStore && m_textures)
        m_vertexStore->detach(m_textures);
    delete m_vertexStore;
    if (isValid(m_window.m_size))
        m_surface.releaseWindow(m_window.m_size);
}
