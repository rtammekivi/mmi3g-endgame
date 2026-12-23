#include "scp.h"

typedef struct CDispatcher {
    void *chan;
    int a4;
    int *cfg;
    int a12;
    int a16;
    int a20;
    int instId;
} CDispatcher;

int CDChannel_GetRouterHandle(void *chan, void **handle);
int CDChannel_RequestRouterMsgBuffer(void *chan, int size, void **buf);
int CDChannel_ReleaseRouterMsgBuffer(void *chan, void *buf);
int CDChannel_SendRouterMsgBuffer(void *chan, void *buf);

__attribute__((visibility("hidden"))) int sCDispatcher_GetRouterHandle(void **d, void **handle)
{
    int ret = 0;

    if (d == NULL || handle == NULL) {
        ret = 2;
    } else if (*handle != NULL) {
        ret = 2;
    } else if (CDChannel_GetRouterHandle(*d, handle) != 0) {
        ret = 4;
    }
    return ret;
}

int CDispatcher_RequestRouterMsgBuffer(void **d, int size, void **buf)
{
    int ret = 0;

    if (d == NULL) {
        ret = 2;
    } else if (CDChannel_RequestRouterMsgBuffer(*d, size, buf) != 0) {
        ret = 4;
    }
    return ret;
}

int CDispatcher_ReleaseRouterMsgBuffer(void **d, void *buf)
{
    int ret = 0;

    if (d == NULL) {
        ret = 2;
    } else if (CDChannel_ReleaseRouterMsgBuffer(*d, buf) != 0) {
        ret = 4;
    }
    return ret;
}

int CDispatcher_SendRouterMsgBuffer(void **d, void *buf)
{
    int ret = 0;

    if (d == NULL) {
        ret = 2;
    } else if (CDChannel_SendRouterMsgBuffer(*d, buf) != 0) {
        ret = 4;
    }
    return ret;
}

int CDispatcher_GetConfigFile(CDispatcher *d, int **cfg)
{
    int ret = 0;
    int *c;

    if (d == NULL) {
        ret = 2;
    } else {
        c = d->cfg;
        if (c == NULL || cfg == NULL) {
            ret = 2;
        } else {
            *cfg = (int *)*c;
        }
    }
    return ret;
}

int CDispatcher_GetInstId(CDispatcher *d, int *id)
{
    int ret = 0;

    if (d == NULL || id == NULL) {
        ret = 2;
    } else {
        *id = d->instId;
        if (d->instId == 0) {
            ret = 4;
        }
    }
    return ret;
}
