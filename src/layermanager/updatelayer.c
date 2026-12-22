#include <stdlib.h>
#include <string.h>

#include "hblog.h"
#include "layermanager.h"
#include "surfacecache.h"
#include "synchronizer.h"
#include "updatethread.h"

#define ALPHA_MODE_MAP 0x80102
#define ALPHA_MODE_MAP_PREMULTIPLIED 0x80602
#define ALPHA_MODE_PIXEL 0x10102
#define ALPHA_MODE_PIXEL_PREMULTIPLIED 0x10602
#define ALPHA_MODE_GLOBAL 0x40102
#define ALPHA_GLOBAL 0x40000

void updateLayer(Layer *layer, int trigger)
{
    Displayable *single = NULL;
    int videoLayer = -1;
    LayerUpdate *update;

    if (layer == NULL)
        return;
    if (chip == CHIP_CORAL) {
        videoLayer = 4;
    } else if (chip == CHIP_FPGA) {
        videoLayer = 1;
    } else if (chip == CHIP_EMP) {
        if (empOption == 2)
            videoLayer = 0;
        else if (layer->display->info.nlayers > 1)
            videoLayer = layer->display->info.nlayers - 2;
        else
            videoLayer = 0;
    } else if (chip == CHIP_CARMINE) {
        videoLayer = 6;
    } else if (chip == CHIP_WINSIM) {
        videoLayer = 4;
    } else if (chip == CHIP_VMWARE) {
        videoLayer = 0;
    } else if (chip == CHIP_CARMINE16) {
        videoLayer = 6;
    } else if (chip == CHIP_CARMINE24) {
        videoLayer = 6;
    } else if (chip == CHIP_ATLAS) {
        videoLayer = -1;
    } else if (chip == CHIP_FPGA16) {
        videoLayer = 1;
    }
    if (getLayerPosition(layer) < layer->display->firstLayer)
        return;
    pthread_mutex_lock(&updateMutex);
    update = &updateList.displays[layer->display->index].layers[layer->index * 3 + layer->current];
    memset(update, 0, sizeof(LayerUpdate));
    if (layer->enabled && layer->display->state != 1) {
        int count = 0;
        int x1 = layer->x1;
        int y1 = layer->y1;
        int x2 = layer->x2;
        int y2 = layer->y2;
        int merged = 0;
        unsigned layerOpacity = 255;
        ListNode *node;

        if (layer->video == 0) {
            if (videoLayer == layer->index) {
                if (getDisplay(layer->display->index) == NULL) {
                    pthread_mutex_unlock(&updateMutex);
                    return;
                }
                update->setVideo = 1;
                update->videoLayer = 0;
            }
            if (layer->displayableCount > 1) {
                makeLayerSurface(layer, x2 - x1 + 1, y2 - y1 + 1);
                clearLayerSurface(layer);
                if (layer->transparent) {
                    makeLayerAlphaSurface(layer);
                    clearLayerAlphaSurface(layer);
                } else {
                    freeAlphaSurface(layer);
                }
            }
        } else if (videoLayer == layer->index) {
            Displayable *displayable = layer->displayables->data;
            int x = displayable->source.x;
            int y = displayable->source.y;
            int w = displayable->source.w;
            int h = displayable->source.h;

            if (getDisplay(layer->display->index) == NULL) {
                pthread_mutex_unlock(&updateMutex);
                return;
            }
            update->setSource = 1;
            update->sx1 = x;
            update->sy1 = y;
            update->sx2 = x + w - 1;
            update->sy2 = y + h - 1;
            update->setVideo = 1;
            update->videoLayer = 1;
            update->videoWidth = x2 - x1 + 1;
            update->videoHeight = y2 - y1 + 1;
        }
        for (node = layer->displayables; node != NULL; node = node->next) {
            Displayable *displayable = node->data;
            DisplaySettings *settings;
            int opacity;

            if (displayable == NULL || !displayable->valid)
                continue;
            settings = findSettings(displayable, layer->display);
            opacity = 255;
            count++;
            if (settings != NULL)
                opacity = settings->opacity;
            if (layer->displayableCount == 1) {
                layerOpacity = opacity;
                layer->opacity = opacity;
                single = displayable;
            } else if (layer->display->state == 2 && node->next == NULL) {
                layerOpacity = opacity;
                layer->opacity = opacity;
                single = displayable;
            } else {
                layerOpacity = -1;
            }
            if (layer->video == 0 && opacity < 255 && layer->displayableCount > 1) {
                makeDisplayableAlphaSurfaces(displayable);
                clearDisplayableAlphaSurface(displayable);
                if (gf_context_set_surface(gfContext, LAYER_SURFACE(layer, layer->current)) != GF_ERR_OK) {
                    hb_error("renderLayer: gf_context_set_surface() failed");
                    pthread_mutex_unlock(&updateMutex);
                    return;
                }
            }
            if (layer->video == 0 && layer->displayableCount != 1) {
                if (displayable->cid == 0) {
                    Display *display = getDisplay(layer->display->index);

                    if (display == NULL) {
                        pthread_mutex_unlock(&updateMutex);
                        return;
                    }
                    if (display->terminated)
                        displayable->current = 0;
                    else
                        displayable->current = 1;
                }
                mergeDisplayable(layer, displayable, -x1, -y1, merged++);
            }
            if (displayable->flags & DISPLAYABLE_SYNC_UPDATES)
                syncRequest(displayable->cid);
        }
        if (single != NULL) {
            if (single->chroma.mode) {
                update->setChroma = 1;
                update->chroma.mode = single->chroma.mode;
                update->chroma.color0 = single->chroma.color0;
                update->chroma.color1 = single->chroma.color1;
            } else {
                update->setChroma = 0;
                update->chroma.mode = 0;
                update->chroma.color0 = 0;
                update->chroma.color1 = 0;
            }
        }
        if (single != NULL) {
            if (layer->display->state == 2 && layer->displayableCount == 2 && layer->displayables->next == NULL) {
                update->setSource = 1;
                update->sx1 = 0;
                update->sy1 = 0;
                update->sx2 = x2 - x1;
                update->sy2 = y2 - y1;
            } else {
                update->setSource = 1;
                update->sx1 = single->source.x;
                update->sy1 = single->source.y;
                update->sx2 = single->source.x + single->source.w - 1;
                update->sy2 = single->source.y + single->source.h - 1;
            }
        } else {
            update->setSource = 1;
            update->sx1 = 0;
            update->sy1 = 0;
            update->sx2 = x2 - x1;
            update->sy2 = y2 - y1;
        }
        if (layer->transparent > 0) {
            gf_alpha_t alpha;

            memset(&alpha, 0, sizeof(alpha));
            if (chip == CHIP_CORAL || chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24 || chip == CHIP_FPGA16) {
                if (single != NULL && (single->flags & DISPLAYABLE_PREMULTIPLIED))
                    alpha.mode = ALPHA_MODE_MAP_PREMULTIPLIED;
                else
                    alpha.mode = ALPHA_MODE_MAP;
                alpha.map = LAYER_ALPHA_SURFACE(layer, layer->current);
            } else if (chip == CHIP_FPGA || chip == CHIP_CARMINE || chip == CHIP_EMP || chip == CHIP_WINSIM ||
                       chip == CHIP_VMWARE) {
                if (single != NULL && (single->flags & DISPLAYABLE_PREMULTIPLIED))
                    alpha.mode = ALPHA_MODE_PIXEL_PREMULTIPLIED;
                else
                    alpha.mode = ALPHA_MODE_PIXEL;
                if (layerOpacity != -1 && chip != CHIP_CARMINE) {
                    alpha.mode |= ALPHA_GLOBAL;
                    alpha.m1 = layerOpacity;
                }
            }
            update->setAlpha = 1;
            update->alpha = alpha;
        } else {
            gf_alpha_t alpha;

            memset(&alpha, 0, sizeof(alpha));
            if (layerOpacity < 255) {
                alpha.mode = ALPHA_MODE_GLOBAL;
                alpha.m1 = layerOpacity;
            } else {
                alpha.mode = 0;
            }
            update->setAlpha = 1;
            update->alpha = alpha;
        }
        if (layer->video == 0) {
            update->setSurface = 1;
            update->surface = LAYER_SURFACE(layer, layer->current);
        }
        update->setDestination = 1;
        update->dx1 = x1;
        update->dy1 = y1;
        update->dx2 = x2;
        update->dy2 = y2;
        update->setEnabled = 1;
        if (count == 0) {
            Displayable *background = findDisplayable(0);

            update->enabled = 0;
            layer->enabled = 0;
            if (background != NULL && videoLayer != layer->index) {
                update->setSurface = 1;
                update->surface = background->surface1;
            } else if (videoLayer != layer->index) {
                createDummySurface();
                if (dummySurface != NULL) {
                    update->setSurface = 1;
                    update->surface = dummySurface;
                }
            }
        } else {
            update->enabled = 1;
        }
        if (layer->display->state == 2)
            single = NULL;
        if (layer->displayableCount > 0) {
            if (layer->displayableCount <= 1 && (single == NULL || !single->updated[layer->display->index])) {
                if (single != NULL) {
                    int next = (layer->current + 2) % 3;
                    LayerUpdate *previous = update;

                    update = &updateList.displays[layer->display->index].layers[layer->index * 3 + next];
                    *update = *previous;
                    update->surface = LAYER_SURFACE(layer, next);
                    update->alpha.map = LAYER_ALPHA_SURFACE(layer, next);
                    update->pending = 1;
                    memset(previous, 0, sizeof(LayerUpdate));
                    layer->states[next] = 1;
                }
            } else {
                if (prepareNextBuffer(layer)) {
                    layer->states[layer->current] = 1;
                    layer->current = (layer->current + 1) % 3;
                    update->pending = 1;
                    update->updated = 0;
                    if (single != NULL && layer->displayableCount == 1 && layer->video == 0 && single->copied == 0) {
                        single->copied = 1;
                        if (single->current == 0) {
                            single->surface1 = LAYER_SURFACE(layer, layer->current);
                            single->alphaSurface1 = LAYER_ALPHA_SURFACE(layer, layer->current);
                            single->surface0 = LAYER_SURFACE(layer, (layer->current + 2) % 3);
                            single->alphaSurface0 = LAYER_ALPHA_SURFACE(layer, (layer->current + 2) % 3);
                            single->currentBuffer = 1;
                        } else {
                            single->surface0 = LAYER_SURFACE(layer, layer->current);
                            single->alphaSurface0 = LAYER_ALPHA_SURFACE(layer, layer->current);
                            single->surface1 = LAYER_SURFACE(layer, (layer->current + 2) % 3);
                            single->alphaSurface1 = LAYER_ALPHA_SURFACE(layer, (layer->current + 2) % 3);
                            single->currentBuffer = 0;
                        }
                        swapUid(single, layer->current);
                    }
                } else if (single != NULL && single->updated[layer->display->index] && single->copied == 0) {
                    single->current = !single->current;
                    single->copied = 1;
                }
            }
        }
        syncMarkUpdating();
        pthread_mutex_unlock(&updateMutex);
        if (trigger)
            triggerUpdate();
    } else if (!layer->enabled) {
        Displayable *background = findDisplayable(0);

        update->pending = 1;
        update->setEnabled = 1;
        update->enabled = 0;
        if (background != NULL && videoLayer != layer->index) {
            update->setSurface = 1;
            update->surface = background->surface1;
        } else if (videoLayer != layer->index) {
            createDummySurface();
            if (dummySurface != NULL) {
                update->setSurface = 1;
                update->surface = dummySurface;
            }
        }
        layer->states[layer->current] = 1;
        if (videoLayer == layer->index) {
            if (getDisplay(layer->display->index) == NULL) {
                pthread_mutex_unlock(&updateMutex);
                return;
            }
            update->setVideo = 1;
            update->videoLayer = 0;
        }
        pthread_mutex_unlock(&updateMutex);
        if (trigger)
            triggerUpdate();
    }
}
