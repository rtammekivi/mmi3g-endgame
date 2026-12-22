#include <stdlib.h>
#include <sys/neutrino.h>
#include <sys/trace.h>

#include "hblog.h"
#include "layermanager.h"
#include "synchronizer.h"
#include "updatethread.h"

#define UPDATE_TERMINATED 0
#define UPDATE_REQUESTED 2

#define BUFFER_READY 1
#define BUFFER_SHOWN 2

void *runUpdateThread(void *arg)
{
    UpdateList *list = arg;
    unsigned i;
    unsigned j;
    int running = 1;
    int index;
    gf_layer_t **handles;
    int **buffers;
    unsigned *counts;

    if (list == NULL)
        return NULL;
    if (updatePriority != -1) {
        struct sched_param param;
        int policy;

        pthread_getschedparam(pthread_self(), &policy, &param);
        param.sched_priority = (unsigned char)updatePriority;
        pthread_setschedparam(pthread_self(), policy, &param);
    }
    handles = calloc(1, list->ndisplays * sizeof(gf_layer_t *));
    buffers = calloc(1, list->ndisplays * sizeof(int *));
    counts = calloc(1, list->ndisplays * sizeof(unsigned));
    if (handles == NULL || counts == NULL || buffers == NULL)
        running = 0;
    if (running) {
        for (i = 0; i < list->ndisplays; i++) {
            handles[i] = calloc(1, list->displays[i].nlayers * sizeof(gf_layer_t));
            if (handles[i] == NULL) {
                running = 0;
                break;
            }
        }
    }
    if (running) {
        for (i = 0; i < list->ndisplays; i++) {
            buffers[i] = calloc(1, list->displays[i].nlayers * sizeof(int));
            if (buffers[i] == NULL) {
                running = 0;
                break;
            }
        }
    }
    while (running) {
        pthread_mutex_lock(&updateMutex);
        while (updateState == UPDATE_IDLE) {
            pthread_cond_signal(&updateCondition);
            pthread_cond_wait(&updateCondition, &updateMutex);
        }
        if (updateState == UPDATE_TERMINATED) {
            running = 0;
        } else if (updateState == UPDATE_REQUESTED) {
            pendingUpdates = 1;
            updateState = UPDATE_IDLE;
            syncMarkDone();
            for (i = 0; i < list->ndisplays; i++) {
                counts[i] = 0;
                if (displays[i].attached == 1) {
                    for (j = 0; j < list->displays[i].nlayers; j++) {
                        LayerUpdate *update;
                        unsigned k;

                        index = displays[i].order[j];

                        for (k = 0; k < 3; k++) {
                            int buffer;

                            if (k == 0)
                                buffer = displays[i].layers[index].current;
                            else if (k == 1)
                                buffer = (displays[i].layers[index].current + 2) % 3;
                            else
                                buffer = (displays[i].layers[index].current + 1) % 3;
                            update = &updateList.displays[i].layers[index * 3 + buffer];
                            buffers[i][index] = buffer;
                            if (update->pending && displays[i].layers[index].states[buffer] == BUFFER_READY)
                                break;
                        }
                        if (update->pending == 1) {
                            gf_layer_t *handle = &list->displays[i].handles[index];

                            if (update->setSurface) {
                                if (update->surface != NULL)
                                    gf_layer_set_surfaces(*handle, &update->surface, 1);
                                else
                                    hb_error("runUpdate: Surface is NULL on layer %d on display %d", index, i);
                            }
                            if (update->setChroma) {
                                gf_chroma_t chroma;

                                chroma.mode = update->chroma.mode;
                                chroma.color0 = update->chroma.color0;
                                chroma.color1 = update->chroma.color1;
                                gf_layer_set_chroma(*handle, &chroma);
                            }
                            if (update->setAlpha) {
                                if (chip == CHIP_ATLAS && update->alpha.mode == 0) {
                                    update->alpha.mode = 0x40102;
                                    update->alpha.m1 = 255;
                                }
                                if (chip != CHIP_ATLAS || (chip == CHIP_ATLAS && index != 0))
                                    gf_layer_set_blending(*handle, &update->alpha);
                            }
                            if (update->setDestination)
                                gf_layer_set_dst_viewport(*handle, update->dx1, update->dy1, update->dx2, update->dy2);
                            if (update->setSource)
                                gf_layer_set_src_viewport(*handle, update->sx1, update->sy1, update->sx2, update->sy2);
                            if (update->setEnabled) {
                                if (update->enabled)
                                    gf_layer_enable(*handle);
                                else if (chip != CHIP_ATLAS || (chip == CHIP_ATLAS && index != 0))
                                    gf_layer_disable(*handle);
                            }
                            if (update->setVideo) {
                                if (update->videoLayer) {
                                    if (list->displays[i].capture == NULL) {
                                        if (gf_vcap_attach(&list->displays[i].capture, device, i, 0) != GF_ERR_OK) {
                                            hb_error("runUpdate: gf_vcap_attach() failed");
                                            list->displays[i].capture = NULL;
                                        }
                                        if (list->displays[i].capture != NULL)
                                            gf_vcap_bind_to_layer(list->displays[i].capture, *handle);
                                    }
                                    if (list->displays[i].capture != NULL) {
                                        gf_vcap_enable(list->displays[i].capture);
                                        gf_vcap_set_output_dimensions(list->displays[i].capture, update->videoWidth,
                                                                      update->videoHeight);
                                    }
                                } else if (list->displays[i].capture != NULL) {
                                    gf_vcap_disable(list->displays[i].capture);
                                }
                            }
                            handles[i][counts[i]] = *handle;
                            counts[i]++;
                            update->pending = 0;
                            update->updated = 1;
                        }
                    }
                }
            }
        }
        pthread_mutex_unlock(&updateMutex);
        if (!running)
            break;
        for (i = 0; i < list->ndisplays; i++) {
            if (counts[i] == 0)
                continue;
            gf_layer_update_multi(handles[i], counts[i], 0);
            if (updateList.displays[i].reorder) {
                Display *display = getDisplay(i);

                if (display != NULL)
                    gf_display_set_layer_order(display->display, display->order, 1);
                updateList.displays[i].reorder = 0;
            }
            if (list->displays[i].capture != NULL) {
                if (gf_vcap_update(list->displays[i].capture, 1) != GF_ERR_OK)
                    hb_error("runUpdate: gf_vcap_update() failed");
            }
            TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 273, "Update multi");
            if (updateCallback != NULL)
                updateCallback(i);
            pthread_mutex_lock(&updateMutex);
            for (j = 0; j < list->displays[i].nlayers; j++) {
                int buffer;
                LayerUpdate *update;

                index = displays[i].order[j];
                buffer = buffers[i][index];
                update = &updateList.displays[i].layers[index * 3 + buffer];

                if (update->updated == 1) {
                    Displayable *single = NULL;

                    if (displays[i].layers[index].states[buffer] == BUFFER_READY)
                        displays[i].layers[index].states[buffer] = BUFFER_SHOWN;
                    update->updated = 0;
                    buffer = (buffers[i][index] + 2) % 3;
                    update = &updateList.displays[i].layers[index * 3 + buffer];
                    update->pending = 0;
                    update->updated = 0;
                    if (displays[i].layers[index].states[buffer] == BUFFER_READY ||
                        displays[i].layers[index].states[buffer] == BUFFER_SHOWN)
                        displays[i].layers[index].states[buffer] = BUFFER_FREE;
                    buffer = (buffers[i][index] + 1) % 3;
                    if (displays[i].layers[index].states[buffer] == BUFFER_QUEUED) {
                        if (displays[i].layers[index].displayableCount == 1)
                            single = displays[i].layers[index].displayables->data;
                        if (isNextBufferFree(&displays[i].layers[index], buffer)) {
                            displays[i].layers[index].states[buffer] = BUFFER_READY;
                            update = &updateList.displays[i].layers[index * 3 + buffer];
                            update->pending = 1;
                            update->updated = 0;
                            displays[i].layers[index].current = (displays[i].layers[index].current + 1) % 3;
                            if (single != NULL && displays[i].layers[index].displayableCount == 1 &&
                                displays[i].layers[index].video == 0) {
                                ListNode *node;
                                int found = 0;

                                for (node = single->layers; node != NULL; node = node->next) {
                                    Layer *layer = node->data;

                                    if (layer->displayableCount == 1) {
                                        if (layer->display->index == i)
                                            found = 1;
                                        break;
                                    }
                                }
                                if (found) {
                                    single->current = !single->current;
                                    if (single->current == 0) {
                                        single->surface1 =
                                            LAYER_SURFACE(&displays[i].layers[index], displays[i].layers[index].current);
                                        single->alphaSurface1 = LAYER_ALPHA_SURFACE(
                                            &displays[i].layers[index], displays[i].layers[index].current);
                                        single->surface0 =
                                            LAYER_SURFACE(&displays[i].layers[index],
                                                          (displays[i].layers[index].current + 2) % 3);
                                        single->alphaSurface0 =
                                            LAYER_ALPHA_SURFACE(&displays[i].layers[index],
                                                                (displays[i].layers[index].current + 2) % 3);
                                        single->currentBuffer = 1;
                                    } else {
                                        single->surface0 =
                                            LAYER_SURFACE(&displays[i].layers[index], displays[i].layers[index].current);
                                        single->alphaSurface0 = LAYER_ALPHA_SURFACE(
                                            &displays[i].layers[index], displays[i].layers[index].current);
                                        single->surface1 =
                                            LAYER_SURFACE(&displays[i].layers[index],
                                                          (displays[i].layers[index].current + 2) % 3);
                                        single->alphaSurface1 =
                                            LAYER_ALPHA_SURFACE(&displays[i].layers[index],
                                                                (displays[i].layers[index].current + 2) % 3);
                                        single->currentBuffer = 0;
                                    }
                                    swapUid(single, displays[i].layers[index].current);
                                }
                            }
                            updateState = UPDATE_REQUESTED;
                        }
                    }
                }
            }
            pthread_mutex_unlock(&updateMutex);
        }
        pthread_mutex_lock(&updateMutex);
        pendingUpdates = 0;
        syncReply();
        pthread_mutex_unlock(&updateMutex);
    }
    if (counts != NULL)
        free(counts);
    if (handles != NULL) {
        for (i = 0; i < list->ndisplays; i++) {
            if (handles[i] != NULL)
                free(handles[i]);
        }
        free(handles);
    }
    if (buffers != NULL) {
        for (i = 0; i < list->ndisplays; i++) {
            if (buffers[i] != NULL)
                free(buffers[i]);
        }
        free(buffers);
    }
    for (i = 0; i < list->ndisplays; i++) {
        if (list->displays[i].capture != NULL)
            gf_vcap_detach(list->displays[i].capture);
        for (index = 0; index < list->displays[i].nlayers; index++)
            gf_layer_detach(list->displays[i].handles[index]);
        free(list->displays[i].handles);
    }
    free(list->displays);
    free(list);
    return NULL;
}
