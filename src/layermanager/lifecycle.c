#include <stdlib.h>
#include <string.h>

#include "hblog.h"
#include "layermanager.h"
#include "surfacecache.h"
#include "synchronizer.h"
#include "updatethread.h"

#define FREE_REPLACED_SURFACE(index, noCache)                                                        \
    if (displayable->surfaces[0] != layer->surfaces[index] &&                                        \
        displayable->surfaces[1] != layer->surfaces[index] && layer->surfaces[index] != NULL) {      \
        freeLayerSurface(layer->surfaces[index], noCache);                                           \
        if (layer->alphaSurfaces[index] != NULL)                                                     \
            surfaceFree(layer->alphaSurfaces[index], 1, noCache);                                    \
    }

void updateDisplay(int index)
{
    Display *display = getDisplay(index);

    if (display != NULL) {
        int updates = 0;
        int waited = 0;
        unsigned i;
        unsigned j;

        if (display->state == 1)
            return;
        for (i = 0; i < display->info.nlayers; i++) {
            Layer *layer = &display->layers[i];

            if (layer->attached && !useSecondLayerSet((Display *)layer)) {
                updateLayer(layer, 0);
                updates++;
            }
        }
        if (updates)
            triggerUpdate();
        for (i = 0; i < display->info.nlayers; i++) {
            Layer *layer = &display->layers[i];

            if (layer->attached && !useSecondLayerSet((Display *)layer) && layer->hasOldSurfaces == 1) {
                if (!waited) {
                    waitForUpdates();
                    waited = 1;
                }
                for (j = 0; j < 3; j++) {
                    if (layer->oldSurfaces[j] != NULL) {
                        freeLayerSurface(layer->oldSurfaces[j], 0);
                        layer->oldSurfaces[j] = NULL;
                    }
                }
                for (j = 0; j < 3; j++) {
                    if (layer->oldAlphaSurfaces[j] != NULL) {
                        surfaceFree(layer->oldAlphaSurfaces[j], 1, 0);
                        layer->oldAlphaSurfaces[j] = NULL;
                    }
                }
                layer->hasOldSurfaces = 0;
            }
        }
        waitForUpdates();
    }
}

void showDisplayable(Displayable *displayable)
{
    if (displayable != NULL) {
        unsigned i;

        for (i = 0; i < deviceInfo.ndisplays; i++) {
            Display *display = getDisplay(i);

            if (display != NULL) {
                unsigned j;

                for (j = 0; j < display->displayableCount; j++) {
                    if (display->displayables[j] == displayable->cid) {
                        clearDisplay(i);
                        assignLayers(display->displayables, display->displayableCount, i);
                        flipBackground(display->terminated, i);
                        updateDisplay(i);
                        break;
                    }
                }
            }
        }
    }
}

