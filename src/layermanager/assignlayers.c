#include <stdlib.h>

#include "hblog.h"
#include "layermanager.h"
#include "updatethread.h"

#define moveToNextLayer(videoLayer)                                                  \
    do {                                                                             \
        int swap = 0;                                                                \
                                                                                     \
        if (next->flags & DISPLAYABLE_VIDEO) {                                       \
            position = getVideoLayerPosition(index);                                 \
        } else if (isVideoLayerMoved(index)) {                                       \
            if (hasVideo(cids, count, videoIndex)) {                                 \
                if (isNextTransparent(cids, count, i + 1)) {                         \
                    if (used < display->maxLayers) {                                 \
                        swap = 1;                                                    \
                        if (display->firstLayer < position)                          \
                            position--;                                              \
                    } else if (display->order[position] == videoLayer) {             \
                        position--;                                                  \
                    }                                                                \
                } else {                                                             \
                    swap = 1;                                                        \
                    if (display->firstLayer < position)                              \
                        position--;                                                  \
                }                                                                    \
            } else if (used <= display->maxLayers) {                                 \
                if (display->firstLayer < position)                                  \
                    position--;                                                      \
                if (display->order[position] == videoLayer)                          \
                    position--;                                                      \
            } else if (display->order[position] == videoLayer) {                     \
                position--;                                                          \
            }                                                                        \
        } else if (display->order[position] == videoLayer) {                         \
            position--;                                                              \
        }                                                                            \
        if (swap) {                                                                  \
            int videoPosition = getVideoLayerPosition(index);                        \
            int layerIndex = display->order[videoPosition];                          \
                                                                                     \
            display->order[videoPosition] = display->order[videoPosition - 1];       \
            display->order[videoPosition - 1] = layerIndex;                          \
        }                                                                            \
    } while (0)

void assignLayers(int *cids, unsigned count, int index)
{
    Display *display = getDisplay(index);
    unsigned position;
    unsigned used;
    unsigned i;
    int videoIndex;
    int lastCid;
    unsigned j;

    if (cids == NULL && count != 0)
        return;
    if (display == NULL)
        return;
    position = display->info.nlayers - 1;
    used = 0;
    videoIndex = 0;
    lastCid = -1;
    if (display->state == 1)
        return;
    for (i = 0; i < count; i++) {
        Displayable *displayable = findDisplayable(cids[i]);

        if (displayable != NULL)
            lastCid = displayable->cid;
    }
    for (i = 0; i < count; i++) {
        Displayable *displayable = findDisplayable(cids[i]);
        Displayable *next = NULL;
        DisplaySettings *settings;
        Layer *layer;
        int opacity;
        int overlapping;

        if (displayable == NULL)
            continue;
        opacity = 255;
        settings = findSettings(displayable, display);
        if (position > display->info.nlayers - 1) {
            hb_error("enqueueDisplayables: Could not enqueue displayable %d", cids[i]);
            continue;
        }
        if (settings != NULL)
            opacity = settings->opacity;
        if (chip == CHIP_CARMINE && !(displayable->flags & DISPLAYABLE_TRANSPARENT) && display->maxLayers > used &&
            hasTransparent(cids, count, i) && isVideoLayerMoved(display->index)) {
            int layerIndex = display->order[position - 2];

            display->order[position - 2] = display->order[position - 1];
            display->order[position - 1] = display->order[position];
            display->order[position] = layerIndex;
        }
        if (chip == CHIP_ATLAS && (displayable->flags & DISPLAYABLE_VIDEO))
            continue;
        if (displayable->flags & DISPLAYABLE_VIDEO) {
            position = getVideoLayerPosition(index);
            layer = getLayer(display, display->order[position]);
            layer->video = 1;
            videoIndex = findInt(cids, count, displayable->cid) + 1;
        } else {
            layer = getLayer(display, display->order[position]);
        }
        insertDisplayable(index, display->order[position], displayable);
        overlapping = layer->overlapping;
        layer->overlapping = calculateBounds(layer, &layer->x1, &layer->y1, &layer->x2, &layer->y2);
        if (layer->overlapping == 0 && overlapping == 1) {
            if (!needsBlending(layer)) {
                layer->transparent = 0;
                layer->format = -1;
                used--;
            }
        }
        if (lastCid == cids[i]) {
            layer->merged = 1;
            layer->transparent = 0;
        }
        if (((displayable->flags & DISPLAYABLE_TRANSPARENT) || (opacity < 255 && layer->displayableCount > 1) ||
             layer->overlapping) &&
            layer->transparent == 0 && layer->merged == 0) {
            if (display->maxLayers > used)
                layer->format = used;
            used++;
            layer->transparent = 1;
        } else if (lastCid == cids[i] && layer->displayableCount == 1 &&
                   (displayable->flags & DISPLAYABLE_TRANSPARENT) && used < display->maxLayers) {
            used++;
            layer->transparent = 1;
        }
        for (j = i + 1; j < count; j++) {
            next = findDisplayable(cids[j]);
            if (next != NULL)
                break;
        }
        if (next == NULL)
            continue;
        if (chip == CHIP_CORAL) {
            moveToNextLayer(4);
        } else if (chip == CHIP_FPGA) {
            if (next->flags & DISPLAYABLE_VIDEO)
                position = 1;
            else if (!hasVideo(cids, count, videoIndex))
                position = 0;
        } else if (chip == CHIP_CARMINE) {
            moveToNextLayer(6);
        } else if (chip == CHIP_EMP) {
            if (empOption == 2)
                position = 0;
            else
                moveToNextLayer(6);
        } else if (chip == CHIP_WINSIM) {
            moveToNextLayer(4);
        } else if (chip == CHIP_VMWARE) {
            position = 0;
        } else if (chip == CHIP_CARMINE16) {
            moveToNextLayer(6);
        } else if (chip == CHIP_CARMINE24) {
            moveToNextLayer(6);
        } else if (chip == CHIP_ATLAS) {
            if (position != 0)
                position--;
        } else if (chip == CHIP_FPGA16) {
            if (next->flags & DISPLAYABLE_VIDEO)
                position = 1;
            else if (!hasVideo(cids, count, videoIndex))
                position = 0;
        }
    }
    if (chip == CHIP_CARMINE || chip == CHIP_CORAL || (chip == CHIP_EMP && empOption != 2) || chip == CHIP_WINSIM ||
        chip == CHIP_VMWARE || chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24)
        updateList.displays[index].reorder = 1;
    if (chip == CHIP_FPGA || chip == CHIP_FPGA16 || (chip == CHIP_EMP && empOption == 2)) {
        for (i = 0; i < count; i++) {
            Displayable *displayable = findDisplayable(cids[i]);

            if (displayable != NULL && !(displayable->flags & DISPLAYABLE_VIDEO)) {
                ListNode *node;

                for (node = displayable->layers; node != NULL; node = node->next) {
                    Layer *layer = node->data;

                    if (layer->displayableCount == 1 &&
                        (displayable->w != display->info.xres || displayable->h != display->info.yres))
                        layer->displayableCount = 2;
                }
            }
        }
    }
    if (display->state == 2) {
        for (i = 0; i < display->info.nlayers; i++) {
            if (display->layers[i].displayableCount == 1)
                display->layers[i].displayableCount = 2;
        }
    }
    assignSurfaces(index);
}
