#include "hblog.h"
#include "layermanager.h"
#include "surfacecache.h"

int isNextBufferFree(Layer *layer)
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
                    used = other->surfaces[0];
                    break;
                case 1:
                    used = other->surfaces[1];
                    break;
                case 2:
                    used = other->surfaces[2];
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
                gf_surface_t own = layer->surfaces[0];

                if (background->surfaces[0] == own || background->surfaces[1] == own) {
                    own = layer->surfaces[1];
                    if (background->surfaces[0] == own || background->surfaces[1] == own)
                        own = layer->surfaces[2];
                }
                switch (layer->current) {
                case 0:
                    layer->surfaces[0] = own;
                    layer->surfaces[1] = background->surfaces[1];
                    layer->surfaces[2] = background->surfaces[0];
                    break;
                case 1:
                    layer->surfaces[0] = background->surfaces[0];
                    layer->surfaces[1] = own;
                    layer->surfaces[2] = background->surfaces[1];
                    break;
                case 2:
                    layer->surfaces[0] = background->surfaces[1];
                    layer->surfaces[1] = background->surfaces[0];
                    layer->surfaces[2] = own;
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
                gf_surface_t own = layer->surfaces[0];

                if (background->surfaces[0] == own || background->surfaces[1] == own) {
                    own = layer->surfaces[1];
                    if (background->surfaces[0] == own || background->surfaces[1] == own)
                        own = layer->surfaces[2];
                }
                switch (layer->current) {
                case 0:
                    layer->surfaces[0] = own;
                    layer->surfaces[1] = background->surfaces[0];
                    layer->surfaces[2] = background->surfaces[1];
                    break;
                case 1:
                    layer->surfaces[0] = background->surfaces[1];
                    layer->surfaces[1] = own;
                    layer->surfaces[2] = background->surfaces[0];
                    break;
                case 2:
                    layer->surfaces[0] = background->surfaces[0];
                    layer->surfaces[1] = background->surfaces[1];
                    layer->surfaces[2] = own;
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
    if (displayable->surfaces[0] == NULL) {
        if ((chip == CHIP_FPGA && differs) || (chip == CHIP_FPGA16 && differs)) {
            if (surfaceCreate(&displayable->surfaces[0], device, displayable->w, displayable->h, pixelFormat, NULL, 1) ==
                0) {
                if (verbose)
                    hb_info("initDisplayable: Created surface one for displayable %d", displayable->cid);
                displayable->uids[0] = getNextUid(displayable);
            } else {
                hb_error("initDisplayable: gf_surface_create() failed");
                displayable->uids[0] = -1;
                displayable->surfaces[0] = NULL;
                return 0;
            }
        } else if (chip == CHIP_CARMINE || chip == CHIP_CORAL || chip == CHIP_EMP || chip == CHIP_WINSIM ||
                   chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24 || chip == CHIP_VMWARE || chip == CHIP_ATLAS ||
                   chip == CHIP_FPGA || chip == CHIP_FPGA16) {
            if (surfaceCreateLayer(&displayable->surfaces[0],
                                   &getLayer(getDisplay(0), getDisplay(0)->info.nlayers - 1)->layer, 1, 0,
                                   displayable->w, displayable->h, pixelFormat, NULL, 1) == 0) {
                if (verbose)
                    hb_info("initDisplayable: Created surface one for displayable %d", displayable->cid);
                displayable->uids[0] = getNextUid(displayable);
            } else {
                hb_error("initDisplayable: gf_surface_create_layer() failed");
                displayable->surfaces[0] = NULL;
                displayable->uids[0] = -1;
                return 0;
            }
        }
    }
    if (displayable->surfaces[1] == NULL) {
        if ((chip == CHIP_FPGA && differs) || (chip == CHIP_FPGA16 && differs)) {
            if (surfaceCreate(&displayable->surfaces[1], device, displayable->w, displayable->h, pixelFormat, NULL, 1) ==
                0) {
                if (verbose)
                    hb_info("initDisplayable: Created surface two for displayable %d", displayable->cid);
                displayable->uids[1] = getNextUid(displayable);
            } else {
                hb_error("initDisplayable: gf_surface_create() failed");
                displayable->uids[1] = -1;
                displayable->surfaces[1] = NULL;
                return 0;
            }
        } else if (chip == CHIP_CARMINE || chip == CHIP_CORAL || chip == CHIP_EMP || chip == CHIP_WINSIM ||
                   chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24 || chip == CHIP_VMWARE || chip == CHIP_ATLAS ||
                   chip == CHIP_FPGA || chip == CHIP_FPGA16) {
            if (surfaceCreateLayer(&displayable->surfaces[1],
                                   &getLayer(getDisplay(0), getDisplay(0)->info.nlayers - 1)->layer, 1, 0,
                                   displayable->w, displayable->h, pixelFormat, NULL, 1) == 0) {
                if (verbose)
                    hb_info("initDisplayable: Created surface two for displayable %d", displayable->cid);
                displayable->uids[1] = getNextUid(displayable);
            } else {
                hb_error("initDisplayable: gf_surface_create_layer() failed");
                displayable->surfaces[1] = NULL;
                displayable->uids[1] = -1;
                return 0;
            }
        }
    }
    displayable->uids[2] = getNextUid(displayable);
    if (displayable->flags & DISPLAYABLE_TRANSPARENT) {
        if (chip == CHIP_FPGA16 && differs) {
            if (displayable->alphaSurfaces[0] == NULL) {
                if (surfaceCreate(&displayable->alphaSurfaces[0], device, displayable->w, displayable->h, GF_FORMAT_BYTE,
                                  NULL, 65) == 0) {
                    if (verbose)
                        hb_info("initDisplayable: Created surface alpha one for displayable %d", displayable->cid);
                } else {
                    hb_error("initDisplayable: gf_surface_create() failed");
                    displayable->alphaSurfaces[0] = NULL;
                    return 0;
                }
            }
            if (displayable->alphaSurfaces[1] == NULL) {
                if (surfaceCreate(&displayable->alphaSurfaces[1], device, displayable->w, displayable->h, GF_FORMAT_BYTE,
                                  NULL, 65) == 0) {
                    if (verbose)
                        hb_info("initDisplayable: Created surface alpha two for displayable %d", displayable->cid);
                } else {
                    hb_error("initDisplayable: gf_surface_create() failed");
                    displayable->alphaSurfaces[1] = NULL;
                    return 0;
                }
            }
        } else if (chip == CHIP_CORAL || chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24 || chip == CHIP_FPGA16) {
            if (displayable->alphaSurfaces[0] == NULL) {
                if (surfaceCreateLayer(&displayable->alphaSurfaces[0],
                                       &getLayer(getDisplay(0), getDisplay(0)->info.nlayers - 1)->layer, 1, 0,
                                       displayable->w, displayable->h, GF_FORMAT_BYTE, NULL, 65) == 0) {
                    if (verbose)
                        hb_info("initDisplayable: Created surface alpha one for displayable %d", displayable->cid);
                } else {
                    hb_error("initDisplayable: gf_surface_create_layer() failed");
                    displayable->alphaSurfaces[0] = NULL;
                    return 0;
                }
            }
            if (displayable->alphaSurfaces[1] == NULL) {
                if (surfaceCreateLayer(&displayable->alphaSurfaces[1],
                                       &getLayer(getDisplay(0), getDisplay(0)->info.nlayers - 1)->layer, 1, 0,
                                       displayable->w, displayable->h, GF_FORMAT_BYTE, NULL, 65) == 0) {
                    if (verbose)
                        hb_info("initDisplayable: Created surface alpha two for displayable %d", displayable->cid);
                } else {
                    hb_error("initDisplayable: gf_surface_create_layer() failed");
                    displayable->alphaSurfaces[1] = NULL;
                    return 0;
                }
            }
        }
    }
    return 1;
}
