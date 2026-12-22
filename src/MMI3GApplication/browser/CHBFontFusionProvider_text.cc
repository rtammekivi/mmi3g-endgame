/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c gf_context_disable_alpha=0x0804aa04 gf_context_set_alpha=0x08049d8c gf_context_set_fgcolor=0x08048f54 gf_draw_begin=0x08049dc4 gf_draw_end=0x0804ca10 gf_draw_flush=0x08048f1c gf_draw_rect=0x08049a98 gf_surface_attach=0x0804c71c gf_surface_free=0x0804a390 T2K_MeasureTextInX=0x0804a898 FF_GlyphExists=0x08048bd4 FF_CM_RenderGlyph=0x0804c2d8 T2K_TransformXFunits=0x0804cfc0 T2K_PurgeMemory=0x0804c460 gf_surface_reattach=0x0804c850 gf_draw_bitmap=0x0804cb60 __fpscr_values=0x09a61230 */
#include "CHBFontFusionProvider.h"
#include "gf.h"

extern const char s_file[] __asm__("s_094f2050");
extern const char s_wrongId[] __asm__("s_094f2170");
extern const char s_purgeError[] __asm__("s_094f223c");
extern const char s_noFont[] __asm__("s_094f2150");
extern const char s_noFontData[] __asm__("s_094f218c");
extern const char s_noDevice[] __asm__("s_094f21b4");
extern const char s_noContext[] __asm__("s_094f21d0");
extern const char s_noActiveScaler[] __asm__("s_094f21f0");
extern const char s_attachError[] __asm__("s_094f2214");
extern const char s_reattachError[] __asm__("s_094f2264");
extern const char s_rectError[] __asm__("s_094f228c");
extern const char s_bitmapError[] __asm__("s_094f22ac");

extern const CHBTraceInfo traceDraw __asm__("d_09cd9ac8");
extern const CHBTraceInfo traceMeasure __asm__("d_09cd9ad4");


void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern "C" {
int T2K_MeasureTextInX(FontScaler *scaler, const unsigned short *text, short *kerning, unsigned count);
int FF_GlyphExists(FontScaler *scaler, unsigned short character, unsigned short command, int *error);
void FF_CM_RenderGlyph(void *cache, unsigned short font, FontScaler **scaler, unsigned short character, int x, int y,
                       unsigned char greyScale, unsigned short command, int *error);
void T2K_TransformXFunits(FontScaler *scaler, short units, int *x, int *y);
void T2K_PurgeMemory(FontScaler *scaler, int level, int *error);
}

extern "C" {
int gf_surface_reattach(gf_surface_t surface, int width, int height, int stride, const gf_palette_t *palette,
                        void *address, unsigned flags);
int gf_draw_bitmap(gf_context_t context, const unsigned char *bitmap, int stride, int startBit, int x, int y,
                   int width, int height, int transparent);
}

