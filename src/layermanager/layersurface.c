#include "hblog.h"
#include "layermanager.h"
#include "surfacecache.h"

#define LAYER_SURFACE_SLOT(layer, field)                             \
    ((layer)->current == 0 ? &(layer)->field[0]                      \
                           : (layer)->current == 1 ? &(layer)->field[1] : &(layer)->field[2])

#define CLEAR_CURRENT_SURFACE(layer, field) \
    if ((layer)->current == 0)              \
        (layer)->field[0] = NULL;           \
    else if ((layer)->current == 1)         \
        (layer)->field[1] = NULL;           \
    else                                    \
        (layer)->field[2] = NULL

void clearLayerAlphaSurface(Layer *layer)
{
    gf_surface_info_t info;

    if (layer == NULL)
        return;
    if (LAYER_ALPHA_SURFACE(layer, layer->current) == NULL)
        return;
    if (chip == CHIP_CORAL || chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24 || chip == CHIP_FPGA16) {
        gf_surface_get_info(LAYER_ALPHA_SURFACE(layer, layer->current), &info);
        if (gf_context_set_surface(gfContext, LAYER_ALPHA_SURFACE(layer, layer->current)) != GF_ERR_OK) {
            hb_error("clearLayerSurface: gf_context_set_surface() failed");
            return;
        }
        if (gf_draw_begin(gfContext) != GF_ERR_OK) {
            hb_error("clearLayerSurface: gf_draw_begin() failed");
            return;
        }
        gf_context_set_fgcolor_native(gfContext, 0);
        gf_draw_rect(gfContext, 0, 0, info.w - 1, info.h - 1);
        gf_draw_flush(gfContext);
        gf_draw_end(gfContext);
        if (gf_context_set_surface(gfContext, LAYER_SURFACE(layer, layer->current)) != GF_ERR_OK)
            hb_error("clearLayerSurface: gf_context_set_surface() failed");
    }
}

void clearLayerSurface(Layer *layer)
{
    gf_surface_info_t info;

    if (layer == NULL)
        return;
    if (LAYER_SURFACE(layer, layer->current) == NULL)
        return;
    gf_surface_get_info(LAYER_SURFACE(layer, layer->current), &info);
    if (gf_context_set_surface(gfContext, LAYER_SURFACE(layer, layer->current)) != GF_ERR_OK) {
        hb_error("clearLayerSurface: gf_context_set_surface() failed");
        return;
    }
    if (gf_draw_begin(gfContext) != GF_ERR_OK) {
        hb_error("clearLayerSurface: gf_draw_begin() failed");
        return;
    }
    if (layer->transparent) {
        if (chip == CHIP_CORAL || chip == CHIP_CARMINE16)
            gf_context_set_fgcolor_native(gfContext, 0x8000);
        else if (chip == CHIP_FPGA || chip == CHIP_CARMINE || chip == CHIP_EMP || chip == CHIP_WINSIM ||
                 chip == CHIP_VMWARE || chip == CHIP_ATLAS)
            gf_context_set_fgcolor_native(gfContext, 0);
        else if (chip == CHIP_CARMINE24)
            gf_context_set_fgcolor_native(gfContext, 0xff000000);
        else if (chip == CHIP_FPGA16)
            gf_context_set_fgcolor_native(gfContext, 0);
    } else {
        if (chip == CHIP_CORAL || chip == CHIP_CARMINE16)
            gf_context_set_fgcolor_native(gfContext, 0);
        else if (chip == CHIP_FPGA || chip == CHIP_CARMINE || chip == CHIP_EMP || chip == CHIP_WINSIM ||
                 chip == CHIP_VMWARE || chip == CHIP_ATLAS)
            gf_context_set_fgcolor_native(gfContext, 0xff000000);
        else if (chip == CHIP_CARMINE24)
            gf_context_set_fgcolor_native(gfContext, 0);
        else if (chip == CHIP_FPGA16)
            gf_context_set_fgcolor_native(gfContext, 0x8000);
    }
    gf_draw_rect(gfContext, 0, 0, info.w - 1, info.h - 1);
    gf_draw_flush(gfContext);
    gf_draw_end(gfContext);
}

void makeLayerAlphaSurface(Layer *layer)
{
    gf_surface_info_t info;

    if (layer == NULL)
        return;
    if (LAYER_SURFACE(layer, layer->current) == NULL)
        return;
    if (chip == CHIP_CORAL || chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24) {
        if (LAYER_ALPHA_SURFACE(layer, layer->current) == NULL) {
            gf_surface_get_info(LAYER_SURFACE(layer, layer->current), &info);
            if (surfaceCreateLayer(LAYER_SURFACE_SLOT(layer, alphaSurfaces), &layer->layer, 1, 0, info.w, info.h,
                                   GF_FORMAT_BYTE, NULL, 65) == 0) {
                if (verbose)
                    hb_info("makeLayerAlphaSurface: Created surface alpha for layer %d", layer->index);
            } else {
                hb_error("makeLayerAlphaSurface: gf_surface_create() failed");
                CLEAR_CURRENT_SURFACE(layer, alphaSurfaces);
            }
        }
    } else if (chip == CHIP_FPGA16) {
        if (LAYER_ALPHA_SURFACE(layer, layer->current) == NULL) {
            gf_surface_get_info(LAYER_SURFACE(layer, layer->current), &info);
            if (surfaceCreateLayer(LAYER_SURFACE_SLOT(layer, alphaSurfaces), &layer->layer, 1, 0, info.w, info.h,
                                   GF_FORMAT_BYTE, NULL, 65) == 0) {
                if (verbose)
                    hb_info("makeLayerAlphaSurface: Created surface alpha for layer %d", layer->index);
            } else {
                hb_error("makeLayerAlphaSurface: gf_surface_create_layer() failed");
                CLEAR_CURRENT_SURFACE(layer, alphaSurfaces);
            }
        }
    }
}

void makeLayerSurface(Layer *layer, int w, int h)
{
    gf_surface_info_t info;

    if (layer == NULL)
        return;
    if (LAYER_SURFACE(layer, layer->current) != NULL) {
        gf_surface_get_info(LAYER_SURFACE(layer, layer->current), &info);
        if (info.w == w && info.h == h)
            return;
        freeLayerSurface(LAYER_SURFACE(layer, layer->current), 0);
    }
    if (chip == CHIP_VMWARE || chip == CHIP_ATLAS || chip == CHIP_FPGA || chip == CHIP_FPGA16) {
        if (surfaceCreateLayer(LAYER_SURFACE_SLOT(layer, surfaces), &layer->layer, 1, 0, w, h, pixelFormat, NULL, 1) ==
            0) {
            if (verbose)
                hb_info("makeLayerSurface: Created surface for layer %d", layer->index);
        } else {
            hb_error("makeLayerSurface: gf_surface_create_layer() failed");
            CLEAR_CURRENT_SURFACE(layer, surfaces);
            return;
        }
    } else if (chip == CHIP_CARMINE || chip == CHIP_CORAL || chip == CHIP_EMP || chip == CHIP_WINSIM ||
               chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24) {
        if (surfaceCreateLayer(LAYER_SURFACE_SLOT(layer, surfaces), &layer->layer, 1, 0, w, h, pixelFormat, NULL, 1) ==
            0) {
            if (verbose)
                hb_info("makeLayerSurface: Created surface for layer %d", layer->index);
        } else {
            hb_error("makeLayerSurface: gf_surface_create() failed");
            CLEAR_CURRENT_SURFACE(layer, surfaces);
            return;
        }
    }
    freeAlphaSurface(layer);
}
