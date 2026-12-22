/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c abs=0x0804cdac gf_context_disable_alpha=0x0804aa04 gf_context_disable_clipping=0x0804afec gf_context_set_alpha=0x08049d8c gf_context_set_clipping=0x08049750 gf_draw_begin=0x08049dc4 gf_draw_blit1=0x08049bb0 gf_draw_blit2=0x08048d94 gf_draw_blitscaled=0x08049424 gf_draw_end=0x0804ca10 gf_draw_flush=0x08048f1c gf_surface_attach=0x0804c71c gf_surface_free=0x0804a390 */
#define CHBSTRING_SIZED_CTOR
#include "CHBEZWorkerThread.h"
#include "CHBFontManager.h"

extern const char s_file[] __asm__("s_094f2d90");
extern const char s_copy[] __asm__("s_094f31c0");
extern const char s_blit1Error[] __asm__("s_094f3208");
extern const char s_flushFailed[] __asm__("s_094f3224");
extern const char s_beginFailed[] __asm__("s_094f3240");
extern const char s_noStretching[] __asm__("s_094f3628");
extern const char s_stretchBlt[] __asm__("s_094f3668");
extern const char s_stretchBltNotReady[] __asm__("s_094f36c4");
extern const char s_stretchBltAttachError[] __asm__("s_094f36f0");
extern const char s_stretchBltNoClipping[] __asm__("s_094f3720");
extern const char s_stretchBltError[] __asm__("s_094f3748");
extern const char s_bitBlt[] __asm__("s_094f377c");
extern const char s_bitBltNotReady[] __asm__("s_094f37c8");
extern const char s_bitBltAttachError[] __asm__("s_094f37f0");
extern const char s_bitBltError[] __asm__("s_094f381c");
extern const char s_copyArea[] __asm__("s_094f3844");
extern const char s_copyAreaNotReady[] __asm__("s_094f3884");

extern const CHBTraceInfo traceCopy __asm__("d_09cd9b88");
extern const CHBTraceInfo traceStretch __asm__("d_09cd9b70");
extern const CHBTraceInfo traceBitBlt __asm__("d_09cd9b7c");

int absolute(int value) __asm__("abs");

void CHBEZPlusWave::copy(gf_context_t context, const CBrowserRect *rect, int dx, int dy)
{
    CHBTrace trace(&traceCopy);
    if (!rect) {
        hbAssertFailed(1688, s_file);
        return;
    }
    trace.info(s_copy, context, m_surface, rect->x, rect->y, rect->width, rect->height, dx, dy);
    int height = absolute(dy);
    int width = absolute(dx);
    int x1, x2, x;
    if (dx > 0) {
        x1 = rect->x;
        x2 = rect->x + rect->width - width - 1;
        x = rect->x + width;
    } else {
        x1 = rect->x + width;
        x2 = rect->x + rect->width - 1;
        x = rect->x;
    }
    int y1, y2, y;
    if (dy > 0) {
        y1 = rect->y;
        y2 = rect->y + rect->height - height - 1;
        y = rect->y + height;
    } else {
        y1 = rect->y + height;
        y2 = rect->y + rect->height - 1;
        y = rect->y;
    }
    x1 += m_barWidth;
    x2 += m_barWidth;
    x += m_barWidth;
    if (gf_draw_begin(context) == 0) {
        if (gf_draw_blit1(context, x1, y1, x2, y2, x, y))
            trace.warning(s_blit1Error);
        if (gf_draw_flush(context) == 0)
            gf_draw_end(context);
        else
            trace.warning(s_flushFailed);
    } else {
        trace.warning(s_beginFailed);
    }
}

void CHBEZPlusWave::copyArea(int context, const CBrowserRect *rect, int dx, int dy)
{
    CHBTrace trace(&traceCopy);
    if (!rect) {
        hbAssertFailed(367, s_file);
    } else {
        trace.info(s_copyArea, m_context, m_surface, rect->x, rect->y, rect->width, rect->height);
        if (!m_ok && !m_context) {
            trace.warning(s_copyAreaNotReady);
            return;
        }
        if (context != 1)
            hbAssertFailed(383, s_file);
        copy(m_context, rect, dx, dy);
        *m_redraw = 1;
        notifyDraw();
    }
}

