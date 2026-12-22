/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 printf=0x08048fc4 __get_errno_ptr=0x0804acc0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 glVertexPointer=0x0804b5b8 glDrawArrays=0x08049e50 glEnable=0x0804c1f8 glDisable=0x08049ff4 gf_context_set_rop=0x0804b804 gf_context_set_clipping=0x08049750 gf_draw_rect=0x08049a98 gf_draw_begin=0x08049dc4 gf_draw_end=0x0804ca10 gf_context_set_fgcolor=0x08048f54 gf_context_set_alpha=0x08049d8c gf_context_disable_alpha=0x0804aa04 gf_draw_polyline=0x0804b094 gf_context_disable_clipping=0x0804afec _ZN8CGAGLQnx11setClippingEP12CGSurfaceQnxRK11CScreenRect=0x08d09500 _ZN8CGAGLQnx12clearSurfaceEP12CGSurfaceQnxRK11CScreenRect=0x08d09874 _ZN8CGAGLQnx15disableClippingEP12CGSurfaceQnx=0x08d09680 _ZN8CGAGLQnx15renderRectangleEP12CGSurfaceQnxRK11CScreenRectRK14CGSurfaceColor=0x08d0800c _ZN8CGAGLQnx20renderAlphaRectangleERK11CScreenRectjP12CGSurfaceQnx=0x08d096ec _ZN8CGAGLQnx20renderSolidRectangleEP12CGSurfaceQnxRK11CScreenRectRK14CGSurfaceColor=0x08d099e8 _ZN14CGRenderTarget4lockEv=0x08d0f5f0 */
#include "CGAGLQnx.h"

enum {
    GL_LINE_LOOP = 2,
    GL_TRIANGLES = 4,
    GL_BLEND = 0xbe2,
    GL_FLOAT = 0x1406
};

enum { GF_ALPHA_BLEND = 0x40102, GF_ROP_COPY = 0xcc, GF_ROP_OR = 0xee };

extern "C" {
void glVertexPointer(int size, unsigned type, int stride, const void *pointer);
void glDrawArrays(unsigned mode, int first, int count);
void glEnable(unsigned capability);
void glDisable(unsigned capability);
int gf_context_set_rop(gf_context_t context, int rop);
}

void setDrawColor(const CGSurfaceColor &color) __asm__("FUN_08cf93d0");

extern const char s_0982edfc[] __asm__("s_0982edfc");
extern const char s_0982f02c[] __asm__("s_0982f02c");
extern const char s_0982f400[] __asm__("s_0982f400");
extern const char s_0982f46c[] __asm__("s_0982f46c");
extern const char s_0982f4e0[] __asm__("s_0982f4e0");
extern const char s_0982f508[] __asm__("s_0982f508");
extern const char s_0982f570[] __asm__("s_0982f570");
extern const char s_0982f5d4[] __asm__("s_0982f5d4");
extern const CHBTraceInfo traceRenderRectangle __asm__("d_09d0c994");
extern const CHBTraceInfo traceSetClipping __asm__("d_09d0c940");
extern const CHBTraceInfo traceDisableClipping __asm__("d_09d0c934");
extern const CHBTraceInfo traceRenderAlphaRectangle __asm__("d_09d0c94c");
extern const CHBTraceInfo traceClearSurface __asm__("d_09d0c988");
extern const CHBTraceInfo traceRenderSolidRectangle __asm__("d_09d0c9a0");

void CGAGLQnx::renderRectangle(CGSurfaceQnx *surface, const CScreenRect &area, const CGSurfaceColor &color)
{
    CHBTrace trace(&traceRenderRectangle);
    if (m_isOpenGL) {
        float corners[8];
        corners[0] = area.x();
        corners[1] = area.y();
        corners[2] = area.right();
        corners[3] = area.y();
        corners[4] = area.right();
        corners[5] = area.bottom();
        corners[6] = area.x();
        corners[7] = area.bottom();
        surface->m_target.lock();
        glVertexPointer(2, GL_FLOAT, 2 * sizeof(float), corners);
        setDrawColor(color);
        if (color.alpha() != 255)
            glEnable(GL_BLEND);
        glDrawArrays(GL_LINE_LOOP, 0, 4);
        if (color.alpha() != 255)
            glDisable(GL_BLEND);
        surface->m_target.unlock();
    } else {
        int isBlended = color.alpha() != 255;
        CHECK_GF(1106, gf_draw_begin(surface->m_gfContext), s_0982edfc)
        gf_context_set_fgcolor(surface->m_gfContext, color.value());
        gf_point_t points[4];
        if (isBlended) {
            gf_alpha_t alpha;
            alpha.mode = GF_ALPHA_BLEND;
            alpha.m1 = color.alpha();
            gf_context_set_alpha(surface->m_gfContext, &alpha);
        }
        points[0].x = area.x();
        points[0].y = area.y();
        points[1].x = area.right() - 1;
        points[1].y = area.y();
        points[2].x = area.right() - 1;
        points[2].y = area.bottom() - 1;
        points[3].x = area.x();
        points[3].y = area.bottom() - 1;
        CHECK_GF(1125, gf_draw_polyline(surface->m_gfContext, points, 4, 1), s_0982f02c)
        if (isBlended)
            gf_context_disable_alpha(surface->m_gfContext);
        gf_draw_end(surface->m_gfContext);
    }
}

