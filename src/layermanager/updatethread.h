#ifndef UPDATETHREAD_H
#define UPDATETHREAD_H

#include "layermanager.h"

#define UPDATE_IDLE 1

typedef struct {
    int pending;
    int updated;
    int setSource;
    int sx1;
    int sy1;
    int sx2;
    int sy2;
    int setDestination;
    int dx1;
    int dy1;
    int dx2;
    int dy2;
    int setAlpha;
    gf_alpha_t alpha;
    int setSurface;
    gf_surface_t surface;
    int setChroma;
    gf_chroma_t chroma;
    int setEnabled;
    int enabled;
    int setVideo;
    int videoLayer;
    int videoWidth;
    int videoHeight;
} LayerUpdate;

typedef struct {
    unsigned nlayers;
    union {
        LayerUpdate *layers;
        gf_layer_t *handles;
    };
    gf_vcap_t capture;
    int reorder;
} DisplayUpdate;

typedef struct {
    unsigned ndisplays;
    DisplayUpdate *displays;
} UpdateList;

extern UpdateList updateList __asm__("d_080586a0");
extern pthread_t updateThread __asm__("d_080586a8");

void *runUpdateThread(void *arg) __asm__("FUN_0804cde8");

static inline void waitForUpdates(void)
{
    pthread_mutex_lock(&updateMutex);
    while (updateState != UPDATE_IDLE || pendingUpdates != 0)
        pthread_cond_wait(&updateCondition, &updateMutex);
    pthread_mutex_unlock(&updateMutex);
}

#endif
