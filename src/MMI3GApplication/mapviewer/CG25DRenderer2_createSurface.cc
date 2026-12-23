/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-cse-follow-jumps -fno-cse-skip-blocks */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CGAGLQnx7cleanupEP12CGSurfaceQnx=0x08d078dc _ZN8CGAGLQnx16setConfigurationEi=0x08d075c4 _ZN11CScreenRectC1Ev=0x080bbd60 _ZNK7CHBListIiEixEi=0x080d3950 */
#include "CG25DRenderer2.h"

template <> const int &CHBList<int>::operator[](int i) const;

void CG25DRenderer2::createSurface(const CScreenSize &size)
{
    const int &configuration = (*m_configurations)[2];
    m_context.graphics()->setConfiguration(configuration);
    CGMemTrackerScope scope(rendererName);
    CGSurfaceQnx *surface = m_target.m_surface;
    if (!surface) {
        hbAssertFailed(224, fileCG25DRenderer2);
    } else {
        if (surface->size().width() && surface->size().height())
            m_context.graphics()->cleanup(m_target.m_surface);
        m_target.m_surface->m_hasZBuffer = m_target.m_kind == Offscreen;
        m_target.m_surface->m_size = (const CGSurfaceSize &)size;
        m_context.graphics()->createPbuffer(m_target.m_surface);
    }
    m_hasSurface = 1;
    m_context.graphics()->activate();
}