int CHBFontFusionProvider::drawText(CHBString text, CHBFont *font, int x, int y, int color, int)
{
    CHBTrace trace(&traceDraw);
    if (!font) {
        hbAssertFailed(656, s_file);
        trace.error(s_noFont);
        return 0;
    }
    int first = 1;
    int count = text.length();
    int id;
    int useSurface = m_manager->config(0) != 0;
    gf_dev_t device = (gf_dev_t)m_manager->config(1);
    gf_context_t context = (gf_context_t)m_manager->config(2);
    gf_surface_t surface = 0;
    int fontId = font->m_data->m_id;
    int index = m_ids.indexOf(fontId);
    if (index == -1) {
        trace.error(s_wrongId);
        return 0;
    }
    id = m_ids[index];
    if (!font->m_data) {
        trace.error(s_noFontData);
        return 0;
    }
    if (!device) {
        trace.error(s_noDevice);
        return 0;
    }
    if (!context) {
        trace.error(s_noContext);
        return 0;
    }
    short kerning[count];
    unsigned short characters[count];
    for (int i = 0; i < count; i++) {
        characters[i] = text.charAt(i);
        kerning[i] = 0;
    }
    T2K_MeasureTextInX(m_scaler, characters, kerning, count);
    if (!m_scaler) {
        trace.error(s_noActiveScaler);
        return 0;
    }
    gf_alpha_t alpha;
    if (useSurface) {
        if (gf_surface_attach(&surface, device, 0, 0, 0, 8, 0, 0, 0)) {
            trace.error(s_attachError);
            return 0;
        }
        alpha.reserved0[1] = 0;
        alpha.mode = 0x80102;
        alpha.reserved0[0] = 0;
    }
    gf_context_set_fgcolor(context, color);
    x <<= 16;
    y <<= 16;
    m_scaler->m_72 = 1;
    y += m_scaler->m_ascent;
    y += m_scaler->m_lineGap;
    y = (short)((y + 0x8000) >> 16);
    for (int i = 0; i < count; i++) {
        unsigned short character = text.charAt(i);
        if (character && FF_GlyphExists(m_scaler, character, 130, &m_error)) {
            FF_CM_RenderGlyph(m_cache, id, &m_scaler, character, 0, 0, useSurface ? 3 : 0, 130, &m_error);
            if (!m_error) {
                unsigned char *pixels;
                if (m_scaler->m_pixels)
                    pixels = m_scaler->m_pixels;
                else
                    pixels = m_scaler->m_bitmap;
                if (pixels) {
                    int dx;
                    int dy;
                    T2K_TransformXFunits(m_scaler, kerning[i], &dx, &dy);
                    x += dx;
                    if (first) {
                        first = 0;
                        if (m_scaler->m_left < 0)
                            x -= m_scaler->m_left << 10;
                    }
                    int left = (short)((x + 0x8000) >> 16) + (m_scaler->m_left >> 6);
                    int top = y - (m_scaler->m_top >> 6);
                    if (useSurface) {
                        if (gf_surface_reattach(surface, m_scaler->m_width, m_scaler->m_height, m_scaler->m_rowBytes,
                                                0, pixels, 0))
                            trace.warning(s_reattachError);
                        alpha.map = surface;
                        gf_context_set_alpha(context, &alpha);
                        if (!gf_draw_begin(context)) {
                            if (gf_draw_rect(context, left, top, left + m_scaler->m_width - 1,
                                             top + m_scaler->m_height - 1))
                                trace.warning(s_rectError);
                            if (!gf_draw_flush(context))
                                gf_draw_end(context);
                        }
                        gf_context_disable_alpha(context);
                    } else if (!gf_draw_begin(context)) {
                        if (gf_draw_bitmap(context, pixels, m_scaler->m_rowBytes, 0, left, top, m_scaler->m_width,
                                           m_scaler->m_height, useSurface))
                            trace.warning(s_bitmapError);
                        if (!gf_draw_flush(context))
                            gf_draw_end(context);
                    }
                }
            }
            x += m_scaler->m_advance;
            T2K_PurgeMemory(m_scaler, 1, &m_error);
            if (m_error) {
                trace.error(s_purgeError, m_error);
                break;
            }
        }
    }
    if (useSurface && surface)
        gf_surface_free(surface);
    return 1;
}

int CHBFontFusionProvider::measureText(CHBString text, CHBFont *font)
{
    CHBTrace trace(&traceMeasure);
    if (!font) {
        hbAssertFailed(553, s_file);
        return 0;
    }
    int width = 0;
    int count = text.length();
    int id;
    int i;
    int first = 1;
    int useSurface = m_manager->config(0) != 0;
    int fontId = font->m_data->m_id;
    int index = m_ids.indexOf(fontId);
    if (index == -1) {
        trace.error(s_wrongId);
        return 0;
    }
    id = m_ids[index];
    if (!count || !m_scaler)
        return 0;
    unsigned short characters[count];
    short kerning[count];
    for (i = 0; i < count; i++) {
        characters[i] = text.charAt(i);
        kerning[i] = 0;
    }
    T2K_MeasureTextInX(m_scaler, characters, kerning, count);
    m_scaler->m_72 = 1;
    for (i = 0; i < count; i++) {
        unsigned short character = text.charAt(i);
        if (character && FF_GlyphExists(m_scaler, character, 130, &m_error)) {
            FF_CM_RenderGlyph(m_cache, id, &m_scaler, character, 0, 0, useSurface ? 3 : 0, 130, &m_error);
            if (!m_error) {
                int dx;
                int dy;
                T2K_TransformXFunits(m_scaler, kerning[i], &dx, &dy);
                width += dx;
                if (first) {
                    first = 0;
                    if (m_scaler->m_left < 0)
                        width -= m_scaler->m_left << 10;
                }
                width += m_scaler->m_advance;
                T2K_PurgeMemory(m_scaler, 1, &m_error);
                if (m_error) {
                    trace.error(s_purgeError, m_error);
                    break;
                }
            }
        }
    }
    width = (short)((width + 0x8000) >> 16);
    if ((font->m_style & 2) != 0) {
        double slant = lineHeight(font) * 0.21255f;
        width += (int)slant;
    }
    return width;
}
