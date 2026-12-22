#include <string.h>

#include "blend.h"
#include "hblog.h"
#include "layermanager.h"
#include "surfacecache.h"

#define CURRENT_SURFACE(displayable) \
    ((displayable)->current ? (displayable)->surface1 : (displayable)->surface0)

#define CURRENT_ALPHA_SURFACE(displayable) \
    ((displayable)->current ? (displayable)->alphaSurface1 : (displayable)->alphaSurface0)

#define hasAlphaSurfaces() \
    (chip == CHIP_CORAL || chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24 || chip == CHIP_FPGA16)

#define selectSurface(surface)                                                       \
    if (gf_context_set_surface(gfContext, surface) != GF_ERR_OK) {                   \
        hb_error("renderLayerDisplayable: gf_context_set_surface() failed");         \
        return;                                                                      \
    }

#define beginDraw()                                                         \
    if (gf_draw_begin(gfContext) != GF_ERR_OK) {                            \
        hb_error("renderLayerDisplayable: gf_draw_begin() failed");         \
        return;                                                             \
    }

#define blitRegion(surface)                                                                                \
    gf_draw_blit2(gfContext, surface, NULL, srcX, srcY, srcX + srcW - 1, srcY + srcH - 1, dstX1, dstY1)

void mergeDisplayable(Layer *layer, Displayable *displayable, int x, int y, int index)
{
    gf_chroma_t chroma;
    gf_alpha_t alpha;
    gf_alpha_t fade;
    gf_surface_t mask;
    DisplaySettings *settings;
    int opacity = 255;
    int offsetX = 0;
    int offsetY = 0;
    int srcX;
    int srcY;
    int srcW;
    int srcH;
    int dstX1;
    int dstY1;
    int dstX2;
    int dstY2;
    int straightAlpha = 0;
    int differs = 1;

    if (layer == NULL || displayable == NULL || LAYER_SURFACE(layer, layer->current) == NULL)
        return;
    if (layer->display->info.xres == displayable->w && layer->display->info.yres == displayable->h)
        differs = 0;
    chroma.mode = displayable->chroma.mode;
    chroma.color0 = displayable->chroma.color0;
    chroma.color1 = displayable->chroma.color1;
    srcX = displayable->source.x;
    srcY = displayable->source.y;
    srcW = displayable->source.w;
    srcH = displayable->source.h;
    settings = findSettings(displayable, layer->display);
    if (settings != NULL) {
        offsetX = settings->x;
        offsetY = settings->y;
        opacity = settings->opacity;
    }
    dstX1 = x + offsetX;
    dstY1 = y + offsetY;
    dstX2 = offsetX + srcW + x - 1;
    dstY2 = offsetY + srcH + y - 1;
    if (layer->displayableCount > 1 && layer->transparent && !(displayable->flags & DISPLAYABLE_PREMULTIPLIED))
        straightAlpha = 1;

    if (layer->displayableCount == 2 && layer->display->state == 2 && layer->displayables->next == NULL) {
        selectSurface(LAYER_SURFACE(layer, layer->current));
        beginDraw();
        blitRegion(CURRENT_SURFACE(displayable));
        gf_draw_flush(gfContext);
        gf_draw_end(gfContext);
        if ((displayable->flags & DISPLAYABLE_TRANSPARENT) && hasAlphaSurfaces()
            && LAYER_ALPHA_SURFACE(layer, layer->current) != NULL) {
            selectSurface(LAYER_ALPHA_SURFACE(layer, layer->current));
            beginDraw();
            blitRegion(CURRENT_ALPHA_SURFACE(displayable));
            gf_draw_flush(gfContext);
            gf_draw_end(gfContext);
        }
    } else if (layer->displayableCount == 1 && !layer->merged) {
        selectSurface(LAYER_SURFACE(layer, layer->current));
        if (chroma.mode)
            gf_context_set_chroma(gfContext, &chroma);
        beginDraw();
        blitRegion(CURRENT_SURFACE(displayable));
        gf_draw_flush(gfContext);
        gf_draw_end(gfContext);
        if (chroma.mode)
            gf_context_disable_chroma(gfContext);
        if ((displayable->flags & DISPLAYABLE_TRANSPARENT) && hasAlphaSurfaces()
            && LAYER_ALPHA_SURFACE(layer, layer->current) != NULL) {
            selectSurface(LAYER_ALPHA_SURFACE(layer, layer->current));
            beginDraw();
            blitRegion(CURRENT_ALPHA_SURFACE(displayable));
            if (opacity < 255 && hasAlphaSurfaces()) {
                memset(&alpha, 0, sizeof(alpha));
                alpha.mode = 0x40102;
                alpha.m1 = 255 - opacity;
                gf_context_set_alpha(gfContext, &alpha);
                gf_context_set_fgcolor_native(gfContext, 0);
                gf_draw_rect(gfContext, dstX1, dstY1, dstX2, dstY2);
                gf_draw_flush(gfContext);
                gf_context_disable_alpha(gfContext);
            }
            gf_draw_flush(gfContext);
            gf_draw_end(gfContext);
        }
    } else if (!straightAlpha) {
        mask = NULL;
        if ((displayable->flags & DISPLAYABLE_TRANSPARENT) || opacity < 255) {
            memset(&alpha, 0, sizeof(alpha));
            if (hasAlphaSurfaces()) {
                if (opacity == 255) {
                    mask = CURRENT_ALPHA_SURFACE(displayable);
                } else if (!(displayable->flags & DISPLAYABLE_TRANSPARENT)) {
                    mask = CURRENT_ALPHA_SURFACE(displayable);
                    selectSurface(mask);
                    beginDraw();
                    gf_context_set_fgcolor_native(gfContext, opacity);
                    gf_draw_rect(gfContext, 0, 0, displayable->w - 1, displayable->h - 1);
                    gf_draw_flush(gfContext);
                    gf_draw_end(gfContext);
                } else {
                    memset(&fade, 0, sizeof(fade));
                    if (chip == CHIP_FPGA16 && differs) {
                        if (surfaceCreate(&mask, device, displayable->w, displayable->h, GF_FORMAT_BYTE, NULL, 65)
                            != GF_ERR_OK) {
                            hb_error("renderLayerDisplayable: gf_surface_create() failed");
                            return;
                        }
                    } else {
                        if (surfaceCreateLayer(&mask, &layer->layer, 1, 0, displayable->w, displayable->h,
                                               GF_FORMAT_BYTE, NULL, 65) != GF_ERR_OK) {
                            hb_error("renderLayerDisplayable: gf_surface_create() failed");
                            return;
                        }
                    }
                    selectSurface(mask);
                    beginDraw();
                    gf_draw_blit2(gfContext, CURRENT_ALPHA_SURFACE(displayable), NULL, 0, 0, displayable->w - 1,
                                  displayable->h - 1, 0, 0);
                    fade.mode = 0x40102;
                    fade.m1 = 255 - opacity;
                    gf_context_set_alpha(gfContext, &fade);
                    gf_context_set_fgcolor_native(gfContext, 0);
                    gf_draw_rect(gfContext, 0, 0, displayable->w - 1, displayable->h - 1);
                    gf_context_disable_alpha(gfContext);
                    gf_draw_flush(gfContext);
                    gf_draw_end(gfContext);
                }
                if (displayable->flags & DISPLAYABLE_PREMULTIPLIED)
                    alpha.mode = 0x80602;
                else
                    alpha.mode = 0x80102;
                alpha.map = mask;
                gf_context_set_alpha(gfContext, &alpha);
            } else if (chip == CHIP_FPGA || chip == CHIP_CARMINE || chip == CHIP_EMP || chip == CHIP_WINSIM
                       || chip == CHIP_VMWARE) {
                if (displayable->flags & DISPLAYABLE_PREMULTIPLIED)
                    alpha.mode = 0x602;
                else
                    alpha.mode = 0x102;
                if (displayable->flags & DISPLAYABLE_TRANSPARENT)
                    alpha.mode |= 0x10000;
                if (opacity < 255) {
                    alpha.mode |= 0x40000;
                    alpha.m1 = opacity;
                }
                gf_context_set_alpha(gfContext, &alpha);
            } else if (chip == CHIP_ATLAS) {
                if (verbose)
                    hb_warning("renderLayerDisplayable: global alpha blit on ATLAS not supported");
            }
        }
        selectSurface(LAYER_SURFACE(layer, layer->current));
        if (chroma.mode)
            gf_context_set_chroma(gfContext, &chroma);
        beginDraw();
        blitRegion(CURRENT_SURFACE(displayable));
        gf_context_disable_alpha(gfContext);
        gf_draw_flush(gfContext);
        gf_draw_end(gfContext);
        if (chroma.mode)
            gf_context_disable_chroma(gfContext);
        if (mask != NULL && (displayable->flags & DISPLAYABLE_TRANSPARENT) && opacity < 255) {
            if (chip == CHIP_FPGA16 && differs)
                surfaceFree(mask, 0, 0);
            else
                surfaceFree(mask, 1, 0);
        }
    } else if (!(displayable->flags & DISPLAYABLE_TRANSPARENT) && opacity == 255) {
        selectSurface(LAYER_SURFACE(layer, layer->current));
        if (chroma.mode)
            gf_context_set_chroma(gfContext, &chroma);
        beginDraw();
        blitRegion(CURRENT_SURFACE(displayable));
        gf_draw_flush(gfContext);
        gf_draw_end(gfContext);
        if (chroma.mode)
            gf_context_disable_chroma(gfContext);
        if (hasAlphaSurfaces() && LAYER_ALPHA_SURFACE(layer, layer->current) != NULL) {
            selectSurface(LAYER_ALPHA_SURFACE(layer, layer->current));
            beginDraw();
            gf_context_set_fgcolor_native(gfContext, 255);
            gf_draw_rect(gfContext, dstX1, dstY1, dstX2, dstY2);
            gf_draw_flush(gfContext);
            gf_draw_end(gfContext);
        }
    } else if (index == 0 && opacity == 255) {
        selectSurface(LAYER_SURFACE(layer, layer->current));
        if (chroma.mode)
            gf_context_set_chroma(gfContext, &chroma);
        beginDraw();
        blitRegion(CURRENT_SURFACE(displayable));
        gf_draw_flush(gfContext);
        gf_draw_end(gfContext);
        if (chroma.mode)
            gf_context_disable_chroma(gfContext);
        if (hasAlphaSurfaces() && LAYER_ALPHA_SURFACE(layer, layer->current) != NULL) {
            selectSurface(LAYER_ALPHA_SURFACE(layer, layer->current));
            beginDraw();
            blitRegion(CURRENT_ALPHA_SURFACE(displayable));
            gf_draw_flush(gfContext);
            gf_draw_end(gfContext);
        }
    } else if (!mergeDisabled) {
        if (LAYER_ALPHA_SURFACE(layer, layer->current) == NULL)
            return;
        gf_draw_begin(gfContext);
        gf_draw_finish(gfContext);
        gf_draw_end(gfContext);
        if (chip == CHIP_CORAL) {
            blendArgb1555(LAYER_SURFACE(layer, layer->current), LAYER_ALPHA_SURFACE(layer, layer->current),
                          CURRENT_SURFACE(displayable), CURRENT_ALPHA_SURFACE(displayable), opacity, dstX1, dstY1,
                          srcX, srcY, srcW, srcH);
        } else if (chip == CHIP_CARMINE16) {
            blendRgba5551(LAYER_SURFACE(layer, layer->current), LAYER_ALPHA_SURFACE(layer, layer->current),
                          CURRENT_SURFACE(displayable), CURRENT_ALPHA_SURFACE(displayable), opacity, dstX1, dstY1,
                          srcX, srcY, srcW, srcH);
        } else if (chip == CHIP_CARMINE) {
            blendArgb8888(LAYER_SURFACE(layer, layer->current), CURRENT_SURFACE(displayable), opacity, dstX1, dstY1,
                          srcX, srcY, srcW, srcH);
        } else if (chip == CHIP_FPGA || chip == CHIP_EMP || chip == CHIP_WINSIM || chip == CHIP_VMWARE) {
            blendBgra8888(LAYER_SURFACE(layer, layer->current), CURRENT_SURFACE(displayable), opacity, dstX1, dstY1,
                          srcX, srcY, srcW, srcH);
        } else if (chip == CHIP_ATLAS) {
        } else if (chip == CHIP_CARMINE24) {
            blendArgb8888Alpha(LAYER_SURFACE(layer, layer->current), LAYER_ALPHA_SURFACE(layer, layer->current),
                               CURRENT_SURFACE(displayable), CURRENT_ALPHA_SURFACE(displayable), opacity, dstX1,
                               dstY1, srcX, srcY, srcW, srcH);
        } else if (chip == CHIP_FPGA16) {
            blendArgb1555(LAYER_SURFACE(layer, layer->current), LAYER_ALPHA_SURFACE(layer, layer->current),
                          CURRENT_SURFACE(displayable), CURRENT_ALPHA_SURFACE(displayable), opacity, dstX1, dstY1,
                          srcX, srcY, srcW, srcH);
        }
    }
}
