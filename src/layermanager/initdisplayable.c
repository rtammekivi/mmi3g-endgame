#include "hblog.h"
#include "layermanager.h"
#include "surfacecache.h"

int isNextBufferFree(Layer *layer, int buffer)
{
    gf_surface_t surface;
    ListNode *node;
    int i;

    if (layer == NULL)
        return 0;
    if (layer->displayableCount != 1)
        return layer->states[NEXT_BUFFER(layer)] == BUFFER_FREE;
    if (layer->states[NEXT_BUFFER(layer)] != BUFFER_FREE)
        return 0;
    surface = LAYER_SURFACE(layer, NEXT_BUFFER(layer));
    for (node = ((Displayable *)layer->displayables->data)->layers; node != NULL; node = node->next) {
        Layer *other = node->data;

        if (other->displayableCount == 1 && layer != other) {
            for (i = 0; i < 3; i++) {
                gf_surface_t used = NULL;

                switch (i) {
                case 0:
                    used = other->surface0;
                    break;
                case 1:
                    used = other->surface1;
                    break;
                case 2:
                    used = other->surface2;
                    break;
                }
                if (used == surface && (other->states[i] == BUFFER_OUTDATED || other->states[i] == BUFFER_FREE))
                    return 0;
            }
        }
    }
    return 1;
}

void flipBackground(int terminated, int index)
{
    Display *display = getDisplay(index);
    Displayable *background;
    ListNode *node;

    if (display == NULL)
        return;
    if (display->state == 1)
        return;
    if (terminated) {
        background = findDisplayable(0);
        if (background == NULL)
            return;
        for (node = background->layers; node != NULL; node = node->next) {
            Layer *layer = node->data;

            if (display->state == 2 && layer->display->index == index) {
                background->current = 0;
                return;
            }
            if (layer->displayableCount == 1 && layer->display->index == index) {
                gf_surface_t own = layer->surface0;

                if (background->surface0 == own || background->surface1 == own) {
                    own = layer->surface1;
                    if (background->surface0 == own || background->surface1 == own)
                        own = layer->surface2;
                }
                switch (layer->current) {
                case 0:
                    layer->surface0 = own;
                    layer->surface1 = background->surface1;
                    layer->surface2 = background->surface0;
                    break;
                case 1:
                    layer->surface0 = background->surface0;
                    layer->surface1 = own;
                    layer->surface2 = background->surface1;
                    break;
                case 2:
                    layer->surface0 = background->surface1;
                    layer->surface1 = background->surface0;
                    layer->surface2 = own;
                    break;
                }
            }
        }
    } else {
        background = findDisplayable(0);
        if (background == NULL)
            return;
        for (node = background->layers; node != NULL; node = node->next) {
            Layer *layer = node->data;

            if (display->state == 2 && layer->display->index == index) {
                background->current = 1;
                return;
            }
            if (layer->displayableCount == 1 && layer->display->index == index) {
                gf_surface_t own = layer->surface0;

                if (background->surface0 == own || background->surface1 == own) {
                    own = layer->surface1;
                    if (background->surface0 == own || background->surface1 == own)
                        own = layer->surface2;
                }
                switch (layer->current) {
                case 0:
                    layer->surface0 = own;
                    layer->surface1 = background->surface0;
                    layer->surface2 = background->surface1;
                    break;
                case 1:
                    layer->surface0 = background->surface1;
                    layer->surface1 = own;
                    layer->surface2 = background->surface0;
                    break;
                case 2:
                    layer->surface0 = background->surface0;
                    layer->surface1 = background->surface1;
                    layer->surface2 = own;
                    break;
                }
            }
        }
    }
}

