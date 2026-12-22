#include <stdlib.h>
#include <string.h>

#include "hblog.h"
#include "layermanager.h"
#include "surfacecache.h"
#include "updatethread.h"

gf_dev_t getDevice(void)
{
    return device;
}

int getNumberOfDisplays(void)
{
    return deviceInfo.ndisplays;
}

int getNextUid(Displayable *displayable)
{
    int uid = -1;
    int i;

    if (displayable == NULL)
        return uid;
    uid = displayable->uids[0];
    if (displayable->uids[1] > uid)
        uid = displayable->uids[1];
    if (displayable->uids[2] > uid)
        uid = displayable->uids[2];
    uid++;
    if (uid < 0) {
        uid = 0;
        for (i = 0; i < 3; i++) {
            if (displayable->uids[0] == uid || displayable->uids[1] == uid || displayable->uids[2] == uid)
                uid++;
            else
                break;
        }
    }
    return uid;
}

Display *getDisplay(unsigned index)
{
    int i;

    if (index >= deviceInfo.ndisplays)
        return NULL;
    if (displays[index].attached == 0) {
        if (gf_display_attach(&displays[index].display, device, index, &displays[index].info) == GF_ERR_OK) {
            if (chip == CHIP_WINSIM)
                displays[index].info.nlayers = 6;
            if (chip == CHIP_EMP && empOption == 2)
                displays[index].info.nlayers = 1;
            if (verbose) {
                hb_info("getDisplay: Attached display %d", index);
                hb_info("getDisplay:   Number of layers: %d\n", displays[index].info.nlayers);
            }
        } else {
            if (verbose)
                hb_warning("getDisplay: Try to access not available display %d", index);
            displays[index].attached = -1;
            return NULL;
        }
        displays[index].layers = calloc(1, displays[index].info.nlayers * sizeof(Layer));
        if (displays[index].layers == NULL) {
            hb_error("getDisplay: Could not allocate memory");
            return NULL;
        }
        displays[index].terminated = -1;
        displays[index].changed = 0;
        for (i = 0; i < displays[index].info.nlayers; i++) {
            displays[index].layers[i].index = i;
            displays[index].layers[i].layer = NULL;
            displays[index].layers[i].surfaces[0] = NULL;
            displays[index].layers[i].surfaces[1] = NULL;
            displays[index].layers[i].surfaces[2] = NULL;
            displays[index].layers[i].states[0] = 0;
            displays[index].layers[i].states[1] = 0;
            displays[index].layers[i].states[2] = 0;
            displays[index].layers[i].current = 2;
            displays[index].layers[i].enabled = 0;
            displays[index].layers[i].attached = 0;
            displays[index].layers[i].displayables = NULL;
            displays[index].layers[i].alphaSurfaces[0] = NULL;
            displays[index].layers[i].alphaSurfaces[1] = NULL;
            displays[index].layers[i].alphaSurfaces[2] = NULL;
            displays[index].layers[i].display = NULL;
            displays[index].layers[i].displayableCount = 0;
            displays[index].layers[i].merged = 0;
            displays[index].layers[i].transparent = 0;
            displays[index].layers[i].format = -1;
            displays[index].layers[i].x1 = -1;
            displays[index].layers[i].y1 = -1;
            displays[index].layers[i].x2 = -1;
            displays[index].layers[i].y2 = -1;
            displays[index].layers[i].overlapping = 0;
            displays[index].layers[i].video = 0;
            displays[index].layers[i].opacity = 255;
            displays[index].layers[i].oldSurfaces[0] = NULL;
            displays[index].layers[i].oldSurfaces[1] = NULL;
            displays[index].layers[i].oldSurfaces[2] = NULL;
            displays[index].layers[i].oldAlphaSurfaces[0] = NULL;
            displays[index].layers[i].oldAlphaSurfaces[1] = NULL;
            displays[index].layers[i].oldAlphaSurfaces[2] = NULL;
            displays[index].layers[i].hasOldSurfaces = 0;
        }
        displays[index].attached = 1;
        displays[index].state = 0;
        displays[index].displayables = NULL;
        displays[index].displayableCount = 0;
        if (chip == CHIP_CORAL) {
            displays[index].maxLayers = 1;
            displays[index].firstLayer = 1;
        } else if (chip == CHIP_FPGA) {
            displays[index].maxLayers = 1;
            displays[index].firstLayer = 0;
        } else if (chip == CHIP_CARMINE) {
            displays[index].maxLayers = 1;
            displays[index].firstLayer = 0;
        } else if (chip == CHIP_EMP) {
            if (empOption == 2)
                displays[index].maxLayers = 1;
            else
                displays[index].maxLayers = displays[index].info.nlayers;
            displays[index].firstLayer = 0;
        } else if (chip == CHIP_WINSIM) {
            displays[index].maxLayers = 6;
            displays[index].firstLayer = 0;
        } else if (chip == CHIP_VMWARE) {
            displays[index].maxLayers = 1;
            displays[index].firstLayer = 0;
        } else if (chip == CHIP_CARMINE16) {
            displays[index].maxLayers = 4;
            displays[index].firstLayer = 0;
        } else if (chip == CHIP_CARMINE24) {
            displays[index].maxLayers = 4;
            displays[index].firstLayer = 0;
        } else if (chip == CHIP_ATLAS) {
            displays[index].maxLayers = 0;
            displays[index].firstLayer = 0;
        } else if (chip == CHIP_FPGA16) {
            displays[index].maxLayers = 1;
            displays[index].firstLayer = 0;
        }
        if (index < 8 && firstLayers[index] != -1)
            displays[index].firstLayer = firstLayers[index];
    } else if (displays[index].attached == -1) {
        return NULL;
    }
    return &displays[index];
}

