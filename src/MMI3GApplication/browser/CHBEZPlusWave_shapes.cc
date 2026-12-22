/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c gf_context_disable_clipping=0x0804afec gf_context_set_clipping=0x08049750 gf_context_set_fgcolor=0x08048f54 gf_context_set_penwidth=0x0804cfa4 gf_draw_begin=0x08049dc4 gf_draw_end=0x0804ca10 gf_draw_flush=0x08048f1c gf_draw_poly_fill=0x08049c58 gf_draw_polyline=0x0804b094 gf_draw_rect=0x08049a98 */
#define CHBSTRING_SIZED_CTOR
#include "CHBEZWorkerThread.h"
#include "CHBFontManager.h"

extern const char s_file[] __asm__("s_094f2d90");
extern const char s_empty[] __asm__("d_094f32a4");
extern const char s_flushError[] __asm__("s_094f32a8");
extern const char s_arcFlushError[] __asm__("s_094f3980");
extern const char s_fillPolygon[] __asm__("s_094f325c");
extern const char s_fillPolygonNotReady[] __asm__("s_094f3274");
extern const char s_fillPolygonBegin[] __asm__("s_094f32c4");
extern const char s_fillPolygonMessage[] __asm__("s_094f32f4");
extern const char s_framePolygon[] __asm__("s_094f3310");
extern const char s_framePolygonNotReady[] __asm__("s_094f3328");
extern const char s_framePolygonBegin[] __asm__("s_094f3358");
extern const char s_framePolygonMessage[] __asm__("s_094f3388");
extern const char s_drawLine[] __asm__("s_094f33a4");
extern const char s_drawLineNotReady[] __asm__("s_094f33d4");
extern const char s_drawLineBegin[] __asm__("s_094f3400");
extern const char s_drawLineMessage[] __asm__("s_094f342c");
extern const char s_frameRectNotReady[] __asm__("s_094f3444");
extern const char s_frameRect[] __asm__("s_094f3470");
extern const char s_frameRectBegin[] __asm__("s_094f349c");
extern const char s_frameRectMessage[] __asm__("s_094f34cc");
extern const char s_fillRectNotReady[] __asm__("s_094f38b0");
extern const char s_fillRect[] __asm__("s_094f38dc");
extern const char s_fillRectBegin[] __asm__("s_094f390c");
extern const char s_fillRectMessage[] __asm__("s_094f3938");
extern const char s_fillArc[] __asm__("s_094f396c");
extern const char s_fillArcBegin[] __asm__("s_094f399c");
extern const char s_fillArcMessage[] __asm__("s_094f39c8");
extern const char s_frameArc[] __asm__("s_094f39dc");
extern const char s_frameArcBegin[] __asm__("s_094f39f0");
extern const char s_frameArcMessage[] __asm__("s_094f3a1c");

extern const CHBTraceInfo traceShape __asm__("d_09cd9b28");
extern const CHBTraceInfo traceFillRect __asm__("d_09cd9b34");
extern const CHBTraceInfo traceArc __asm__("d_09cd9b1c");

void *allocateMemory(unsigned size) __asm__("FUN_0805e5e0");
void freeMemory(void *memory) __asm__("FUN_0805e7a0");

static inline int isEqual(int a, int b)
{
    return a == b;
}

void CHBEZPlusWave::fillRect(int, const CBrowserRect *rect, int color)
{
    CHBTrace trace(&traceFillRect);
    if (!rect) {
        hbAssertFailed(941, s_file);
        return;
    }
    if (!m_ok && !m_context) {
        trace.warning(s_fillRectNotReady);
        return;
    }
    trace.info(s_fillRect, rect->x, rect->y, rect->width, rect->height, color);
    m_message = s_empty;
    m_errors.reset();
    m_errors.add(CBrowserGfErrors::setClipping,
                 gf_context_set_clipping(m_context, rect->x + m_barWidth, rect->y,
                                         rect->x + rect->width + m_barWidth - 1, rect->y + rect->height - 1));
    gf_context_set_fgcolor(m_context, color);
    if (gf_draw_begin(m_context) == 0) {
        m_errors.add(CBrowserGfErrors::drawRect, gf_draw_rect(m_context, rect->x + m_barWidth, rect->y,
                                  rect->x + rect->width + m_barWidth - 1, rect->y + rect->height - 1));
        if (gf_draw_flush(m_context) == 0)
            gf_draw_end(m_context);
        else
            m_message.append(s_flushError);
    } else {
        trace.warning(s_fillRectBegin);
    }
    gf_context_disable_clipping(m_context);
    m_message.append(m_errors.text());
    if (m_message.length())
        trace.warning(s_fillRectMessage, m_message.c_str());
    *m_redraw = 1;
    if (m_ready) {
        if (rect->x == 0 && rect->y == 0 && m_width == rect->width && isEqual(m_height, rect->height) & isEqual(color, 0xffffff)) {
            if (!(*m_handlers)[m_window])
                hbAssertFailed(1017, s_file);
            else
                (*m_handlers)[m_window]->clear(m_window);
        }
    } else if (color != 0xffffff) {
        notifyDraw();
    }
}

