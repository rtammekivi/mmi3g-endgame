#include <pthread.h>

#include "gf.h"
#include "hblog.h"
#include "layermanager.h"
#include "surfacecache.h"

#define setInvalid()          \
    do {                      \
        if (alphaSid != NULL) \
            *alphaSid = -1;   \
        if (uid != NULL)      \
            *uid = -1;        \
    } while (0)


#define AFTER_CURRENT(layer, array) \
    ((layer)->current == 0 ? (layer)->array[1] : (layer)->current == 1 ? (layer)->array[2] : (layer)->array[0])

#define BEFORE_CURRENT(layer, array) \
    ((layer)->current == 0 ? (layer)->array[2] : (layer)->current == 1 ? (layer)->array[0] : (layer)->array[1])

int getVirtualFrameBufferId(int cid, int *alphaSid, int *uid)
{
    ListNode *node = displayables;

    pthread_mutex_lock(&updateMutex);
    while (node != NULL) {
        Displayable *displayable = node->data;
        if (displayable->cid == cid) {
            gf_surface_info_t info;
            gf_surface_t surface = displayable->current == 0 ? displayable->surfaces[1] : displayable->surfaces[0];
            gf_surface_t alphaSurface =
                displayable->current == 0 ? displayable->alphaSurfaces[1] : displayable->alphaSurfaces[0];
            int sid = -1;
            ListNode *entry;

            if (alphaSid != NULL)
                *alphaSid = -1;
            if (uid != NULL)
                *uid = sid;
            if (displayable->flags & DISPLAYABLE_VIDEO)
                return -1;
            for (entry = displayable->layers; entry != NULL; entry = entry->next) {
                Layer *layer = entry->data;
                if (layer->displayableCount == 1) {
                    if (layer->states[layer->current] == BUFFER_FREE || layer->states[layer->current] == BUFFER_QUEUED
                        || layer->states[layer->current] == BUFFER_OUTDATED)
                        layer->states[layer->current] = BUFFER_OUTDATED;
                }
            }
            if ((displayable->flags & DISPLAYABLE_SYNC_BUFFERS) && surface != displayable->lastSurface) {
                if (displayable->buffers == 2) {
                    int index = (displayable->currentBuffer + 1) % 2;
                    int x1 = displayable->damage[index].x == -1 ? 0 : displayable->damage[index].x;
                    int y1 = displayable->damage[index].y == -1 ? 0 : displayable->damage[index].y;
                    int x2 = displayable->damage[index].w == -1 ? displayable->w - 1
                                                                : x1 + displayable->damage[index].w - 1;
                    int y2 = displayable->damage[index].h == -1 ? displayable->h - 1
                                                                : y1 + displayable->damage[index].h - 1;
                    displayable->damage[index].x = -1;
                    displayable->damage[index].y = -1;
                    displayable->damage[index].w = -1;
                    displayable->damage[index].h = -1;
                    gf_context_set_surface(gfContext, surface);
                    if (gf_draw_begin(gfContext) != GF_ERR_OK) {
                        hb_error("getVirtualFrameBufferId: gf_draw_begin() failed");
                        setInvalid();
                        pthread_mutex_unlock(&updateMutex);
                        return -1;
                    }
                    gf_draw_blit2(gfContext, displayable->lastSurface, NULL, x1, y1, x2, y2, x1, y1);
                    gf_draw_flush(gfContext);
                    gf_draw_end(gfContext);
                    if (alphaSurface != NULL) {
                        gf_context_set_surface(gfContext, alphaSurface);
                        if (gf_draw_begin(gfContext) != GF_ERR_OK) {
                            hb_error("getVirtualFrameBufferId: gf_draw_begin() failed");
                            setInvalid();
                            pthread_mutex_unlock(&updateMutex);
                            return -1;
                        }
                        gf_draw_blit2(gfContext,
                                      displayable->current != 0 ? displayable->alphaSurfaces[1]
                                                                : displayable->alphaSurfaces[0],
                                      NULL, x1, y1, x2, y2, x1, y1);
                        gf_draw_flush(gfContext);
                        gf_draw_end(gfContext);
                    }
                } else {
                    int next = (displayable->currentBuffer + 1) % 3;
                    int previous = (displayable->currentBuffer + 2) % 3;
                    Layer *layer = NULL;
                    ListNode *layerNode;

                    for (layerNode = displayable->layers; layerNode != NULL; layerNode = layerNode->next) {
                        layer = layerNode->data;
                        if (layer->displayableCount == 1)
                            break;
                        layer = NULL;
                    }
                    if (layer != NULL) {
                        int i;
                        int x1 = -1;
                        int y1 = -1;
                        int x2 = -1;
                        int y2 = -1;

                        for (i = 0; i <= 1; i++) {
                            gf_surface_t source = NULL;
                            gf_surface_t alphaSource = NULL;

                            switch (i) {
                            case 0:
                                x1 = displayable->damage[next].x == -1 ? 0 : displayable->damage[next].x;
                                y1 = displayable->damage[next].y == -1 ? 0 : displayable->damage[next].y;
                                x2 = displayable->damage[next].w == -1 ? displayable->w - 1
                                                                       : x1 + displayable->damage[next].w - 1;
                                y2 = displayable->damage[next].h == -1 ? displayable->h - 1
                                                                       : y1 + displayable->damage[next].h - 1;
                                displayable->damage[next].x = -1;
                                displayable->damage[next].y = -1;
                                displayable->damage[next].w = -1;
                                displayable->damage[next].h = -1;
                                source = AFTER_CURRENT(layer, surfaces);
                                alphaSource = AFTER_CURRENT(layer, alphaSurfaces);
                                break;
                            case 1:
                                x1 = displayable->damage[previous].x == -1 ? 0 : displayable->damage[previous].x;
                                y1 = displayable->damage[previous].y == -1 ? 0 : displayable->damage[previous].y;
                                x2 = displayable->damage[previous].w == -1
                                         ? displayable->w - 1
                                         : x1 + displayable->damage[previous].w - 1;
                                y2 = displayable->damage[previous].h == -1
                                         ? displayable->h - 1
                                         : y1 + displayable->damage[previous].h - 1;
                                source = BEFORE_CURRENT(layer, surfaces);
                                alphaSource = BEFORE_CURRENT(layer, alphaSurfaces);
                                break;
                            }
                            gf_context_set_surface(gfContext, surface);
                            if (gf_draw_begin(gfContext) != GF_ERR_OK) {
                                hb_error("getVirtualFrameBufferId: gf_draw_begin() failed");
                                setInvalid();
                                pthread_mutex_unlock(&updateMutex);
                                return -1;
                            }
                            gf_draw_blit2(gfContext, source, NULL, x1, y1, x2, y2, x1, y1);
                            gf_draw_flush(gfContext);
                            gf_draw_end(gfContext);
                            if (alphaSurface != NULL) {
                                gf_context_set_surface(gfContext, alphaSurface);
                                if (gf_draw_begin(gfContext) != GF_ERR_OK) {
                                    hb_error("getVirtualFrameBufferId: gf_draw_begin() failed");
                                    setInvalid();
                                    pthread_mutex_unlock(&updateMutex);
                                    return -1;
                                }
                                gf_draw_blit2(gfContext, alphaSource, NULL, x1, y1, x2, y2, x1, y1);
                                gf_draw_flush(gfContext);
                                gf_draw_end(gfContext);
                            }
                        }
                    }
                }
            }
            displayable->lastSurface = surface;
            if (displayable->current == 0) {
                if (displayable->surfaces[1] != NULL) {
                    gf_surface_get_info(displayable->surfaces[1], &info);
                    sid = info.sid;
                    if (uid != NULL)
                        *uid = displayable->uids[displayable->currentBuffer];
                }
                if (displayable->alphaSurfaces[1] != NULL) {
                    gf_surface_get_info(displayable->alphaSurfaces[1], &info);
                    if (info.sid == -1) {
                        hb_error("getVirtualFrameBufferId: Alpha SID is invalid");
                        setInvalid();
                        pthread_mutex_unlock(&updateMutex);
                        return -1;
                    }
                    if (alphaSid != NULL)
                        *alphaSid = info.sid;
                }
            } else {
                if (displayable->surfaces[0] != NULL) {
                    gf_surface_get_info(displayable->surfaces[0], &info);
                    sid = info.sid;
                    if (uid != NULL)
                        *uid = displayable->uids[displayable->currentBuffer];
                }
                if (displayable->alphaSurfaces[0] != NULL) {
                    gf_surface_get_info(displayable->alphaSurfaces[0], &info);
                    if (info.sid == -1) {
                        hb_error("getVirtualFrameBufferId: Alpha SID is invalid");
                        setInvalid();
                        pthread_mutex_unlock(&updateMutex);
                        return -1;
                    }
                    if (alphaSid != NULL)
                        *alphaSid = info.sid;
                }
            }
            if (sid == -1) {
                hb_error("getVirtualFrameBufferId: SID is invalid");
                setInvalid();
                pthread_mutex_unlock(&updateMutex);
                return -1;
            }
            pthread_mutex_unlock(&updateMutex);
            return sid;
        }
        node = node->next;
    }
    pthread_mutex_unlock(&updateMutex);
    setInvalid();
    return -1;
}