void CHBEZPlusWave::bitBlt(int context, int x, int y, void *image, int, int width, int height,
                           const CBrowserRect *target)
{
    CHBTrace trace(&traceBitBlt);
    if ((!image && (hbAssertFailed(400, s_file), 1)) || (!target && (hbAssertFailed(400, s_file), 1)))
        return;
    trace.info(s_bitBlt, x, y, width, height, target->x, target->y, target->width, target->height, m_window);
    if (!m_ok && !m_context) {
        trace.warning(s_bitBltNotReady);
        return;
    }
    if (context != 1)
        hbAssertFailed(435, s_file);
    gf_palette_t palette;
    clearMemory(&palette, 0, sizeof(palette));
    gf_surface_t surface;
    clearMemory(&surface, 0, sizeof(surface));
    gf_alpha_t alpha;
    clearMemory(&alpha, 0, sizeof(alpha));
    alpha.mode = 0x10201;
    gf_context_set_alpha(m_context, &alpha);
    int pitch = width * 4;
    if (gf_surface_attach(&surface, m_device, width, height, pitch, 0x1420, &palette, image, 0)) {
        trace.warning(s_bitBltAttachError);
        return;
    }
    if (gf_draw_begin(m_context) == 0) {
        if (gf_draw_blit2(m_context, surface, m_surface, x, y, x + target->width - 1, y + target->height - 1,
                          target->x + m_barWidth, target->y)) {
            trace.warning(s_bitBltError);
            return;
        }
        if (gf_draw_flush(m_context) == 0)
            gf_draw_end(m_context);
    }
    gf_context_disable_alpha(m_context);
    if (m_ownsSurface > 0)
        gf_surface_free(surface);
    *m_redraw = 1;
    notifyDraw();
}

void CHBEZPlusWave::stretchBlt(int context, const CBrowserRect *source, void *image, int stride, int width, int height,
                               const CBrowserRect *target)
{
    CHBTrace trace(&traceStretch);
    if ((!source && (hbAssertFailed(523, s_file), 1)) || (!image && (hbAssertFailed(523, s_file), 1)) ||
        (!target && (hbAssertFailed(523, s_file), 1)))
        return;
    if (source->width == target->width && source->height == target->height) {
        trace.info(s_noStretching);
        bitBlt(context, source->x, source->y, image, stride, width, height, target);
        return;
    }
    trace.info(s_stretchBlt, width, height, source->x, source->y, source->width, source->height, target->x, target->y,
               target->width, target->height);
    if (!m_ok && !m_context) {
        trace.warning(s_stretchBltNotReady);
        return;
    }
    if (context != 1)
        hbAssertFailed(557, s_file);
    gf_palette_t palette;
    clearMemory(&palette, 0, sizeof(palette));
    gf_surface_t surface;
    clearMemory(&surface, 0, sizeof(surface));
    gf_alpha_t alpha;
    clearMemory(&alpha, 0, sizeof(alpha));
    alpha.mode = 0x10201;
    gf_context_set_alpha(m_context, &alpha);
    if (gf_surface_attach(&surface, m_device, width, height, width * 4, 0x1420, &palette, image, 0)) {
        trace.warning(s_stretchBltAttachError);
        return;
    }
    int error = 0;
    if (gf_context_set_clipping(m_context, target->x + m_barWidth, target->y,
                                target->x + target->width + m_barWidth - 1, target->y + target->height - 1))
        trace.warning(s_stretchBltNoClipping);
    if (gf_draw_begin(m_context) == 0) {
        error = gf_draw_blitscaled(m_context, surface, m_surface, source->x, source->y, source->x + source->width - 1,
                                   source->y + source->height - 1, target->x + m_barWidth, target->y,
                                   target->x + target->width + m_barWidth - 1, target->y + target->height - 1);
        if (gf_draw_flush(m_context) == 0)
            gf_draw_end(m_context);
    }
    gf_context_disable_clipping(m_context);
    if (error) {
        trace.warning(s_stretchBltError);
        return;
    }
    gf_context_disable_alpha(m_context);
    if (m_ownsSurface > 0)
        gf_surface_free(surface);
    *m_redraw = 1;
    notifyDraw();
}