void CGAGLQnx::setClipping(CGSurfaceQnx *const surface, const CScreenRect &area)
{
    CHBTrace trace(&traceSetClipping);
    if (m_isOpenGL)
        CGAGLBase::setClipping(surface, area);
    else
        CHECK_GF(1568,
                 gf_context_set_clipping(surface->m_gfContext, area.x(), area.y(), area.right() - 1, area.bottom() - 1),
                 s_0982f400)
    if (surface->m_gfAlphaSurface)
        CHECK_GF(1573,
                 gf_context_set_clipping(surface->m_gfAlphaContext, area.x(), area.y(), area.right() - 1,
                                         area.bottom() - 1),
                 s_0982f46c)
}

void CGAGLQnx::disableClipping(CGSurfaceQnx *const surface)
{
    CHBTrace trace(&traceDisableClipping);
    if (m_isOpenGL)
        CGAGLBase::disableClipping(surface);
    else
        gf_context_disable_clipping(surface->m_gfContext);
    if (surface->m_gfAlphaSurface)
        gf_context_disable_clipping(surface->m_gfAlphaContext);
}

void CGAGLQnx::renderAlphaRectangle(const CScreenRect &area, unsigned alpha, CGSurfaceQnx *surface)
{
    CHBTrace trace(&traceRenderAlphaRectangle);
    if (area.size().width() && area.size().height() && surface->m_gfAlphaSurface) {
        CHECK_GF(1531, gf_draw_begin(surface->m_gfAlphaContext), s_0982f4e0)
        gf_context_set_fgcolor(surface->m_gfAlphaContext, alpha);
        CHECK_GF(1533,
                 gf_draw_rect(surface->m_gfAlphaContext, area.x(), area.y(), area.right() - 1, area.bottom() - 1),
                 s_0982f508)
        gf_draw_end(surface->m_gfAlphaContext);
    }
}

void CGAGLQnx::clearSurface(CGSurfaceQnx *surface, const CScreenRect &area)
{
    CHBTrace trace(&traceClearSurface);
    CHECK_GF(1138, gf_draw_begin(surface->m_gfContext), s_0982edfc)
    gf_context_set_fgcolor(surface->m_gfContext, *(const gf_color_t *)&m_clearColor);
    if (int isVisible = area.size().width() && area.size().height())
        CHECK_GF(1143, gf_draw_rect(surface->m_gfContext, area.x(), area.y(), area.right() - 1, area.bottom() - 1),
                 s_0982f570)
    gf_draw_end(surface->m_gfContext);
}

void CGAGLQnx::renderSolidRectangle(CGSurfaceQnx *surface, const CScreenRect &area, const CGSurfaceColor &color)
{
    CHBTrace trace(&traceRenderSolidRectangle);
    if (!area.size().width() || !area.size().height())
        hbAssertFailed(1005, s_0982eb70);
    if (m_isOpenGL) {
        float corners[12];
        corners[0] = area.x();
        corners[1] = area.y();
        corners[2] = area.x();
        corners[3] = area.bottom();
        corners[4] = area.right();
        corners[5] = area.bottom();
        corners[6] = area.x();
        corners[7] = area.y();
        corners[8] = area.right();
        corners[9] = area.bottom();
        corners[10] = area.right();
        corners[11] = area.y();
        surface->m_target.lock();
        glVertexPointer(2, GL_FLOAT, 2 * sizeof(float), corners);
        setDrawColor(color);
        if (color.alpha() != 255)
            glEnable(GL_BLEND);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        if (color.alpha() != 255)
            glDisable(GL_BLEND);
        surface->m_target.unlock();
    } else {
        int isBlended = color.alpha() != 255;
        CHECK_GF(1046, gf_draw_begin(surface->m_gfContext), s_0982edfc)
        gf_context_set_fgcolor(surface->m_gfContext, color.value());
        if (isBlended) {
            gf_alpha_t alpha;
            alpha.mode = GF_ALPHA_BLEND;
            alpha.m1 = color.alpha();
            gf_context_set_alpha(surface->m_gfContext, &alpha);
        }
        CHECK_GF(1055, gf_draw_rect(surface->m_gfContext, area.x(), area.y(), area.right() - 1, area.bottom() - 1),
                 s_0982f570)
        if (isBlended) {
            gf_context_disable_alpha(surface->m_gfContext);
            if (surface->m_hasAlphaChannel) {
                gf_context_set_rop(surface->m_gfContext, GF_ROP_OR);
                CHECK_GF(1062, gf_context_set_fgcolor(surface->m_gfContext, 0xff000000), s_0982f5d4)
                CHECK_GF(1063,
                         gf_draw_rect(surface->m_gfContext, area.x(), area.y(), area.right() - 1, area.bottom() - 1),
                         s_0982f570)
                gf_context_set_rop(surface->m_gfContext, GF_ROP_COPY);
            }
        }
        gf_draw_end(surface->m_gfContext);
    }
}
