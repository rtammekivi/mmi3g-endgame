/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: printf=0x08048fc4 __get_errno_ptr=0x0804acc0 eglGetError=0x0804b644 eglMakeCurrent=0x0804ca48 gf_draw_begin=0x08049dc4 gf_draw_blit1=0x08049bb0 gf_draw_blit2=0x08048d94 gf_draw_end=0x0804ca10 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN8CGAGLQnx4blitEP12CGSurfaceQnxRK11CScreenRectRK12CScreenPoint=0x08d07a38 _ZN8CGAGLQnx4blitEP12CGSurfaceQnxRK11CScreenRectS1_RK12CScreenPoint=0x08d07b9c */
#include "CGAGLQnx.h"

extern const char s_0982edfc[] __asm__("s_0982edfc");
extern const char s_0982ee20[] __asm__("s_0982ee20");
extern const char s_0982eea0[] __asm__("s_0982eea0");
extern const char s_0982eec0[] __asm__("s_0982eec0");
extern const char s_0982ef5c[] __asm__("s_0982ef5c");
extern const char s_0982ef80[] __asm__("s_0982ef80");
extern const CHBTraceInfo traceBlit1 __asm__("d_09d0ca30");
extern const CHBTraceInfo traceBlit2 __asm__("d_09d0ca24");
extern const CHBTraceInfo traceMakeUncurrent __asm__("d_09d0c9ac");

void CGAGLQnx::blit(CGSurfaceQnx *surface, const CScreenRect &area, const CScreenPoint &position)
{
    CHBTrace trace(&traceBlit1);
    CHECK_GF(748, gf_draw_begin(surface->m_gfContext), s_0982edfc)
    CHECK_GF(749,
             gf_draw_blit1(surface->m_gfContext, area.x(), area.y(), area.right() - 1, area.bottom() - 1,
                           position.x(), position.y()),
             s_0982ee20)
    gf_draw_end(surface->m_gfContext);
}

void CGAGLQnx::blit(CGSurfaceQnx *source, const CScreenRect &area, CGSurfaceQnx *target,
                    const CScreenPoint &position)
{
    CHBTrace trace(&traceBlit2);
    CHECK_GF(758, gf_draw_begin(target->m_gfContext), s_0982eea0)
    CHECK_GF(761,
             gf_draw_blit2(target->m_gfContext, source->m_gfSurface, target->m_gfSurface, area.x(), area.y(),
                           area.right() - 1, area.bottom() - 1, position.x(), position.y()),
             s_0982eec0)
    gf_draw_end(target->m_gfContext);
    if (source->m_gfAlphaSurface && target->m_gfAlphaSurface) {
        CHECK_GF(769, gf_draw_begin(target->m_gfAlphaContext), s_0982ef5c)
        CHECK_GF(770,
                 gf_draw_blit2(target->m_gfAlphaContext, source->m_gfAlphaSurface, target->m_gfAlphaSurface,
                               area.x(), area.y(), area.right() - 1, area.bottom() - 1, position.x(),
                               position.y()),
                 s_0982ef80)
        gf_draw_end(target->m_gfAlphaContext);
    }
}

void CGAGLQnx::makeUncurrent()
{
    CHBTrace trace(&traceMakeUncurrent);
    if (!eglMakeCurrent(m_display, 0, 0, 0))
        REPORT_EGL_ERROR(813)
}