int hasDisplaySize(int index, int w, int h)
{
    Display *display = getDisplay(index);

    if (display != NULL) {
        if (display->info.xres == w && display->info.yres == h)
            return 1;
    }
    return 0;
}

void clearDisplay(int index)
{
    Display *display = getDisplay(index);
    unsigned i;
    unsigned j;

    if (display == NULL)
        return;
    waitForUpdates();
    if (display->state == 1)
        return;
    for (i = 0; i < display->info.nlayers; i++) {
        Layer *layer = &display->layers[i];

        if (layer->attached) {
            for (j = 0; j < 3; j++) {
                LayerUpdate *update = &updateList.displays[index].layers[i * 3 + j];

                memset(update, 0, sizeof(LayerUpdate));
            }
        }
        while (layer->displayables != NULL) {
            ListNode *node = layer->displayables;
            Displayable *displayable = node->data;
            ListNode *other;
            int unused = 1;
            int single;

            layer->displayables = node->next;
            listRemove(&displayable->layers, layer);
            free(node);
            for (other = displayable->layers; other != NULL; other = other->next) {
                if (((Layer *)other->data)->displayableCount == 1) {
                    unused = 0;
                    break;
                }
            }
            single = layer->displayableCount == 1;
            unused &= single;
            if (unused) {
                if (displayable->surfaces[0] != layer->surfaces[0] && displayable->surfaces[1] != layer->surfaces[0] &&
                    layer->surfaces[0] != NULL) {
                    freeLayerSurface(layer->surfaces[0], 0);
                    if (layer->alphaSurfaces[0] != NULL)
                        surfaceFree(layer->alphaSurfaces[0], 1, 0);
                }
                if (displayable->surfaces[0] != layer->surfaces[1] && displayable->surfaces[1] != layer->surfaces[1] &&
                    layer->surfaces[1] != NULL) {
                    freeLayerSurface(layer->surfaces[1], 0);
                    if (layer->alphaSurfaces[1] != NULL)
                        surfaceFree(layer->alphaSurfaces[1], 1, 0);
                }
                if (displayable->surfaces[0] != layer->surfaces[2] && displayable->surfaces[1] != layer->surfaces[2] &&
                    layer->surfaces[2] != NULL) {
                    freeLayerSurface(layer->surfaces[2], 0);
                    if (layer->alphaSurfaces[2] != NULL)
                        surfaceFree(layer->alphaSurfaces[2], 1, 0);
                }
            } else if (single <= 0) {
                if (layer->surfaces[0] != NULL)
                    layer->oldSurfaces[0] = layer->surfaces[0];
                if (layer->surfaces[1] != NULL)
                    layer->oldSurfaces[1] = layer->surfaces[1];
                if (layer->surfaces[2] != NULL)
                    layer->oldSurfaces[2] = layer->surfaces[2];
                if (layer->alphaSurfaces[0] != NULL)
                    layer->oldAlphaSurfaces[0] = layer->alphaSurfaces[0];
                if (layer->alphaSurfaces[1] != NULL)
                    layer->oldAlphaSurfaces[1] = layer->alphaSurfaces[1];
                if (layer->alphaSurfaces[2] != NULL)
                    layer->oldAlphaSurfaces[2] = layer->alphaSurfaces[2];
                layer->hasOldSurfaces = 1;
            }
            layer->surfaces[0] = NULL;
            layer->alphaSurfaces[0] = NULL;
            layer->surfaces[1] = NULL;
            layer->alphaSurfaces[1] = NULL;
            layer->surfaces[2] = NULL;
            layer->alphaSurfaces[2] = NULL;
        }
        layer->displayableCount = 0;
        layer->format = -1;
        layer->x1 = -1;
        layer->y1 = -1;
        layer->x2 = -1;
        layer->y2 = -1;
        layer->opacity = 255;
        layer->merged = 0;
        layer->transparent = 0;
        layer->overlapping = 0;
        layer->video = 0;
        layer->enabled = 0;
        layer->states[0] = 0;
        layer->states[1] = 0;
        layer->states[2] = 0;
        if (chip == CHIP_CORAL || chip == CHIP_FPGA || chip == CHIP_EMP || chip == CHIP_VMWARE ||
            chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24 || chip == CHIP_ATLAS || chip == CHIP_WINSIM ||
            chip == CHIP_FPGA16)
            display->order[i] = i;
    }
    if (chip == CHIP_CARMINE) {
        display->order[0] = 0;
        display->order[1] = 1;
        display->order[2] = 3;
        display->order[3] = 4;
        display->order[4] = 5;
        display->order[5] = 7;
        display->order[6] = 6;
        display->order[7] = 2;
    }
}

