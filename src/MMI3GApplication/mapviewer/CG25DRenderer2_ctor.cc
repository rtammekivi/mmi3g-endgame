/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV14CG25DRenderer2=0x09a0bedc _ZN14CG25DRenderer2C1EP14CGImageFactoryP8CGAGLQnxPviP12CGSurfaceQnxS6_S6_PK7CHBListIiES6_i=0x0930b470 _ZN19CGGlobeRendererBaseC2EP14CGImageFactoryP8CGAGLQnxPviP12CGSurfaceQnxS6_S6_PK7CHBListIiES6_=0x0931c1c8 _ZN15CGGlobeSurfacesC1Ev=0x092b2fbc _ZN11CScreenRectC1Ev=0x080bbd60 _ZN11SG25DMatrixC1Ev=0x093c6644 _ZN13CGGlobeCameraC1ERK12SGGlobePointf=0x09334efc _ZN12CG2DGroupMapC1Ev=0x0930b458 _ZN14CG25DHighlightC1Ei=0x0932677c _ZN17SG25DBufferedRectC1Ev=0x09306f00 _ZN15CG2DOverlayListC1Ei=0x09307b4c _ZN17CGMapRenderTargetC1Ev=0x08d0678c _Znwj=0x0807e738 */
#include "CG25DRenderer2.h"

class CGMapRenderTarget {
public:
    CGMapRenderTarget();

private:
    int m_0[38];
};

inline SG25DTarget::SG25DTarget(int kind)
    : m_overlays(0), m_kind(kind), m_surface(kind ? (CGSurfaceQnx *)new CGMapRenderTarget : 0)
{
}

CG25DRenderer2::CG25DRenderer2(CGImageFactory *factory, CGAGLQnx *graphics, void *images, int unknown, CGSurfaceQnx *device, CGSurfaceQnx *painter,
    CGSurfaceQnx *listener, const CHBList<int> *configurations, CGSurfaceQnx *owner, int kind)
    : CGGlobeRendererBase(factory, graphics, images, unknown, device, painter, listener, configurations, owner), m_824(0), m_nearWidth(0), m_viewDistance(0),
      m_farHeight(0), m_skyHeight(0), m_horizon(0), m_eyeHeight(0), m_scale(0), m_pitch(0), m_camera(SGGlobePoint(-1, -1), 1), m_isFinished(0), m_group(0),
      m_tileCount(0), m_highlight(0), m_overlay(0), m_target(kind), m_buffer(bufferFor(kind)), m_viewCenter(0, 0), m_hasSurface(0),
      m_4028(0)
{
}
