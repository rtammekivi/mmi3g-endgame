/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZNK7CHBListIiEixEi=0x080d3950 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16SGGlobePixelRectC1Ev=0x080bbd60 _ZN16SGGlobePixelRectaSERKS_=0x080bbd40 _ZN8CGAGLQnx11makeCurrentEP12CGSurfaceQnx=0x08d08be4 _ZN14CGRenderTarget4lockEv=0x08d0f5f0 */
#include "CG25DRenderer.h"

extern int rendererFlags __asm__("d_09a5f68c");
extern const char textOpenGL[] __asm__("s_09a0c678");

enum { KeepNames = 1 };
enum { ModeCount = 13, ModeCity = 3, ModeWaterLine = 7 };

template <> const int &CHBList<int>::operator[](int index) const;

void CG25DRenderer::freeGraphicMemory()
{
    CGSurfaceQnx *surface = m_tiles.surface();
    surface->m_target.lock();
    m_context.graphics()->makeCurrent(surface);
    if (!((rendererFlags & KeepNames) > 0))
        m_context.releaseNames();
    CGMemTrackerScope scope(textOpenGL);
    int configuration = (*m_configurations)[0];
    m_context.graphics()->setConfiguration(configuration);
    m_store.restore();
    m_context.graphics()->activate();
    m_context.graphics()->makeUncurrent();
    surface->m_target.unlock();
    configuration = (*m_configurations)[2];
    m_context.graphics()->setConfiguration(configuration);
    m_tiles.release();
    m_context.graphics()->activate();
}

void CG25DRenderer::allocateGraphicMemory()
{
    if (!((rendererFlags & KeepNames) > 0) && m_context.m_nameView) {
        if (m_context.graphics()->pixelFormat()) {
            int modes[ModeCount];
            for (int i = 0; i < ModeCount; i++)
                modes[i] = 1;
            modes[ModeCity] = 0;
            modes[ModeWaterLine] = 0;
            m_context.m_nameView->setModes(modes);
        } else {
            m_context.m_nameView->setContext(1);
        }
        m_context.m_nameView->setDevice(m_context.m_device);
    }
    int configuration = (*m_configurations)[2];
    m_context.graphics()->setConfiguration(configuration);
    m_tiles.allocate();
    m_context.graphics()->activate();
    m_isAreaChanged = 1;
    m_naming.m_bufferedRect = SGGlobePixelRect();
    cycleFade(1);
}
