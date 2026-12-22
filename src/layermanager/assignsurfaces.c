#include "hblog.h"
#include "layermanager.h"
#include "surfacecache.h"

#define FRONT(displayable, array) \
    ((displayable)->current == 0 ? (displayable)->array##1 : (displayable)->array##0)
#define BACK(displayable, array) \
    ((displayable)->current == 0 ? (displayable)->array##0 : (displayable)->array##1)

#define createSurface(n, message) \
    do { \
        if (chip == CHIP_CARMINE || chip == CHIP_CORAL || chip == CHIP_EMP || chip == CHIP_WINSIM \
            || chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24) { \
            if (surfaceCreateLayer(&layer->surface##n, &layer->layer, 1, 0, displayable->w, displayable->h, \
                                   pixelFormat, NULL, 1) != GF_ERR_OK) { \
                hb_error("assignSurfaces: gf_surface_create() failed"); \
                layer->surface##n = NULL; \
                return; \
            } \
        } else if (chip == CHIP_VMWARE || chip == CHIP_ATLAS || chip == CHIP_FPGA || chip == CHIP_FPGA16) { \
            if (surfaceCreateLayer(&layer->surface##n, &layer->layer, 1, 0, displayable->w, displayable->h, \
                                   pixelFormat, NULL, 1) != GF_ERR_OK) { \
                hb_error(message); \
                layer->surface##n = NULL; \
                return; \
            } \
        } \
    } while (0)

#define createAlphaSurface(n) \
    do { \
        if ((displayable->flags & DISPLAYABLE_TRANSPARENT) \
            && (chip == CHIP_CORAL || chip == CHIP_CARMINE16 || chip == CHIP_CARMINE24)) { \
            if (surfaceCreateLayer(&layer->alphaSurface##n, &layer->layer, 1, 0, displayable->w, displayable->h, \
                                   GF_FORMAT_BYTE, NULL, 65) != GF_ERR_OK) { \
                hb_error("assignSurfaces: gf_surface_create() failed"); \
                layer->alphaSurface##n = NULL; \
                return; \
            } \
        } else if ((displayable->flags & DISPLAYABLE_TRANSPARENT) && chip == CHIP_FPGA16) { \
            if (surfaceCreateLayer(&layer->alphaSurface##n, &layer->layer, 1, 0, displayable->w, displayable->h, \
                                   GF_FORMAT_BYTE, NULL, 65) != GF_ERR_OK) { \
                hb_error("assignSurfaces: gf_surface_create_layer() failed"); \
                layer->alphaSurface##n = NULL; \
                return; \
            } \
        } \
    } while (0)

#define leaveTripleBuffering(displayable) \
    do { \
        if ((displayable)->buffers == 3) { \
            if ((displayable)->current == 0) \
                (displayable)->currentBuffer = 1; \
            else \
                (displayable)->currentBuffer = 0; \
        } \
        (displayable)->buffers = 2; \
    } while (0)

void assignSurfaces(int index)
{
    ListNode *node = displayables;

    pthread_mutex_lock(&updateMutex);
    while (node != NULL) {
        Displayable *displayable = node->data;
        ListNode *layerNode = displayable->layers;
        int i;

        if (displayable->flags & DISPLAYABLE_VIDEO) {
            node = node->next;
            continue;
        }
        for (i = 0; i < 3; i++) {
            displayable->damage[i].x = -1;
            displayable->damage[i].y = -1;
            displayable->damage[i].w = -1;
            displayable->damage[i].h = -1;
        }
        displayable->shown[index] = -1;
        while (layerNode != NULL) {
            Layer *layer = layerNode->data;
            if (layer->display->index == index) {
                ListNode *otherNode;
                Layer *other = NULL;

                for (otherNode = displayable->layers; otherNode != NULL; otherNode = otherNode->next) {
                    other = otherNode->data;
                    if (other != layer && other->displayableCount == 1)
                        break;
                    other = NULL;
                }
                if (layer->displayableCount == 1 && other == NULL) {
                    displayable->uids[2] = getNextUid(displayable);
                    displayable->buffers = 3;
                    if (layer->current == 0) {
                        layer->surface0 = FRONT(displayable, surface);
                        layer->alphaSurface0 = FRONT(displayable, alphaSurface);
                        layer->surface2 = BACK(displayable, surface);
                        layer->alphaSurface2 = BACK(displayable, alphaSurface);
                        createSurface(1, "assignSurfaces: gf_surface_create_layer() failed");
                        createAlphaSurface(1);
                    } else if (layer->current == 1) {
                        layer->surface1 = FRONT(displayable, surface);
                        layer->alphaSurface1 = FRONT(displayable, alphaSurface);
                        layer->surface0 = BACK(displayable, surface);
                        layer->alphaSurface0 = BACK(displayable, alphaSurface);
                        createSurface(2, "assignSurfaces: gf_surface_create_layer failed");
                        createAlphaSurface(2);
                    } else {
                        layer->surface2 = FRONT(displayable, surface);
                        layer->alphaSurface2 = FRONT(displayable, alphaSurface);
                        layer->surface1 = BACK(displayable, surface);
                        layer->alphaSurface1 = BACK(displayable, alphaSurface);
                        createSurface(0, "assignSurfaces: gf_surface_create() failed");
                        createAlphaSurface(0);
                    }
                    displayable->shown[index] = 0;
                } else if (layer->displayableCount == 1 && other != NULL) {
                    switch (other->current - layer->current) {
                    case 0:
                        layer->surface0 = other->surface0;
                        layer->surface1 = other->surface1;
                        layer->surface2 = other->surface2;
                        layer->alphaSurface0 = other->alphaSurface0;
                        layer->alphaSurface1 = other->alphaSurface1;
                        layer->alphaSurface2 = other->alphaSurface2;
                        break;
                    case 1:
                    case -2:
                        layer->surface0 = other->surface1;
                        layer->surface1 = other->surface2;
                        layer->surface2 = other->surface0;
                        layer->alphaSurface0 = other->alphaSurface1;
                        layer->alphaSurface1 = other->alphaSurface2;
                        layer->alphaSurface2 = other->alphaSurface0;
                        break;
                    case -1:
                    case 2:
                        layer->surface0 = other->surface2;
                        layer->surface1 = other->surface0;
                        layer->surface2 = other->surface1;
                        layer->alphaSurface0 = other->alphaSurface2;
                        layer->alphaSurface1 = other->alphaSurface0;
                        layer->alphaSurface2 = other->alphaSurface1;
                        break;
                    }
                    displayable->buffers = 3;
                    if (layer->surface1 == NULL) {
                        createSurface(1, "assignSurfaces: gf_surface_create_layer() failed");
                        createAlphaSurface(1);
                    }
                    if (layer->surface2 == NULL) {
                        createSurface(2, "assignSurfaces: gf_surface_create_layer() failed");
                        createAlphaSurface(2);
                    }
                    if (layer->surface0 == NULL) {
                        createSurface(0, "assignSurfaces: gf_surface_create_layer() failed");
                        createAlphaSurface(0);
                    }
                    displayable->shown[index] = 0;
                } else if (other != NULL) {
                    displayable->shown[index] = 1;
                } else {
                    leaveTripleBuffering(displayable);
                    displayable->shown[index] = 1;
                }
                layerNode = layerNode->next;
                break;
            }
            layerNode = layerNode->next;
        }
        if (displayable->shown[index] == -1 && displayable->layers == NULL)
            leaveTripleBuffering(displayable);
        node = node->next;
    }
    pthread_mutex_unlock(&updateMutex);
}
