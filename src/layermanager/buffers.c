#include "hblog.h"
#include "layermanager.h"
#include "surfacecache.h"

int findInt(int *values, int count, int value)
{
    int i;

    if (values == NULL)
        return -1;
    for (i = 0; i < count; i++) {
        if (values[i] == value)
            return i;
    }
    return -1;
}

int terminateList(int *cids, int count)
{
    int terminated = 0;
    int i;

    if (cids == NULL)
        return 0;
    for (i = 0; i < count; i++) {
        if (cids[i] == 0) {
            Displayable *displayable = findDisplayable(0);

            if (displayable != NULL)
                displayable->current = 0;
            terminated = 1;
            break;
        }
    }
    return terminated;
}

void freeAlphaSurface(Layer *layer)
{
    if (layer == NULL)
        return;
    if (chip == CHIP_CORAL || chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24 || chip == CHIP_FPGA16) {
        if (layer->current == 2) {
            if (layer->alphaSurfaces[2] != NULL)
                surfaceFree(layer->alphaSurfaces[2], 1, 0);
            layer->alphaSurfaces[2] = NULL;
        } else if (layer->current == 1) {
            if (layer->alphaSurfaces[1] != NULL)
                surfaceFree(layer->alphaSurfaces[1], 1, 0);
            layer->alphaSurfaces[1] = NULL;
        } else {
            if (layer->alphaSurfaces[0] != NULL)
                surfaceFree(layer->alphaSurfaces[0], 1, 0);
            layer->alphaSurfaces[0] = NULL;
        }
    }
}

int prepareNextBuffer(Layer *layer)
{
    int result = 1;
    gf_surface_t surface;
    ListNode *node;
    int i;

    if (layer == NULL)
        return 0;
    if (layer->displayableCount != 1) {
        layer->states[layer->current] = BUFFER_QUEUED;
        return layer->states[NEXT_BUFFER(layer)] == BUFFER_FREE;
    }
    if (layer->states[NEXT_BUFFER(layer)] != BUFFER_FREE) {
        layer->states[layer->current] = BUFFER_QUEUED;
        result = 0;
    }
    surface = LAYER_SURFACE(layer, NEXT_BUFFER(layer));
    for (node = ((Displayable *)layer->displayables->data)->layers; node != NULL; node = node->next) {
        Layer *other = node->data;

        if (other->displayableCount == 1 && layer != other) {
            for (i = 0; i < 3; i++) {
                gf_surface_t used = NULL;

                switch (i) {
                case 0:
                    used = other->surfaces[0];
                    break;
                case 1:
                    used = other->surfaces[1];
                    break;
                case 2:
                    used = other->surfaces[2];
                    break;
                }
                if (used == surface && (other->states[i] == 1 || other->states[i] == 2 || other->states[i] == 3)) {
                    layer->states[layer->current] = BUFFER_OUTDATED;
                    return 0;
                }
            }
        }
    }
    return result;
}

void clearDisplayableAlphaSurface(Displayable *displayable)
{
    if (displayable == NULL)
        return;
    if (displayable->flags & DISPLAYABLE_TRANSPARENT)
        return;
    if (chip == CHIP_CORAL || chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24 || chip == CHIP_FPGA16) {
        if (gf_context_set_surface(gfContext, displayable->current != 0 ? displayable->alphaSurfaces[1]
                                                                       : displayable->alphaSurfaces[0]) != GF_ERR_OK) {
            hb_error("clearDisplayableAlphaSurface: gf_context_set_surface() failed");
            return;
        }
        if (gf_draw_begin(gfContext) != GF_ERR_OK) {
            hb_error("clearDisplayableAlphaSurface: gf_draw_begin() failed");
            return;
        }
        gf_context_set_fgcolor_native(gfContext, 255);
        gf_draw_rect(gfContext, 0, 0, displayable->w - 1, displayable->h - 1);
        gf_draw_flush(gfContext);
        gf_draw_end(gfContext);
    }
}

void createDummySurface(void)
{
    if (dummySurface == NULL) {
        Display *display = getDisplay(0);
        int w = 1;
        int h = 1;

        if (display == NULL) {
            hb_error("createDummySurface: No display available");
            return;
        }
        if (chip == CHIP_FPGA || chip == CHIP_FPGA16 || (chip == CHIP_EMP && empOption == 2)) {
            w = display->info.xres;
            h = display->info.yres;
        }
        if (chip == CHIP_CARMINE || chip == CHIP_CORAL || chip == CHIP_EMP || chip == CHIP_WINSIM ||
            chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24) {
            if (surfaceCreateLayer(&dummySurface, &getLayer(display, display->info.nlayers - 1)->layer, 1, 0, w, h,
                                   pixelFormat, NULL, 1) != 0) {
                hb_error("createDummySurface: gf_surface_create() failed");
                dummySurface = NULL;
            }
        } else if (chip == CHIP_VMWARE || chip == CHIP_ATLAS || chip == CHIP_FPGA || chip == CHIP_FPGA16) {
            if (surfaceCreateLayer(&dummySurface, &getLayer(display, display->info.nlayers - 1)->layer, 1, 0, w, h,
                                   pixelFormat, NULL, 1) != 0) {
                hb_error("createDummySurface: gf_surface_create_layer() failed");
                dummySurface = NULL;
            }
        }
    }
}
