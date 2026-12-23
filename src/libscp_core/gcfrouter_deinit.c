#include "scp.h"

typedef struct GCFChannelIf {
    void *fn[3];
    int (*stop)(struct GCFChannelIf *channel);
} GCFChannelIf;

int MsgQueue_SendMsg(MsgQueue *queue, void *msg, int timeout);
void sGCFRouter_Free(GCFRouterIf **router) __asm__("sGCFRouter_FreePub");

int GCFRouter_DeInit(GCFRouterIf **router)
{
    int ret = 0;
    GCFRouterNode *cur = NULL;
    int status = 0;
    GCFRouterData *r;
    GCFChannelIf *channel;

    if (router == NULL || *router == NULL || (r = (*router)->data) == NULL) {
        ret = 2;
    } else if (StarRec_PAL_SemaWait(r->sema) != 0) {
        ret = 12;
    } else {
        cur = r->channels;
        while (cur != NULL && ret == 0) {
            if (cur != r->defChannel) {
                if (cur->channel != NULL && ((GCFChannelIf *)cur->channel)->stop != NULL) {
                    cur->b = 1;
                    if (StarRec_PAL_SemaSignal(r->sema) != 0) {
                        ret = 12;
                    } else {
                        channel = cur->channel;
                        channel->stop(channel);
                        if (StarRec_PAL_SemaWait(r->sema) != 0) {
                            ret = 12;
                        }
                    }
                }
            }
            if (ret == 0) {
                cur = cur->next;
            }
        }
        if (ret == 0 && r->defChannel != NULL && r->defChannel->channel != NULL &&
            ((GCFChannelIf *)r->defChannel->channel)->stop != NULL) {
            r->defChannel->b = 1;
            if (StarRec_PAL_SemaSignal(r->sema) != 0) {
                ret = 12;
            } else {
                channel = r->defChannel->channel;
                channel->stop(channel);
                if (StarRec_PAL_SemaWait(r->sema) != 0) {
                    ret = 12;
                }
            }
        }
        if (StarRec_PAL_SemaSignal(r->sema) != 0) {
            ret = 12;
        }
        if (ret == 0) {
            if (MsgQueue_SendMsg(r->queue, NULL, 0x7fffffff) != 0) {
                ret = 12;
            } else if (StarRec_PAL_ThreadWait(r->thread, (int)&status) != 0) {
                ret = 12;
            } else if (StarRec_PAL_SemaWait(r->sema) != 0) {
                ret = 12;
            } else {
                r->defChannel = NULL;
                while (r->channels != NULL && ret == 0) {
                    cur = r->channels;
                    r->channels = cur->next;
                    if (StarRec_PAL_MutexWait(r->listMutex) != 0) {
                        ret = 12;
                    } else {
                        MemMgr_Free__(r->mem, &cur);
                        if (StarRec_PAL_MutexSignal(r->listMutex) != 0) {
                            ret = 12;
                        }
                    }
                }
                if (StarRec_PAL_SemaSignal(r->sema) != 0) {
                    ret = 12;
                }
                if (ret == 0) {
                    sGCFRouter_Free(router);
                }
            }
        }
    }
    return ret;
}