int addDisplayable(int cid, int w, int h, int flags)
{
    int source = intMapGet(videoSources, cid);
    ListNode *node;
    Displayable *displayable;
    int i;

    if (findDisplayable(cid) != NULL) {
        if (verbose)
            hb_warning("addDisplayable: Displayable %d already exists", cid);
        return 0;
    }
    if ((flags & DISPLAYABLE_TRANSPARENT) && chip == CHIP_ATLAS) {
        if (verbose)
            hb_warning("addDisplayable: Displayable %d can not be transparent on ATLAS chip", cid);
        return 0;
    }
    node = calloc(1, sizeof(ListNode));
    if (node == NULL) {
        hb_error("addDisplayable: Could not allocate memory");
        return 0;
    }
    displayable = calloc(1, sizeof(Displayable));
    if (displayable == NULL) {
        free(node);
        hb_error("addDisplayable: Could not allocate memory");
        return 0;
    }
    displayable->cid = cid;
    displayable->w = w;
    displayable->h = h;
    displayable->layers = NULL;
    displayable->surfaces[0] = NULL;
    displayable->surfaces[1] = NULL;
    displayable->flags = flags;
    displayable->current = 1;
    displayable->buffers = 2;
    displayable->uids[0] = -1;
    displayable->uids[1] = -1;
    displayable->valid = 0;
    displayable->alphaSurfaces[0] = NULL;
    displayable->alphaSurfaces[1] = NULL;
    displayable->currentBuffer = 0;
    displayable->uids[2] = -1;
    displayable->settings = NULL;
    displayable->videoSource = source;
    displayable->source.x = 0;
    displayable->source.y = 0;
    displayable->source.w = w;
    displayable->source.h = h;
    displayable->chroma.mode = 0;
    displayable->chroma.color0 = 0;
    displayable->chroma.color1 = 0;
    displayable->shown = calloc(1, deviceInfo.ndisplays);
    displayable->updated = calloc(1, deviceInfo.ndisplays);
    for (i = 0; i < 3; i++) {
        displayable->damage[i].x = -1;
        displayable->damage[i].y = -1;
        displayable->damage[i].w = -1;
        displayable->damage[i].h = -1;
    }
    displayable->lastSurface = NULL;
    if (displayable->shown == NULL || displayable->updated == NULL) {
        if (displayable->shown != NULL)
            free(displayable->shown);
        if (displayable->updated != NULL)
            free(displayable->updated);
        free(displayable);
        free(node);
        hb_error("addDisplayable: Could not allocate memory");
        return 0;
    }
    memset(displayable->shown, -1, deviceInfo.ndisplays);
    memset(displayable->updated, 0, deviceInfo.ndisplays);
    if (!(displayable->flags & DISPLAYABLE_VIDEO)) {
        if (!initVideoDisplayable(displayable)) {
            if (displayable->surfaces[0] != NULL)
                freeLayerSurface(displayable->surfaces[0], 1);
            if (displayable->surfaces[1] != NULL)
                freeLayerSurface(displayable->surfaces[1], 1);
            if (displayable->alphaSurfaces[0] != NULL)
                surfaceFree(displayable->alphaSurfaces[0], 1, 1);
            if (displayable->alphaSurfaces[1] != NULL)
                surfaceFree(displayable->alphaSurfaces[1], 1, 1);
            free(displayable);
            free(node);
            hb_error("addDisplayable: initDisplayable failed");
            return 0;
        }
    }
    node->data = displayable;
    node->next = displayables;
    displayables = node;
    if (displayable->flags & DISPLAYABLE_SYNC_UPDATES)
        syncAdd(cid);
    showDisplayable(displayable);
    return 1;
}

void removeDisplayable(int cid, int noCache)
{
    Display *display = getDisplay(0);
    Displayable *displayable = findDisplayable(cid);
    int differs;
    ListNode *node;

    if (display == NULL)
        return;
    if (displayable == NULL)
        return;
    differs = 1;
    if (display->info.xres == displayable->w && display->info.yres == displayable->h)
        differs = 0;
    waitForUpdates();
    listRemove(&displayables, displayable);
    while (displayable->layers != NULL) {
        Layer *layer;

        node = displayable->layers;
        layer = node->data;

        listRemove(&layer->displayables, displayable);
        layer->displayableCount--;
        if (layer->displayables == NULL)
            layer->displayableCount = 0;
        if (layer->displayableCount == 0) {
            FREE_REPLACED_SURFACE(0, noCache)
            FREE_REPLACED_SURFACE(1, noCache)
            FREE_REPLACED_SURFACE(2, noCache)
            layer->surfaces[0] = NULL;
            layer->alphaSurfaces[0] = NULL;
            layer->surfaces[1] = NULL;
            layer->alphaSurfaces[1] = NULL;
            layer->surfaces[2] = NULL;
            layer->alphaSurfaces[2] = NULL;
        }
        if (alwaysCache == 0) {
            listRemove(&layer->displayables, displayable);
            layer->displayableCount--;
        }
        if (layer->displayableCount == 0)
            layer->enabled = 0;
        clearDisplay(layer->display->index);
        assignLayers(layer->display->displayables, layer->display->displayableCount, layer->display->index);
        flipBackground(layer->display->terminated, layer->display->index);
        updateDisplay(layer->display->index);
        displayable->layers = node->next;
        free(node);
    }
    while (displayable->settings != NULL) {
        DisplaySettings *settings;

        node = displayable->settings;
        settings = node->data;
        displayable->settings = node->next;
        free(settings);
        free(node);
    }
    waitForUpdates();
    if (displayable->surfaces[0] != NULL) {
        if (chip == CHIP_FPGA16 && differs)
            surfaceFree(displayable->surfaces[0], 0, noCache);
        else
            surfaceFree(displayable->surfaces[0], 1, noCache);
    }
    if (displayable->surfaces[1] != NULL && displayable->surfaces[1] != displayable->surfaces[0]) {
        if (chip == CHIP_FPGA16 && differs)
            surfaceFree(displayable->surfaces[1], 0, noCache);
        else
            surfaceFree(displayable->surfaces[1], 1, noCache);
    }
    if (displayable->flags & DISPLAYABLE_TRANSPARENT) {
        if (chip == CHIP_CORAL || chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24 || chip == CHIP_FPGA16) {
            if (chip == CHIP_FPGA16 && differs) {
                if (displayable->alphaSurfaces[0] != NULL)
                    surfaceFree(displayable->alphaSurfaces[0], 0, noCache);
                if (displayable->alphaSurfaces[1] != NULL &&
                    displayable->alphaSurfaces[1] != displayable->alphaSurfaces[0])
                    surfaceFree(displayable->alphaSurfaces[1], 0, noCache);
            } else {
                if (displayable->alphaSurfaces[0] != NULL)
                    surfaceFree(displayable->alphaSurfaces[0], 1, noCache);
                if (displayable->alphaSurfaces[1] != NULL &&
                    displayable->alphaSurfaces[1] != displayable->alphaSurfaces[0])
                    surfaceFree(displayable->alphaSurfaces[1], 1, noCache);
            }
        }
    }
    free(displayable->shown);
    free(displayable->updated);
    if (displayable->flags & DISPLAYABLE_SYNC_UPDATES)
        syncRemove(displayable->cid);
    free(displayable);
}

