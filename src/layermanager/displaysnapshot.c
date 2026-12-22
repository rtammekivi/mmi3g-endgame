#include <string.h>

#include "gf.h"
#include "hblog.h"
#include "snapshot.h"
#include "surfacecache.h"

#define ROP_COPY 0xcc
#define ROP_OR 0xee

#define PREVIOUS_SURFACE(layer) \
    ((layer)->current == 1 ? (layer)->surface0 : (layer)->current == 2 ? (layer)->surface1 : (layer)->surface2)

#define PREVIOUS_ALPHA_SURFACE(layer)                                              \
    ((layer)->current == 1 ? (layer)->alphaSurface0 : (layer)->current == 2 ? (layer)->alphaSurface1 \
                                                                            : (layer)->alphaSurface2)

void saveDisplay(Display *display, const char *filename, gf_dev_t device, Chip chip)
{
    gf_context_t context;
    gf_surface_t surface;
    gf_surface_t alphaSurface;
    unsigned i;

    if (display == NULL)
        return;
    if (filename == NULL)
        return;
    if (gf_context_create(&context) != GF_ERR_OK) {
        hb_error("gf_context_create() failed\n");
        return;
    }
    if (chip == CHIP_CARMINE16) {
        if (surfaceCreate(&surface, device, display->info.xres, display->info.yres, GF_FORMAT_BGRA8888, NULL, 1) !=
            GF_ERR_OK) {
            hb_error("gf_surface_create() failed\n");
            surface = NULL;
            return;
        }
    } else {
        if (surfaceCreate(&surface, device, display->info.xres, display->info.yres, display->info.format, NULL, 1) !=
            GF_ERR_OK) {
            hb_error("gf_surface_create() failed\n");
            surface = NULL;
            return;
        }
    }
    if (gf_context_set_surface(context, surface) != GF_ERR_OK) {
        hb_error("gf_context_set_surface() failed\n");
        surfaceFree(surface, 0, 1);
        surface = NULL;
        return;
    }
    gf_context_set_fgcolor(context, 0xff000000);
    if (gf_draw_begin(context) != GF_ERR_OK) {
        hb_error("gf_draw_begin() failed\n");
        surfaceFree(surface, 0, 1);
        surface = NULL;
        return;
    }
    gf_draw_rect(context, 0, 0, display->info.xres - 1, display->info.yres - 1);
    gf_draw_flush(context);
    gf_draw_end(context);
    if (chip == CHIP_CARMINE || chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24 || chip == CHIP_FPGA16 ||
        chip == CHIP_FPGA) {
        if (gf_display_snapshot(display->display, 0, 0, 0, display->info.xres - 1, display->info.yres - 1, surface) !=
            GF_ERR_OK) {
            surfaceFree(surface, 0, 1);
            hb_error("gf_display_snapshot() failed\n");
            return;
        }
    } else {
        for (i = display->firstLayer; i < display->info.nlayers; i++) {
            Layer *layer = &display->layers[i];

            if (layer->enabled && !layer->video) {
                Displayable *single;

                alphaSurface = NULL;
                single = NULL;
                if (layer->displayableCount == 1)
                    single = layer->displayables->data;
                if (layer->transparent || layer->opacity < 255) {
                    gf_alpha_t alpha;

                    memset(&alpha, 0, sizeof(alpha));
                    if (chip == CHIP_CORAL) {
                        if (layer->opacity == 255) {
                            alphaSurface = PREVIOUS_ALPHA_SURFACE(layer);
                        } else {
                            gf_alpha_t fade;

                            memset(&fade, 0, sizeof(fade));
                            if (surfaceCreate(&alphaSurface, device, layer->x2 - layer->x1 + 1,
                                              layer->y2 - layer->y1 + 1, GF_FORMAT_BYTE, NULL, 65) != GF_ERR_OK) {
                                hb_error("gf_surface_create() failed\n");
                                surfaceFree(surface, 0, 1);
                                alphaSurface = NULL;
                                surface = NULL;
                                return;
                            }
                            if (gf_context_set_surface(context, alphaSurface) != GF_ERR_OK) {
                                hb_error("gf_context_set_surface() failed\n");
                                surfaceFree(surface, 0, 1);
                                surfaceFree(alphaSurface, 0, 1);
                                alphaSurface = NULL;
                                surface = NULL;
                                return;
                            }
                            if (gf_draw_begin(context) != GF_ERR_OK) {
                                hb_error("gf_draw_begin() failed\n");
                                surfaceFree(surface, 0, 1);
                                surfaceFree(alphaSurface, 0, 1);
                                alphaSurface = NULL;
                                surface = NULL;
                                return;
                            }
                            if (layer->transparent) {
                                gf_draw_blit2(context, PREVIOUS_ALPHA_SURFACE(layer), NULL, 0, 0,
                                              layer->x2 - layer->x1, layer->y2 - layer->y1, 0, 0);
                            } else {
                                gf_context_set_fgcolor_native(context, 255);
                                gf_draw_rect(context, 0, 0, layer->x2 - layer->x1, layer->y2 - layer->y1);
                            }
                            fade.mode = 0x40102;
                            fade.m1 = ~layer->opacity;
                            gf_context_set_alpha(context, &fade);
                            gf_context_set_fgcolor_native(context, 0);
                            gf_draw_rect(context, 0, 0, layer->x2 - layer->x1, layer->y2 - layer->y1);
                            gf_context_disable_alpha(context);
                            gf_draw_flush(context);
                            gf_draw_end(context);
                        }
                        if (single != NULL && (single->flags & DISPLAYABLE_PREMULTIPLIED))
                            alpha.mode = 0x80602;
                        else
                            alpha.mode = 0x80102;
                        alpha.map = alphaSurface;
                        gf_context_set_alpha(context, &alpha);
                    } else if (chip == CHIP_EMP || chip == CHIP_VMWARE) {
                        if (single != NULL && (single->flags & DISPLAYABLE_PREMULTIPLIED))
                            alpha.mode = 0x50602;
                        else
                            alpha.mode = 0x50102;
                        alpha.m1 = layer->opacity;
                        gf_context_set_alpha(context, &alpha);
                    }
                }
                if (gf_context_set_surface(context, surface) != GF_ERR_OK) {
                    hb_error("gf_context_set_surface() failed\n");
                    surfaceFree(surface, 0, 1);
                    surface = NULL;
                    if (chip == CHIP_CORAL && layer->transparent && layer->opacity < 255) {
                        surfaceFree(alphaSurface, 0, 1);
                        alphaSurface = NULL;
                    }
                    return;
                }
                if (single != NULL && single->chroma.mode) {
                    gf_chroma_t chroma;

                    chroma.mode = single->chroma.mode;
                    chroma.color0 = single->chroma.color0;
                    chroma.color1 = single->chroma.color1;
                    gf_context_set_chroma(context, &chroma);
                }
                if (gf_draw_begin(context) != GF_ERR_OK) {
                    hb_error("gf_draw_begin() failed\n");
                    surfaceFree(surface, 0, 1);
                    surface = NULL;
                    if (chip == CHIP_CORAL && layer->transparent && layer->opacity < 255) {
                        surfaceFree(alphaSurface, 0, 1);
                        alphaSurface = NULL;
                    }
                    return;
                }
                gf_draw_blit2(context, PREVIOUS_SURFACE(layer), NULL, 0, 0, layer->x2 - layer->x1,
                              layer->y2 - layer->y1, layer->x1, layer->y1);
                gf_context_disable_alpha(context);
                gf_draw_flush(context);
                gf_draw_end(context);
                if (single != NULL && single->chroma.mode)
                    gf_context_disable_chroma(context);
                if (chip == CHIP_CORAL && layer->transparent && layer->opacity < 255)
                    surfaceFree(alphaSurface, 0, 1);
            }
        }
        if (chip == CHIP_CORAL) {
            if (gf_context_set_surface(context, surface) != GF_ERR_OK) {
                hb_error("gf_context_set_surface() failed\n");
                surfaceFree(surface, 0, 1);
                surface = NULL;
                return;
            }
            gf_context_set_fgcolor_native(context, 0x8000);
            gf_context_set_rop(context, ROP_OR);
            if (gf_draw_begin(context) != GF_ERR_OK) {
                hb_error("gf_draw_begin() failed\n");
                surfaceFree(surface, 0, 1);
                surface = NULL;
                return;
            }
            gf_draw_rect(context, 0, 0, display->info.xres - 1, display->info.yres - 1);
            gf_draw_flush(context);
            gf_draw_end(context);
            gf_context_set_rop(context, ROP_COPY);
        }
    }
    if (chip == CHIP_CARMINE || chip == CHIP_CARMINE24 || chip == CHIP_CARMINE16) {
        if (gf_context_set_surface(context, surface) != GF_ERR_OK) {
            hb_error("gf_context_set_surface() failed\n");
            surfaceFree(surface, 0, 1);
            surface = NULL;
            return;
        }
        gf_context_set_fgcolor_native(context, 0xff0000);
        gf_context_set_rop(context, ROP_OR);
        if (gf_draw_begin(context) != GF_ERR_OK) {
            hb_error("gf_draw_begin() failed\n");
            surfaceFree(surface, 0, 1);
            surface = NULL;
            return;
        }
        gf_draw_rect(context, 0, 0, display->info.xres - 1, display->info.yres - 1);
        gf_draw_flush(context);
        gf_draw_end(context);
        gf_context_set_rop(context, ROP_COPY);
    }
    saveSurface(filename, surface);
    surfaceFree(surface, 0, 1);
}

