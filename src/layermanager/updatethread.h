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
    ChromaKey chroma;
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
extern void (*updateCallback)(int display) __asm__("d_08054400");
extern pthread_t updateThread __asm__("d_080586a8");

#define exchangeUids(displayable, a, b)                                     \
    do {                                                                    \
        int uid = (displayable)->uids[a];                                   \
                                                                            \
        (displayable)->uids[a] = (displayable)->uids[b];                    \
        (displayable)->uids[b] = uid;                                       \
    } while (0)

#define swapUid(displayable, buffer)                                        \
    do {                                                                    \
        if ((buffer) == 0 && (displayable)->currentBuffer == 0)             \
            exchangeUids(displayable, 0, 2);                                \
        else if ((buffer) == 0 && (displayable)->currentBuffer == 1)        \
            exchangeUids(displayable, 1, 2);                                \
        else if ((buffer) == 1 && (displayable)->currentBuffer == 0)        \
            exchangeUids(displayable, 0, 2);                                \
        else if ((buffer) == 1 && (displayable)->currentBuffer == 1)        \
            exchangeUids(displayable, 1, 2);                                \
        else if ((buffer) == 2 && (displayable)->currentBuffer == 0)        \
            exchangeUids(displayable, 0, 2);                                \
        else if ((buffer) == 2 && (displayable)->currentBuffer == 1)        \
            exchangeUids(displayable, 1, 2);                                \
    } while (0)

void *runUpdateThread(void *arg) __asm__("FUN_0804cde8");

static inline void waitForUpdates(void)
{
    pthread_mutex_lock(&updateMutex);
    while (updateState != UPDATE_IDLE || pendingUpdates != 0)
        pthread_cond_wait(&updateCondition, &updateMutex);
    pthread_mutex_unlock(&updateMutex);
}

#endif
