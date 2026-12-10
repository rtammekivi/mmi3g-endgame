#include "scp.h"

int sGCFRouter_AddChannel(GCFRouterData *r, void *channel, GCFRouterNode **node) __asm__("sGCFRouter_AddChannelPub");
int sGCFRouter_RemoveChannel(GCFRouterData *r, void *channel) __asm__("sGCFRouter_RemoveChannelPub");
int sGCFRouter_FindChannel(GCFRouterData *r, void *channel, GCFRouterNode **found) __asm__("sGCFRouter_FindChannelPub");
int sGCFRouter_CheckIf(void **fn) __asm__("sGCFRouter_CheckIfPub");

int GCFRouter_AddDefaultChannel(GCFRouterIf *router, void **channel)
{
    int ret = 0;
    GCFRouterNode *node = NULL;
    GCFRouterData *r;
    int rc;

    if (router == NULL) {
        ret = 1;
    } else if (channel == NULL) {
        ret = 1;
    } else if ((ret = sGCFRouter_CheckIf(channel)) != 0) {
    } else if ((r = router->data) == NULL) {
        ret = 2;
    } else {
        ret = 12;
        if (StarRec_PAL_SemaWait(r->sema) == 0) {
            ret = sGCFRouter_FindChannel(r, channel, &node);
            switch (ret) {
            case 7:
                ret = 0;
                break;
            case 0:
                ret = 8;
                break;
            }
            if (ret == 0) {
                if (sGCFRouter_AddChannel(r, channel, &node) != 0) {
                    ret = 12;
                } else if (((int (*)(void *, void *))channel[0])(channel, router) != 0) {
                    ret = 9;
                } else {
                    r->defChannel = node;
                }
            }
            if (StarRec_PAL_SemaSignal(r->sema) != 0) {
                ret = 12;
            }
            if (ret == 0 && ((int (*)(void *))channel[1])(channel) != 0) {
                ret = 10;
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