void saveDisplayable(Displayable *displayable, const char *filename, gf_dev_t device, Chip chip)
{
    gf_surface_t surface;
    gf_surface_t copy;
    gf_surface_info_t info;
    gf_surface_info_t copyInfo;
    int x;
    int y;

    if (displayable == NULL)
        return;
    if (filename == NULL)
        return;
    surface = displayable->current != 0 ? displayable->surface1 : displayable->surface0;
    if (chip == CHIP_CARMINE || chip == CHIP_CARMINE24 || chip == CHIP_CARMINE16) {
        gf_surface_get_info(surface, &info);
        if (surfaceCreate(&copy, device, displayable->w, displayable->h, info.format, NULL, 1) != 0) {
            hb_error("gf_surface_create() failed\n");
            copy = NULL;
            return;
        }
        gf_surface_get_info(copy, &copyInfo);
        if (chip == CHIP_CARMINE || chip == CHIP_CARMINE24) {
            unsigned char *src = info.vaddr;
            unsigned char *dst = copyInfo.vaddr;
            for (y = 0; y < info.h; y++) {
                for (x = 0; x < info.w; x++) {
                    dst[x * 4] = src[x * 4 + 1];
                    dst[x * 4 + 1] = src[x * 4 + 2];
                    dst[x * 4 + 2] = src[x * 4 + 3];
                    dst[x * 4 + 3] = src[x * 4];
                }
                src += info.stride;
                dst += info.stride;
            }
        } else {
            unsigned short *src = info.vaddr;
            unsigned short *dst = copyInfo.vaddr;
            for (y = 0; y < info.h; y++) {
                for (x = 0; x < info.w; x++)
                    dst[x] = (src[x] >> 1) | ((src[x] & 1) << 15);
                src += info.stride / 2;
                dst += info.stride / 2;
            }
        }
        saveSurface(filename, copy);
        surfaceFree(copy, 0, 1);
    } else if (surface != NULL) {
        saveSurface(filename, surface);
    }
}

void saveDisplayableAlpha(Displayable *displayable, const char *filename)
{
    gf_surface_t surface;

    if (displayable == NULL)
        return;
    if (filename == NULL)
        return;
    surface = displayable->current != 0 ? displayable->alphaSurface1 : displayable->alphaSurface0;
    if (surface != NULL)
        saveSurface(filename, surface);
}
