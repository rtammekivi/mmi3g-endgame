#include "scp.h"

int sGCFRouter_ReadLock(GCFRouterData *r);
int sGCFRouter_ReadUnlock(GCFRouterData *r);

int GCFRouter_GetDefaultChannel(GCFRouterIf *router, void **channel)
{
    int ret = 0;
    GCFRouterData *r;

    if (router == NULL) {
        ret = 1;
    } else if (channel == NULL) {
        ret = 2;
    } else if ((r = router->data) == NULL) {
        ret = 2;
    } else if (sGCFRouter_ReadLock(r) != 0) {
        ret = 12;
    } else {
        if (r->defChannel != NULL) {
            *channel = r->defChannel->channel;
        } else {
            *channel = NULL;
        }
        if (sGCFRouter_ReadUnlock(r) != 0) {
            ret = 12;
        }
    }
    return ret;
}

int GCFRouter_SetRouterMode(GCFRouterIf *router, unsigned int mode)
{
    int ret = 0;
    GCFRouterData *r;

    if (router == NULL) {
        ret = 1;
    } else if (mode > 2) {
        ret = 2;
    } else if ((r = router->data) == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(r->listMutex) != 0) {
        ret = 12;
    } else {
        switch (mode) {
        case 2:
            r->modeIn = mode;
            break;
        case 0:
            r->modeIn = 0;
            r->modeOut = 0;
            break;
        case 1:
            r->modeIn = mode;
            r->modeOut = mode;
            break;
        }
        if (StarRec_PAL_MutexSignal(r->listMutex) != 0) {
            ret = 12;
        }
    }
    return ret;
}

int GCFRouter_GetRouterMode(GCFRouterIf *router, unsigned int *mode)
{
    int ret = 0;
    GCFRouterData *r;

    if (router == NULL) {
        ret = 1;
    } else if (mode == NULL) {
        ret = 2;
    } else if ((r = router->data) == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(r->listMutex) != 0) {
        ret = 12;
    } else {
        *mode = r->modeIn;
        if (StarRec_PAL_MutexSignal(r->listMutex) != 0) {
            ret = 12;
        }
    }
    return ret;
}

int GCFRouter_SetMonitorCallback(GCFRouterIf *router, void *cb, void *arg)
{
    int ret = 0;
    GCFRouterData *r;

    if (router == NULL) {
        ret = 1;
    } else if ((r = router->data) == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(r->listMutex) != 0) {
        ret = 12;
    } else {
        r->monitorCb = cb;
        r->monitorArg = arg;
        if (StarRec_PAL_MutexSignal(r->listMutex) != 0) {
            ret = 12;
        }
    }
    return ret;
}
