/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: printf=0x08048fc4 eglGetError=0x0804b644 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 _ZN9CHBStringC1Ev=0x08077ef0 _Znwj=0x0807e738 _ZN12CGSurfaceQnxC1Ev=0x08d0678c _ZN14CGRenderTarget4lockEv=0x08d0f5f0 _ZN24CGGlobalGFInitialization3getERP7_gf_devRP8CHBMutexRPvS7_R15CGDisplayFormatR13CGDisplayInfoRP10gf_display=0x08d0a0b4 _ZN8CGAGLQnx11initSurfaceEP12CGSurfaceQnx=0x08d08cd4 _ZN8CGAGLQnx11makeCurrentEP12CGSurfaceQnx=0x08d08be4 _ZN8CGAGLQnx4initEv=0x08d0a914 _ZN9CGAGLBase10detectModeEv=0x08d0dfa4 */
#include "CGAGLQnx.h"

void CGAGLQnx::init()
{
    CGDisplayInfo info;
    CGGlobalGFInitialization::get(m_device, m_mutex, m_display, m_config, m_displayFormat, info, m_gfDisplay);
    CGMutexLock lock(&graphicsMutex);
    if (!sharedSurface) {
        sharedSurface = new CGSurfaceQnx;
        sharedSurface->m_size = CGSurfaceSize(1, 1);
        initSurface(sharedSurface);
    }
    graphicsCount++;
    sharedSurface->m_target.lock();
    makeCurrent(sharedSurface);
    detectMode();
    makeUncurrent();
    sharedSurface->m_target.unlock();
}