int useSecondLayerSet(Display *display)
{
    if (display == NULL)
        return 0;
    if (chip == CHIP_CORAL) {
        if (display->index == 0)
            return 1;
    } else if (chip == CHIP_CARMINE || chip == CHIP_EMP || chip == CHIP_FPGA || chip == CHIP_WINSIM ||
               chip == CHIP_VMWARE || chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24 || chip == CHIP_ATLAS ||
               chip == CHIP_FPGA16) {
        return 0;
    }
    return 0;
}

Layer *getLayer(Display *display, unsigned index)
{
    Layer *layer;

    if (display == NULL)
        return NULL;
    if (index >= display->info.nlayers)
        return NULL;
    layer = &display->layers[index];
    if (layer->attached == 0) {
        if (gf_layer_attach(&layer->layer, display->display, index, 0) == GF_ERR_OK) {
            if (verbose)
                hb_info("getLayer: Attached on display %d layer %d", display->index, index);
        } else if (gf_layer_attach(&layer->layer, display->display, index, GF_LAYER_ATTACH_PASSIVE) == GF_ERR_OK) {
            if (verbose)
                hb_info("getLayer: Attached passively on display %d layer %d", display->index, index);
        } else {
            hb_error("getLayer: gf_layer_attach() failed");
            return NULL;
        }
        layer->attached = 1;
        layer->display = display;
        layer->displayableCount = 0;
        layer->format = -1;
        layer->x1 = -1;
        layer->y1 = -1;
        layer->x2 = -1;
        layer->y2 = -1;
        layer->transparent = 0;
        layer->overlapping = 0;
        layer->video = 0;
        layer->opacity = 255;
    }
    return layer;
}

DisplaySettings *findSettings(Displayable *displayable, Display *display)
{
    ListNode *node;

    if (displayable == NULL)
        return NULL;
    if (display == NULL)
        return NULL;
    for (node = displayable->settings; node != NULL; node = node->next) {
        DisplaySettings *settings = node->data;

        if (settings->display == display)
            return settings;
    }
    return NULL;
}