int initDisplayable(Displayable *displayable)
{
    Display *display = getDisplay(0);
    int differs = 1;

    if (displayable == NULL)
        return 0;
    if (display == NULL)
        return 0;
    if (display->info.xres == displayable->w && display->info.yres == displayable->h)
        differs = 0;
    if (displayable->surface0 == NULL) {
        if ((chip == CHIP_FPGA && differs) || (chip == CHIP_FPGA16 && differs)) {
            if (surfaceCreate(&displayable->surface0, device, displayable->w, displayable->h, pixelFormat, NULL, 1) ==
                0) {
                if (verbose)
                    hb_info("initDisplayable: Created surface one for displayable %d", displayable->cid);
                displayable->uids[0] = getNextUid(displayable);
            } else {
                hb_error("initDisplayable: gf_surface_create() failed");
                displayable->uids[0] = -1;
                displayable->surface0 = NULL;
                return 0;
            }
        } else if (chip == CHIP_CARMINE || chip == CHIP_CORAL || chip == CHIP_EMP || chip == CHIP_WINSIM ||
                   chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24 || chip == CHIP_VMWARE || chip == CHIP_ATLAS ||
                   chip == CHIP_FPGA || chip == CHIP_FPGA16) {
            if (surfaceCreateLayer(&displayable->surface0,
                                   &getLayer(getDisplay(0), getDisplay(0)->info.nlayers - 1)->layer, 1, 0,
                                   displayable->w, displayable->h, pixelFormat, NULL, 1) == 0) {
                if (verbose)
                    hb_info("initDisplayable: Created surface one for displayable %d", displayable->cid);
                displayable->uids[0] = getNextUid(displayable);
            } else {
                hb_error("initDisplayable: gf_surface_create_layer() failed");
                displayable->surface0 = NULL;
                displayable->uids[0] = -1;
                return 0;
            }
        }
    }
    if (displayable->surface1 == NULL) {
        if ((chip == CHIP_FPGA && differs) || (chip == CHIP_FPGA16 && differs)) {
            if (surfaceCreate(&displayable->surface1, device, displayable->w, displayable->h, pixelFormat, NULL, 1) ==
                0) {
                if (verbose)
                    hb_info("initDisplayable: Created surface two for displayable %d", displayable->cid);
                displayable->uids[1] = getNextUid(displayable);
            } else {
                hb_error("initDisplayable: gf_surface_create() failed");
                displayable->uids[1] = -1;
                displayable->surface1 = NULL;
                return 0;
            }
        } else if (chip == CHIP_CARMINE || chip == CHIP_CORAL || chip == CHIP_EMP || chip == CHIP_WINSIM ||
                   chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24 || chip == CHIP_VMWARE || chip == CHIP_ATLAS ||
                   chip == CHIP_FPGA || chip == CHIP_FPGA16) {
            if (surfaceCreateLayer(&displayable->surface1,
                                   &getLayer(getDisplay(0), getDisplay(0)->info.nlayers - 1)->layer, 1, 0,
                                   displayable->w, displayable->h, pixelFormat, NULL, 1) == 0) {
                if (verbose)
                    hb_info("initDisplayable: Created surface two for displayable %d", displayable->cid);
                displayable->uids[1] = getNextUid(displayable);
            } else {
                hb_error("initDisplayable: gf_surface_create_layer() failed");
                displayable->surface1 = NULL;
                displayable->uids[1] = -1;
                return 0;
            }
        }
    }
    displayable->uids[2] = getNextUid(displayable);
    if (displayable->flags & DISPLAYABLE_TRANSPARENT) {
        if (chip == CHIP_FPGA16 && differs) {
            if (displayable->alphaSurface0 == NULL) {
                if (surfaceCreate(&displayable->alphaSurface0, device, displayable->w, displayable->h, GF_FORMAT_BYTE,
                                  NULL, 65) == 0) {
                    if (verbose)
                        hb_info("initDisplayable: Created surface alpha one for displayable %d", displayable->cid);
                } else {
                    hb_error("initDisplayable: gf_surface_create() failed");
                    displayable->alphaSurface0 = NULL;
                    return 0;
                }
            }
            if (displayable->alphaSurface1 == NULL) {
                if (surfaceCreate(&displayable->alphaSurface1, device, displayable->w, displayable->h, GF_FORMAT_BYTE,
                                  NULL, 65) == 0) {
                    if (verbose)
                        hb_info("initDisplayable: Created surface alpha two for displayable %d", displayable->cid);
                } else {
                    hb_error("initDisplayable: gf_surface_create() failed");
                    displayable->alphaSurface1 = NULL;
                    return 0;
                }
            }
        } else if (chip == CHIP_CORAL || chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24 || chip == CHIP_FPGA16) {
            if (displayable->alphaSurface0 == NULL) {
                if (surfaceCreateLayer(&displayable->alphaSurface0,
                                       &getLayer(getDisplay(0), getDisplay(0)->info.nlayers - 1)->layer, 1, 0,
                                       displayable->w, displayable->h, GF_FORMAT_BYTE, NULL, 65) == 0) {
                    if (verbose)
                        hb_info("initDisplayable: Created surface alpha one for displayable %d", displayable->cid);
                } else {
                    hb_error("initDisplayable: gf_surface_create_layer() failed");
                    displayable->alphaSurface0 = NULL;
                    return 0;
                }
            }
            if (displayable->alphaSurface1 == NULL) {
                if (surfaceCreateLayer(&displayable->alphaSurface1,
                                       &getLayer(getDisplay(0), getDisplay(0)->info.nlayers - 1)->layer, 1, 0,
                                       displayable->w, displayable->h, GF_FORMAT_BYTE, NULL, 65) == 0) {
                    if (verbose)
                        hb_info("initDisplayable: Created surface alpha two for displayable %d", displayable->cid);
                } else {
                    hb_error("initDisplayable: gf_surface_create_layer() failed");
                    displayable->alphaSurface1 = NULL;
                    return 0;
                }
            }
        }
    }
    return 1;
}
