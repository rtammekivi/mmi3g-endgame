#include "cdchannel.h"

int CDChannel_GetRouterHandle(CDChannel *chan, void **handle)
{
    int ret = 0;
    CDRouter *d;

    if (chan == NULL || ((d = chan->d), d == NULL || handle == NULL) || *handle != NULL) {
        ret = 2;
    } else if (d->rif == NULL) {
        ret = 4;
    } else {
        *handle = d->rif;
    }
    return ret;
}

int CDChannel_RequestRouterMsgBuffer(CDChannel *chan, int size, void **buf)
{
    int ret = 0;
    CDRouter *d;

    if (chan == NULL) {
        ret = 2;
    } else if ((d = chan->d) == NULL) {
        ret = 2;
    } else if (size <= 0) {
        ret = 2;
    } else if (buf == NULL) {
        ret = 2;
    } else if (*buf != NULL) {
        ret = 2;
    } else if (d->rif->requestBuf(d->rif, size, buf) != 0) {
        ret = 4;
    }
    return ret;
}

int CDChannel_ReleaseRouterMsgBuffer(CDChannel *chan, void **buf)
{
    int ret = 0;
    CDRouter *d;

    if (chan == NULL) {
        ret = 2;
    } else if ((d = chan->d) == NULL) {
        ret = 2;
    } else if (buf == NULL) {
        ret = 2;
    } else if (*buf == NULL) {
        ret = 2;
    } else if (d->rif->releaseBuf(d->rif, *buf) != 0) {
        ret = 4;
    } else {
        *buf = NULL;
    }
    return ret;
}

int CDChannel_SendRouterMsgBuffer(CDChannel *chan, void **buf, int size)
{
    int ret = 0;
    CDRouter *d;

    if (chan == NULL) {
        ret = 2;
    } else if ((d = chan->d) == NULL) {
        ret = 2;
    } else if (buf == NULL) {
        ret = 2;
    } else if (*buf == NULL) {
        ret = 2;
    } else if (d->rif->route(d->rif, chan, *buf, size) != 0) {
        ret = 4;
    } else {
        *buf = NULL;
    }
    return ret;
}