void CHBEZPlusWave::frameRect(int, const CBrowserRect *rect, const CBrowserRect *clip, int color, int width)
{
    CHBTrace trace(&traceShape);
    if ((!rect && (hbAssertFailed(1039, s_file), 1)) || (!clip && (hbAssertFailed(1039, s_file), 1)))
        return;
    gf_point_t points[4];
    clearMemory(points, 0, sizeof(points));
    points[0].x = rect->x + m_barWidth;
    points[0].y = rect->y;
    points[1].x = points[0].x + rect->width;
    points[1].y = points[0].y;
    points[2].x = points[1].x;
    points[2].y = points[0].y + rect->height;
    points[3].x = points[0].x;
    points[3].y = points[2].y;
    if (!m_ok && !m_context) {
        trace.warning(s_frameRectNotReady);
        return;
    }
    trace.info(s_frameRect, rect->x, rect->y, rect->width, rect->height);
    m_message = s_empty;
    m_errors.reset();
    m_errors.add(CBrowserGfErrors::setClipping,
                 gf_context_set_clipping(m_context, clip->x + m_barWidth, clip->y,
                                         clip->x + clip->width + m_barWidth - 1, clip->y + clip->height - 1));
    m_errors.add(CBrowserGfErrors::setPenWidth, gf_context_set_penwidth(m_context, width));
    gf_context_set_fgcolor(m_context, color);
    if (gf_draw_begin(m_context) == 0) {
        m_errors.add(CBrowserGfErrors::drawPolyline, gf_draw_polyline(m_context, points, 4, 1));
        if (gf_draw_flush(m_context) == 0)
            gf_draw_end(m_context);
        else
            m_message.append(s_flushError);
    } else {
        trace.warning(s_frameRectBegin);
    }
    gf_context_disable_clipping(m_context);
    m_message.append(m_errors.text());
    if (m_message.length())
        trace.warning(s_frameRectMessage, m_message.c_str());
    *m_redraw = 1;
    notifyDraw();
}

void CHBEZPlusWave::drawLine(int, int x1, int y1, int x2, int y2, const CBrowserRect *clip, int color)
{
    CHBTrace trace(&traceShape);
    if (!clip) {
        hbAssertFailed(1122, s_file);
        return;
    }
    trace.info(s_drawLine, clip->x, clip->y, clip->width, clip->height);
    gf_point_t points[2];
    clearMemory(points, 0, sizeof(points));
    points[0].x = x1 + m_barWidth;
    points[0].y = y1;
    points[1].x = x2 + m_barWidth;
    points[1].y = y2;
    if (!m_ok && !m_context) {
        trace.warning(s_drawLineNotReady);
        return;
    }
    m_message = s_empty;
    m_errors.reset();
    m_errors.add(CBrowserGfErrors::setClipping,
                 gf_context_set_clipping(m_context, clip->x + m_barWidth, clip->y,
                                         clip->x + clip->width + m_barWidth, clip->y + clip->height));
    gf_context_set_fgcolor(m_context, color);
    if (gf_draw_begin(m_context) == 0) {
        m_errors.add(CBrowserGfErrors::drawPolyline, gf_draw_polyline(m_context, points, 2, 0));
        if (gf_draw_flush(m_context) == 0)
            gf_draw_end(m_context);
        else
            m_message.append(s_flushError);
    } else {
        trace.warning(s_drawLineBegin);
    }
    gf_context_disable_clipping(m_context);
    m_message.append(m_errors.text());
    if (m_message.length())
        trace.warning(s_drawLineMessage, m_message.c_str());
    *m_redraw = 1;
    notifyDraw();
}

void CHBEZPlusWave::framePolygon(int, int count, const int *points, int, const CBrowserRect *clip, int color,
                                 int dx, int dy)
{
    CHBTrace trace(&traceShape);
    if ((!clip && (hbAssertFailed(1195, s_file), 1)) || (!points && (hbAssertFailed(1195, s_file), 1)))
        return;
    trace.info(s_framePolygon);
    if (!m_ok && !m_context) {
        trace.warning(s_framePolygonNotReady);
        return;
    }
    gf_point_t *target = (gf_point_t *)allocateMemory(count * sizeof(gf_point_t));
    for (int i = 0; i < count; i++) {
        target[i].x = *points++ + dx + m_barWidth;
        target[i].y = *points++ + dy;
    }
    m_message = s_empty;
    m_errors.reset();
    m_errors.add(CBrowserGfErrors::setClipping,
                 gf_context_set_clipping(m_context, clip->x + m_barWidth, clip->y,
                                         clip->x + clip->width + m_barWidth, clip->y + clip->height));
    gf_context_set_fgcolor(m_context, color);
    if (gf_draw_begin(m_context) == 0) {
        m_errors.add(CBrowserGfErrors::drawPolyline, gf_draw_polyline(m_context, target, count, 1));
        if (gf_draw_flush(m_context) == 0)
            gf_draw_end(m_context);
        else
            m_message.append(s_flushError);
    } else {
        trace.warning(s_framePolygonBegin);
    }
    gf_context_disable_clipping(m_context);
    m_message.append(m_errors.text());
    if (m_message.length())
        trace.warning(s_framePolygonMessage, m_message.c_str());
    freeMemory(target);
    *m_redraw = 1;
    notifyDraw();
}

