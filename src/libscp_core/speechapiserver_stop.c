#include "scp.h"

typedef struct SpeechChannel {
    int a0;
    struct SpeechChannel *next;
    void *item;
} SpeechChannel;

typedef struct SpeechStopIf {
    int a0;
    int (*stop)(struct SpeechStopIf *self);
} SpeechStopIf;

typedef struct SpeechApiServerData {
    int a0;
    int running;
    SpeechChannel *channels;
    int a12[2];
    StarRec_PAL_Sema semaA;
    void *router;
    SpeechStopIf *stopIf;
    int a32[2];
    int a40;
    StarRec_PAL_Sema semaB;
} SpeechApiServerData;

typedef struct SpeechApiServer {
    int a0[4];
    SpeechApiServerData *data;
} SpeechApiServer;

int GCFRouter_RemoveChannel(void *router, void *channel);
void sSpeechApiServer_FreeChannel(void *item) __asm__("FUN_00038fec");

int SpeechApiServer_Stop(SpeechApiServer *server)
{
    int ret = 0;
    SpeechApiServerData *d;
    SpeechChannel *next;

    if (server == NULL) {
        ret = 2;
    } else if ((d = server->data) == NULL) {
        ret = 2;
    } else if (d->semaB == NULL) {
        ret = 2;
    } else if (d->semaA == NULL) {
        ret = 2;
    } else {
        d->running = ret;
        d->a40 = ret;
        if (d->stopIf->stop(d->stopIf) != 0) {
            ret = 2;
        }
        if (StarRec_PAL_SemaSignal(d->semaA) != 0) {
            ret = 2;
        }
        if (StarRec_PAL_SemaSignal(d->semaB) != 0) {
            ret = 2;
        }
        while (d->channels != NULL) {
            next = d->channels->next;
            GCFRouter_RemoveChannel(d->router, d->channels->item);
            sSpeechApiServer_FreeChannel(&d->channels->item);
            internStarRec_PAL_free(d->channels);
            d->channels = next;
        }
    }
    return ret;
}