void terminateGF(void)
{
    unsigned i;
    unsigned j;
    unsigned k;

    cacheFlush();
    while (displayables != NULL)
        removeDisplayable(((Displayable *)displayables->data)->cid, 1);
    pthread_mutex_lock(&updateMutex);
    updateState = 0;
    pthread_cond_signal(&updateCondition);
    pthread_mutex_unlock(&updateMutex);
    pthread_join(updateThread, NULL);
    syncDestroy();
    for (k = 0; k < updateList.ndisplays; k++)
        free(updateList.displays[k].layers);
    free(updateList.displays);
    gf_context_free(gfContext);
    freeDummySurface();
    for (i = 0; i < deviceInfo.ndisplays; i++) {
        Display *display = &displays[i];

        if (display->attached == 1) {
            for (j = 0; j < display->info.nlayers; j++) {
                Layer *layer = &display->layers[j];
                ListNode *node;

                if (layer->attached) {
                    if (layer->surfaces[0] != NULL)
                        freeLayerSurface(layer->surfaces[0], 1);
                    if (layer->surfaces[1] != NULL)
                        freeLayerSurface(layer->surfaces[1], 1);
                    if (layer->surfaces[2] != NULL)
                        freeLayerSurface(layer->surfaces[2], 1);
                    if (layer->alphaSurfaces[0] != NULL)
                        surfaceFree(layer->alphaSurfaces[0], 1, 1);
                    if (layer->alphaSurfaces[1] != NULL)
                        surfaceFree(layer->alphaSurfaces[1], 1, 1);
                    if (layer->alphaSurfaces[2] != NULL)
                        surfaceFree(layer->alphaSurfaces[2], 1, 1);
                    gf_layer_detach(layer->layer);
                }
                node = layer->displayables;
                while (node != NULL) {
                    layer->displayables = node->next;
                    free(node);
                    node = layer->displayables;
                }
            }
            free(display->layers);
            gf_display_detach(display->display);
        }
    }
    free(displays);
    gf_dev_detach(device);
    intMapDestroy(videoSources);
}

