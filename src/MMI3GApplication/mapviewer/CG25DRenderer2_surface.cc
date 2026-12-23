/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CGAGLQnx7cleanupEP12CGSurfaceQnx=0x08d078dc _ZN8CGAGLQnx16setConfigurationEi=0x08d075c4 _ZN11CScreenRectC1Ev=0x080bbd60 _ZNK7CHBListIiEixEi=0x080d3950 */
#include "CG25DRenderer2.h"

template <> const int &CHBList<int>::operator[](int i) const;

extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glMatrixMode(unsigned mode) __asm__("FUN_0804a0d4");
extern "C" void glPopMatrix() __asm__("FUN_0804b564");

enum {
    GL_LIGHTING = 0xb50,
    GL_MODELVIEW = 0x1700,
    GL_PROJECTION = 0x1701
};

void CG25DRenderer2::cleanupSurface()
{
    if (m_target.isValid())
        m_context.graphics()->cleanup(m_target.m_buffer);
}

void CG25DRenderer2::releaseSurface()
{
    m_highlight.release();
    CGMemTrackerScope scope(rendererName);
    if (m_target.hasSurface()) {
        if (!m_target.m_surface) {
            hbAssertFailed(212, fileCG25DRenderer2);
        } else {
            m_context.graphics()->cleanup(m_target.m_surface);
            m_surfaceArea = CScreenRect();
        }
    }
}

void CG25DRenderer2::endMapDrawing()
{
    glDisable(GL_LIGHTING);
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    m_painter->finish();
    renderSurface()->m_target.unlock();
}
