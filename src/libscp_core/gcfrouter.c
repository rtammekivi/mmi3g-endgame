#include "scp.h"

void FUN_0001c834(void *table) __asm__("FUN_0000c834");

int sGCFRouter_ReadLock(GCFRouterData *r)
{
    int ret = 0;

    if (r == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(r->lockMutex) != 0) {
        ret = 12;
    } else {
        if (++r->readers == 1 && StarRec_PAL_SemaWait(r->sema) != 0)
            ret = 12;
        if (StarRec_PAL_MutexSignal(r->lockMutex) != 0)
            ret = 12;
    }
    return ret;
}

int sGCFRouter_ReadUnlock(GCFRouterData *r)
{
    int ret = 0;

    if (r == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(r->lockMutex) != 0) {
        ret = 12;
    } else {
        if (r->readers != 0 && --r->readers == 0 && StarRec_PAL_SemaSignal(r->sema) != 0)
            ret = 12;
        if (StarRec_PAL_MutexSignal(r->lockMutex) != 0)
            ret = 12;
    }
    return ret;
}

static int sGCFRouter_AddChannel(GCFRouterData *r, void *channel, GCFRouterNode **node)
{
    int ret = 0;

    if (r == NULL) {
        ret = 2;
    } else if (channel == NULL) {
        ret = 2;
    } else if (node == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(r->listMutex) != 0) {
        ret = 12;
    } else {
        if ((*node = MemMgr_Calloc(r->mem, 16, 0)) == NULL) {
            ret = 5;
        } else {
            (*node)->channel = channel;
            (*node)->next = r->channels;
            r->channels = *node;
        }
        if (StarRec_PAL_MutexSignal(r->listMutex) != 0)
            ret = 12;
    }
    return ret;
}

int sGCFRouter_AddChannelPub(GCFRouterData *r, void *channel, GCFRouterNode **node)
    __attribute__((alias("sGCFRouter_AddChannel")));

static int sGCFRouter_RemoveChannel(GCFRouterData *r, void *channel)
{
    int ret = 7;
    GCFRouterNode *prev, *node = NULL;

    if (r == NULL) {
        ret = 2;
    } else if (channel == NULL) {
        ret = 2;
    } else {
        node = r->channels;
        prev = node;
        while (node != NULL && ret == 7) {
            if (channel == node->channel) {
                ret = 0;
                if (node == prev)
                    r->channels = node->next;
                else
                    prev->next = node->next;
                if (node == r->defChannel)
                    r->defChannel = NULL;
                if (StarRec_PAL_MutexWait(r->listMutex) != 0) {
                    ret = 12;
                } else {
                    MemMgr_Free__(r->mem, &node);
                    if (StarRec_PAL_MutexSignal(r->listMutex) != 0)
                        ret = 12;
                }
            } else {
                prev = node;
                node = node->next;
            }
        }
    }
    return ret;
}

int sGCFRouter_RemoveChannelPub(GCFRouterData *r, void *channel) __attribute__((alias("sGCFRouter_RemoveChannel")));

static int sGCFRouter_FindChannel(GCFRouterData *r, void *channel, GCFRouterNode **found)
{
    int ret = 7;
    GCFRouterNode *node;

    if (r == NULL) {
        ret = 2;
    } else if (channel == NULL) {
        ret = 2;
    } else if (found == NULL) {
        ret = 2;
    } else {
        node = r->channels;
        while (node != NULL && ret != 0) {
            if (node->channel == channel) {
                *found = node;
                ret = 0;
            } else {
                node = node->next;
            }
        }
    }
    return ret;
}

int sGCFRouter_FindChannelPub(GCFRouterData *r, void *channel, GCFRouterNode **found)
    __attribute__((alias("sGCFRouter_FindChannel")));

static int sGCFRouter_CheckIf(void **fn)
{
    int ret = 0;

    if (fn == NULL)
        ret = 2;
    else if (fn[0] == NULL)
        ret = 9;
    else if (fn[1] == NULL)
        ret = 10;
    else if (fn[2] == NULL)
        ret = 13;
    else if (fn[3] == NULL)
        ret = 11;
    return ret;
}

int sGCFRouter_CheckIfPub(void **fn) __attribute__((alias("sGCFRouter_CheckIf")));

static void sGCFRouter_Free(GCFRouterIf **router)
{
    GCFRouterData *r = NULL;
    char *msg = NULL;

    if (router != NULL && *router != NULL) {
        r = (*router)->data;
        if (r != NULL) {
            if (r->thread != NULL)
                StarRec_PAL_ThreadDeInit(&r->thread);
            if (r->queue != NULL)
                MsgQueue_DeInit(&r->queue);
            if (r->table != NULL)
                FUN_0001c834(&r->table);
            if (r->name != NULL)
                MemMgr_Free__(r->mem, &r->name);
            if (r->errMsg != NULL) {
                msg = r->errMsg - 8;
                MemMgr_Free__(r->mem, &msg);
            }
            if (r->lockMutex != NULL)
                StarRec_PAL_MutexDeInit(&r->lockMutex);
            if (r->sema != NULL)
                StarRec_PAL_SemaDeInit(&r->sema);
            if (r->listMutex != NULL)
                StarRec_PAL_MutexDeInit(&r->listMutex);
            if (r->mem != NULL)
                MemMgr_Shutdown(r->mem);
            if (r->parser != NULL)
                GCFParse_DeInit(&r->parser);
            internStarRec_PAL_free(r);
        }
        internStarRec_PAL_free(*router);
        *router = NULL;
    }
}

void sGCFRouter_FreePub(GCFRouterIf **router) __attribute__((alias("sGCFRouter_Free")));