void CHBEZPlusWave::fillPolygon(int, int count, const int *points, const CBrowserRect *clip, int color, int dx,
                                int dy)
{
    CHBTrace trace(&traceShape);
    if ((!clip && (hbAssertFailed(1273, s_file), 1)) || (!points && (hbAssertFailed(1273, s_file), 1)))
        return;
    trace.info(s_fillPolygon);
    if (!m_ok && !m_context) {
        trace.warning(s_fillPolygonNotReady);
        return;
    }
    gf_point_t *target = (gf_point_t *)allocateMemory(count * sizeof(gf_point_t));
    for (int i = 0; i < count; i++) {
        target[i].x = *points++ + dx + m_barWidth;
        target[i].y = *points++ + dy;
    }
    m_message = s_empty;
    m_errors.reset();
    m_errors.add(CBrowserGfErrors::setClipping,
                 gf_context_set_clipping(m_context, clip->x + m_barWidth, clip->y,
                                         clip->x + clip->width + m_barWidth, clip->y + clip->height));
    gf_context_set_fgcolor(m_context, color);
    if (gf_draw_begin(m_context) == 0) {
        m_errors.add(CBrowserGfErrors::drawPolyFill, gf_draw_poly_fill(m_context, target, count));
        if (gf_draw_flush(m_context) == 0)
            gf_draw_end(m_context);
        else
            m_message.append(s_flushError);
    } else {
        trace.warning(s_fillPolygonBegin);
    }
    gf_context_disable_clipping(m_context);
    m_message.append(m_errors.text());
    if (m_message.length())
        trace.warning(s_fillPolygonMessage, m_message.c_str());
    freeMemory(target);
    *m_redraw = 1;
    notifyDraw();
}

void CHBEZPlusWave::fillArc(int, const CBrowserRect *rect, int start, int sweep, const CBrowserRect *clip, int color)
{
    CHBTrace trace(&traceArc);
    trace.info(s_fillArc);
    if ((!clip && (hbAssertFailed(1467, s_file), 1)) || (!rect && (hbAssertFailed(1467, s_file), 1)))
        return;
    gf_point_t *points;
    int count;
    calculateArc(rect, start, sweep, &points, &count);
    m_message = s_empty;
    m_errors.reset();
    m_errors.add(CBrowserGfErrors::setClipping,
                 gf_context_set_clipping(m_context, clip->x + m_barWidth, clip->y,
                                         clip->x + clip->width + m_barWidth, clip->y + clip->height));
    gf_context_set_fgcolor(m_context, color);
    if (gf_draw_begin(m_context) == 0) {
        m_errors.add(CBrowserGfErrors::drawPolyFill, gf_draw_poly_fill(m_context, points, count));
        if (gf_draw_flush(m_context) == 0)
            gf_draw_end(m_context);
        else
            m_message.append(s_arcFlushError);
    } else {
        trace.warning(s_fillArcBegin);
    }
    gf_context_disable_clipping(m_context);
    m_message.append(m_errors.text());
    if (m_message.length())
        trace.warning(s_fillArcMessage, m_message.c_str());
    freeMemory(points);
    *m_redraw = 1;
    notifyDraw();
}

void CHBEZPlusWave::frameArc(int, const CBrowserRect *rect, int start, int sweep, const CBrowserRect *clip, int color)
{
    CHBTrace trace(&traceArc);
    if ((!rect && (hbAssertFailed(1399, s_file), 1)) || (!clip && (hbAssertFailed(1399, s_file), 1)))
        return;
    trace.info(s_frameArc);
    gf_point_t *points;
    int count;
    calculateArc(rect, start, sweep, &points, &count);
    m_message = s_empty;
    m_errors.reset();
    m_errors.add(CBrowserGfErrors::setClipping,
                 gf_context_set_clipping(m_context, clip->x + m_barWidth, clip->y,
                                         clip->x + clip->width + m_barWidth, clip->y + clip->height));
    gf_context_set_fgcolor(m_context, color);
    if (gf_draw_begin(m_context) == 0) {
        m_errors.add(CBrowserGfErrors::drawPolyline, gf_draw_polyline(m_context, points, count, 1));
        if (gf_draw_flush(m_context) == 0)
            gf_draw_end(m_context);
        else
            m_message.append(s_arcFlushError);
    } else {
        trace.warning(s_frameArcBegin);
    }
    gf_context_disable_clipping(m_context);
    m_message.append(m_errors.text());
    if (m_message.length())
        trace.warning(s_frameArcMessage, m_message.c_str());
    *m_redraw = 1;
    notifyDraw();
    freeMemory(points);
}
