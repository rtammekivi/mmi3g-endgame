#include "hblog.h"
#include "layermanager.h"
#include "surfacecache.h"

void makeDisplayableAlphaSurfaces(Displayable *displayable)
{
    Display *display = getDisplay(0);
    int differs = 1;

    if (displayable == NULL)
        return;
    if (display == NULL)
        return;
    if (display->info.xres == displayable->w && display->info.yres == displayable->h)
        differs = 0;
    if (displayable->alphaSurfaces[0] != NULL)
        return;
    if (displayable->alphaSurfaces[1] != NULL)
        return;
    if (chip == CHIP_FPGA16 && differs) {
        if (surfaceCreate(&displayable->alphaSurfaces[0], device, displayable->w, displayable->h, GF_FORMAT_BYTE, NULL,
                          65) == 0) {
            if (verbose)
                hb_info("makeDisplayableAlphaSurfaces: Created surface alpha one for displayable %d", displayable->cid);
        } else {
            hb_error("makeDisplayableAlphaSurfaces: gf_surface_create() failed");
            displayable->alphaSurfaces[0] = NULL;
        }
        if (surfaceCreate(&displayable->alphaSurfaces[1], device, displayable->w, displayable->h, GF_FORMAT_BYTE, NULL,
                          65) == 0) {
            if (verbose)
                hb_info("makeDisplayableAlphaSurfaces: Created surface alpha two for displayable %d", displayable->cid);
        } else {
            hb_error("makeDisplayableAlphaSurfaces: gf_surface_create() failed");
            displayable->alphaSurfaces[1] = NULL;
        }
    } else if (chip == CHIP_CORAL || chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24 || chip == CHIP_FPGA16) {
        if (surfaceCreateLayer(&displayable->alphaSurfaces[0],
                               &getLayer(getDisplay(0), getDisplay(0)->info.nlayers - 1)->layer, 1, 0, displayable->w,
                               displayable->h, GF_FORMAT_BYTE, NULL, 65) == 0) {
            if (verbose)
                hb_info("makeDisplayableAlphaSurfaces: Created surface alpha one for displayable %d", displayable->cid);
        } else {
            hb_error("makeDisplayableAlphaSurfaces: gf_surface_create_layer() failed");
            displayable->alphaSurfaces[0] = NULL;
        }
        if (surfaceCreateLayer(&displayable->alphaSurfaces[1],
                               &getLayer(getDisplay(0), getDisplay(0)->info.nlayers - 1)->layer, 1, 0, displayable->w,
                               displayable->h, GF_FORMAT_BYTE, NULL, 65) == 0) {
            if (verbose)
                hb_info("makeDisplayableAlphaSurfaces: Created surface alpha two for displayable %d", displayable->cid);
        } else {
            hb_error("makeDisplayableAlphaSurfaces: gf_surface_create_layer() failed");
            displayable->alphaSurfaces[1] = NULL;
        }
    }
}
