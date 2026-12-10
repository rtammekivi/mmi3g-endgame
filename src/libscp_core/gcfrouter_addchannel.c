#include "scp.h"

int sGCFRouter_AddChannel(GCFRouterData *r, void *channel, GCFRouterNode **node) __asm__("sGCFRouter_AddChannelPub");
int sGCFRouter_RemoveChannel(GCFRouterData *r, void *channel) __asm__("sGCFRouter_RemoveChannelPub");
int sGCFRouter_FindChannel(GCFRouterData *r, void *channel, GCFRouterNode **found) __asm__("sGCFRouter_FindChannelPub");
int sGCFRouter_CheckIf(void **fn) __asm__("sGCFRouter_CheckIfPub");
int sGCFRouter_ReadLock(GCFRouterData *r);
int sGCFRouter_ReadUnlock(GCFRouterData *r);
int sNotify_One(void *o, void *node, char *msg) __asm__("FUN_00009310");
int sRouter_AllocBuf(void *o, int size, char **out) __asm__("FUN_000093c0");
int sMemMgr_Release(void *o, char *data) __asm__("FUN_00009288");
extern const char *modeStandard __asm__("d_00059ba4") __attribute__((visibility("hidden")));
extern const char *modeDebug __asm__("d_00059ba8") __attribute__((visibility("hidden")));

int GCFRouter_AddChannel(GCFRouterIf *router, void **channel)
{
    int ret = 0;
    GCFRouterNode *node = NULL;
    char *buf = NULL;
    GCFRouterData *r;
    const char *text = NULL;

    if (router == NULL) {
        ret = 1;
    } else if (channel == NULL) {
        ret = 1;
    } else if ((ret = sGCFRouter_CheckIf(channel)) != 0) {
    } else if ((r = router->data) == NULL) {
        ret = 2;
    } else if (StarRec_PAL_SemaWait(r->sema) != 0) {
        ret = 12;
    } else {
        if (sGCFRouter_FindChannel(r, channel, &node) != 7) {
            ret = 8;
        } else if (sGCFRouter_AddChannel(r, channel, &node) != 0) {
            ret = 12;
        } else if (((int (*)(void *, void *))channel[0])(channel, router) != 0) {
            ret = 9;
        }
        if (StarRec_PAL_SemaSignal(r->sema) != 0) {
            ret = 12;
        }
        if (ret == 0) {
            if (((int (*)(void *))channel[1])(channel) != 0) {
                ret = 10;
            } else if (StarRec_PAL_SemaWait(r->sema) != 0) {
                ret = 12;
            } else {
                switch (r->modeOut) {
                default:
                    ret = 12;
                    break;
                case 0:
                    text = modeStandard;
                    break;
                case 1:
                    text = modeDebug;
                    break;
                }
                if (ret == 0) {
                    if (sRouter_AllocBuf(router, StarRec_PAL_strlen(text), &buf) != 0) {
                        ret = 12;
                    } else {
                        StarRec_PAL_strcpy(buf, text);
                    }
                }
                if (StarRec_PAL_SemaSignal(r->sema) != 0) {
                    ret = 12;
                }
                if (ret == 0) {
                    ret = 12;
                    if (sGCFRouter_ReadLock(r) == 0) {
                        ret = sNotify_One(router, node, buf);
                        if (sGCFRouter_ReadUnlock(r) != 0) {
                            ret = 12;
                        }
                    }
                }
                if (buf != NULL) {
                    if (sMemMgr_Release(router, buf) != 0) {
                        ret = 12;
                    }
                }
            }
            if (ret != 0 && ret != 8) {
                StarRec_PAL_SemaWait(r->sema);
                sGCFRouter_RemoveChannel(r, channel);
                StarRec_PAL_SemaSignal(r->sema);
            }
        }
    }
    return ret;
}
