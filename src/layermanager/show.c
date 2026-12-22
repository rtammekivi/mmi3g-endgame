#include <stdio.h>
#include <stdlib.h>

#include "hblog.h"
#include "layermanager.h"
#include "surfacecache.h"

extern int splashRemoved __asm__("d_08054470");
extern int backgroundCleared __asm__("d_0805447c");

void createDummySplash(int index)
{
    Display *display = getDisplay(index);
    gf_layer_t layer;
    gf_surface_t surface;
    gf_context_t context;

    if (verbose)
        hb_info("Create dummy splash screen for display %d", index);
    if (display != NULL) {
        gf_layer_attach(&layer, display->display, 0, GF_LAYER_ATTACH_PASSIVE);
        gf_surface_create_layer(&surface, &layer, 1, 0, display->info.xres, display->info.yres,
                                GF_FORMAT_PACK_ARGB1555, NULL, 1);
        gf_context_create(&context);
        gf_context_set_surface(context, surface);
        if (gf_draw_begin(context) != GF_ERR_OK) {
            hb_error("createDummySplash on display %d : gf_draw_begin() failed", index);
            gf_context_free(context);
            return;
        }
        gf_context_set_fgcolor(context, 0xff000000);
        gf_draw_rect(context, 0, 0, display->info.xres - 1, display->info.yres - 1);
        gf_draw_finish(context);
        gf_draw_end(context);
        gf_context_free(context);
        gf_layer_set_dst_viewport(layer, 0, 0, display->info.xres - 1, display->info.yres - 1);
        gf_layer_set_src_viewport(layer, 0, 0, display->info.xres - 1, display->info.yres - 1);
        gf_layer_set_surfaces(layer, &surface, 1);
        gf_layer_enable(layer);
        if (gf_layer_update(layer, 0) != GF_ERR_OK)
            hb_error("createDummySplash on display %d : gf_layer_update() failed", index);
    } else {
        hb_error("createDummySplash: no valid display (getDisplay() == NULL) for display %d | maxDisplays: %d ", index,
                 maxDisplays);
    }
}

void showDisplayables(int *cids, unsigned count, int index)
{
    Display *display = getDisplay(index);
    int same = 1;
    unsigned total = count;
    int terminated;
    unsigned i;
    unsigned j;

    if (cids == NULL || display == NULL)
        return;
    if (count != 0) {
        for (i = 0; i < count - 1; i++) {
            for (j = i + 1; j < count; j++) {
                if (cids[i] == cids[j])
                    return;
            }
        }
    }
    if (display->displayables != NULL)
        free(display->displayables);
    terminated = terminateList(cids, count);
    if (backgroundDisabled == 2 && (splashRemoved | terminated) == 0) {
        if (dummySplash == 1) {
            createDummySplash(0);
        } else if (dummySplash == 2) {
            createDummySplash(0);
            createDummySplash(1);
        }
        removeDisplayable(0, 1);
        splashRemoved = 1;
        if (dumpOnAllocate & 1)
            puts("*****  DELETING SPLASH SCREEN");
    }
    if (backgroundDisabled == 0) {
        if ((chip == CHIP_CARMINE || chip == CHIP_CORAL || chip == CHIP_EMP || chip == CHIP_FPGA ||
             chip == CHIP_WINSIM || chip == CHIP_VMWARE || chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24 ||
             chip == CHIP_ATLAS || chip == CHIP_FPGA16) &&
            !terminated) {
            Displayable *background = findDisplayable(0);

            if (background != NULL) {
                total = count + 1;
                if (!backgroundCleared) {
                    backgroundCleared = 1;
                    if (gf_context_set_surface(gfContext, background->surfaces[1]) != GF_ERR_OK) {
                        hb_error("showDisplayables: gf_context_set_surface() failed");
                        return;
                    }
                    if (gf_draw_begin(gfContext) != GF_ERR_OK) {
                        hb_error("showDisplayables: gf_draw_begin() failed");
                        return;
                    }
                    gf_context_set_fgcolor(gfContext, 0xff000000);
                    gf_draw_rect(gfContext, 0, 0, background->w - 1, background->h - 1);
                    gf_draw_flush(gfContext);
                    gf_draw_end(gfContext);
                }
                background->current = 1;
            }
        } else if (terminated) {
            Displayable *background = findDisplayable(0);

            if (background != NULL)
                background->current = 0;
        }
    }
    if (total != 0) {
        display->displayables = calloc(1, total * sizeof(int));
        if (display->displayables == NULL) {
            hb_error("showDisplayables: Could not allocate memory");
            return;
        }
    } else {
        display->displayables = NULL;
    }
    if (display->displayableCount == total) {
        for (i = 0; i < count; i++) {
            if (display->displayables[i] != cids[i]) {
                same = 0;
                break;
            }
        }
        if (same && count != total && display->displayables[total - 1] != 0)
            same = 0;
    } else {
        same = 0;
    }
    if (!same || display->terminated != terminated) {
        display->terminated = terminated;
        display->displayableCount = total;
        for (i = 0; i < count; i++)
            display->displayables[i] = cids[i];
        if (backgroundDisabled == 0) {
            if ((chip == CHIP_CARMINE || chip == CHIP_CORAL || chip == CHIP_EMP || chip == CHIP_FPGA ||
                 chip == CHIP_WINSIM || chip == CHIP_VMWARE || chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24 ||
                 chip == CHIP_ATLAS || chip == CHIP_FPGA16) &&
                !terminated) {
                if (findDisplayable(0) != NULL)
                    display->displayables[total - 1] = 0;
            }
        }
        clearDisplay(index);
        assignLayers(display->displayables, display->displayableCount, index);
        flipBackground(terminated, index);
        updateDisplay(index);
    }
}
