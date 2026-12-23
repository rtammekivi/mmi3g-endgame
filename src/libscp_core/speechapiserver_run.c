#include "scp.h"

typedef struct SasRunCfg {
    int a0;
    const char **names;
} SasRunCfg;

typedef struct SasRunData {
    int a0;
    int running;
    int a8[3];
    StarRec_PAL_Sema jobSema;
    int a24[2];
    SasRunCfg *cfg;
    int a36;
    int active;
    StarRec_PAL_Sema workSema;
} SasRunData;

typedef struct SasRunServer {
    int a0[4];
    SasRunData *data;
} SasRunServer;

int sStore_SendString(SasRunServer *s, const char *text) __asm__("FUN_00037788");
int SpeechApiServer_Run(SasRunServer *s);

static __inline__ int sSpeechApiServer_SendNames(SasRunServer *s)
{
    int i = 0;
    SasRunData *d = s->data;

    if (d == NULL) {
        return 5;
    }
    while (d->cfg->names[i] != NULL) {
        if (sStore_SendString(s, d->cfg->names[i]) != 0) {
            return 5;
        }
        i++;
    }
    return 0;
}

int SpeechApiServer_Run(SasRunServer *s)
{
    int ret = 0;
    SasRunData *d;

    if (s == NULL || (d = s->data) == NULL || d->jobSema == NULL || d->workSema == NULL) {
        ret = 2;
    } else {
        d->running = 1;
        d->active = 1;
        if (StarRec_PAL_SemaSignal(d->jobSema) != 0) {
            ret = 2;
        }
        if (StarRec_PAL_SemaSignal(d->workSema) != 0) {
            ret = 2;
        }
        if (sSpeechApiServer_SendNames(s) != 0) {
            ret = 2;
        }
    }
    return ret;
}