void resizeDisplayable(int cid, int w, int h)
{
    Displayable *displayable = findDisplayable(cid);
    Display *display = getDisplay(0);
    gf_surface_t oldAlpha0;
    gf_surface_t oldAlpha1;
    int differs;
    int freed;
    gf_surface_t oldSurface0;
    gf_surface_t oldSurface1;
    ListNode *node;
    int i;

    if (display == NULL)
        return;
    if (displayable == NULL)
        return;
    oldAlpha0 = NULL;
    oldAlpha1 = NULL;
    differs = 1;
    freed = 0;
    if (display->info.xres == displayable->w && display->info.yres == displayable->h)
        differs = 0;
    if (displayable->w == w && displayable->h == h)
        return;
    waitForUpdates();
    for (node = displayable->layers; node != NULL; node = node->next) {
        Layer *layer = node->data;

        if (layer->displayableCount == 1) {
            if (displayable->surfaces[0] != layer->surfaces[0] && displayable->surfaces[1] != layer->surfaces[0] &&
                layer->surfaces[0] != NULL && !freed) {
                freeLayerSurface(layer->surfaces[0], 0);
                if (layer->alphaSurfaces[0] != NULL)
                    surfaceFree(layer->alphaSurfaces[0], 1, 0);
            }
            if (displayable->surfaces[0] != layer->surfaces[1] && displayable->surfaces[1] != layer->surfaces[1] &&
                layer->surfaces[1] != NULL && !freed) {
                freeLayerSurface(layer->surfaces[1], 0);
                if (layer->alphaSurfaces[1] != NULL)
                    surfaceFree(layer->alphaSurfaces[1], 1, 0);
            }
            if (displayable->surfaces[0] != layer->surfaces[2] && displayable->surfaces[1] != layer->surfaces[2] &&
                layer->surfaces[2] != NULL && !freed) {
                freeLayerSurface(layer->surfaces[2], 0);
                if (layer->alphaSurfaces[2] != NULL)
                    surfaceFree(layer->alphaSurfaces[2], 1, 0);
            }
            layer->surfaces[0] = NULL;
            layer->alphaSurfaces[0] = NULL;
            layer->surfaces[1] = NULL;
            layer->alphaSurfaces[1] = NULL;
            layer->surfaces[2] = NULL;
            layer->alphaSurfaces[2] = NULL;
            freed = 1;
        }
    }
    if (!(displayable->flags & DISPLAYABLE_VIDEO))
        displayable->valid = 0;
    oldSurface0 = displayable->surfaces[0];
    oldSurface1 = displayable->surfaces[1];
    displayable->surfaces[0] = NULL;
    displayable->surfaces[1] = NULL;
    if (displayable->flags & DISPLAYABLE_TRANSPARENT) {
        if (chip == CHIP_CORAL || chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24 || chip == CHIP_FPGA16) {
            oldAlpha0 = displayable->alphaSurfaces[0];
            oldAlpha1 = displayable->alphaSurfaces[1];
            displayable->alphaSurfaces[0] = NULL;
            displayable->alphaSurfaces[1] = NULL;
        }
    }
    displayable->w = w;
    displayable->h = h;
    displayable->source.x = 0;
    displayable->source.y = 0;
    displayable->source.w = w;
    displayable->source.h = h;
    for (i = 0; i < 3; i++) {
        displayable->damage[i].x = -1;
        displayable->damage[i].y = -1;
        displayable->damage[i].w = -1;
        displayable->damage[i].h = -1;
    }
    displayable->lastSurface = NULL;
    if (!(displayable->flags & DISPLAYABLE_VIDEO)) {
        if (!initVideoDisplayable(displayable)) {
            removeDisplayable(displayable->cid, 1);
            return;
        }
    }
    for (i = 0; i < deviceInfo.ndisplays; i++) {
        if (displays[i].attached == 1) {
            int j;

            for (j = 0; j < displays[i].displayableCount; j++) {
                if (displays[i].displayables[j] == displayable->cid) {
                    clearDisplay(displays[i].index);
                    assignLayers(displays[i].displayables, displays[i].displayableCount, displays[i].index);
                    flipBackground(displays[i].terminated, displays[i].index);
                    updateDisplay(displays[i].index);
                    break;
                }
            }
        }
    }
    waitForUpdates();
    if (oldSurface0 != NULL) {
        if (chip == CHIP_FPGA16 && differs)
            surfaceFree(oldSurface0, 0, 0);
        else
            surfaceFree(oldSurface0, 1, 0);
    }
    if (oldSurface1 != NULL && oldSurface1 != oldSurface0) {
        if (chip == CHIP_FPGA16 && differs)
            surfaceFree(oldSurface1, 0, 0);
        else
            surfaceFree(oldSurface1, 1, 0);
    }
    if (oldAlpha0 != NULL) {
        if (chip == CHIP_FPGA16 && differs)
            surfaceFree(oldAlpha0, 0, 0);
        else
            surfaceFree(oldAlpha0, 1, 0);
    }
    if (oldAlpha1 != NULL && oldAlpha1 != oldAlpha0) {
        if (chip == CHIP_FPGA16 && differs)
            surfaceFree(oldAlpha1, 0, 0);
        else
            surfaceFree(oldAlpha1, 1, 0);
    }
}
