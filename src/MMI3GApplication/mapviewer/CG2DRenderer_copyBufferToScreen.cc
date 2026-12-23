/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CScreenRectC1Ev=0x080bbd60 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN8CGAGLQnx12clearSurfaceEP12CGSurfaceQnxRK11CScreenRect=0x08d09874 _ZN8CGAGLQnx4blitEP12CGSurfaceQnxRK11CScreenRectS1_RK12CScreenPoint=0x08d07b9c */
#include "CG2DRenderer.h"

extern const CHBTraceInfo traceCopyBufferToScreen __asm__("d_09d8a384");
int isValid(const CScreenSize &size) __asm__("FUN_08d067f0");

static inline int isFilled(const CScreenSize &size) { return size.width() && size.height(); }

void CG2DRenderer::copyBufferToScreen(const CG2DTransform &view)
{
    CHBTrace trace(&traceCopyBufferToScreen);
    m_buffer.lock(m_tileMutex);
    CScreenRect screen(CScreenPoint((int)(m_view.x() - view.x()), (int)(m_view.y() - view.y())), m_context.surface()->size());
    CScreenRect source = screen.intersect(m_scrollState.m_bufferArea).intersect(m_updateRect);
    CScreenRect covered;
    if (isValid(m_surface.size())) {
        if (isFilled(source.size())) {
            CScreenPoint target = source.origin() - screen.origin();
            m_context.graphics()->blit(&m_surface, source, m_context.surface(), target);
            covered = CScreenRect(target, source.size());
        }
        CScreenRect scrolled = screen.intersect(m_scrollState.m_scrolledArea).intersect(m_updateRect);
        if (isFilled(scrolled.size())) {
            CScreenPoint target = scrolled.origin() - screen.origin();
            {
                CScreenRect area(scrolled.origin() - m_scrollState.m_offset, scrolled.size());
                m_context.graphics()->blit(&m_surface, area, m_context.surface(), target);
            }
            covered.unite(CScreenRect(target, scrolled.size()));
        }
    }
    {
        CScreenRect left(CScreenPoint(0, covered.y()), CScreenSize(covered.x(), covered.size().height()));
        m_context.graphics()->clearSurface(m_context.surface(), left);
    }
    {
        CScreenRect right(CScreenPoint(covered.right(), covered.y()), CScreenSize(m_context.surface()->size().width() - covered.right(), covered.size().height()));
        m_context.graphics()->clearSurface(m_context.surface(), right);
    }
    {
        CScreenRect top(CScreenPoint(0, 0), CScreenSize(m_context.surface()->size().width(), covered.y()));
        m_context.graphics()->clearSurface(m_context.surface(), top);
    }
    {
        CScreenRect bottom(CScreenPoint(0, covered.bottom()), CScreenSize(m_context.surface()->size().width(), m_context.surface()->size().height() - covered.bottom()));
        m_context.graphics()->clearSurface(m_context.surface(), bottom);
    }
    m_buffer.unlock(m_tileMutex);
}
