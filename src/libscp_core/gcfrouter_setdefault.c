#include "scp.h"

int sGCFRouter_FindChannel(GCFRouterData *r, void *channel, GCFRouterNode **found) __asm__("sGCFRouter_FindChannelPub");

int GCFRouter_SetDefaultChannel(GCFRouterIf *router, void *channel)
{
    int ret = 0;
    GCFRouterNode *node = NULL;
    register GCFRouterData *r __asm__ ("r9");

    if (router == NULL) {
        ret = 1;
    } else if (channel == NULL) {
        ret = 1;
    } else if ((r = router->data) == NULL) {
        ret = 2;
    } else {
        ret = 12;
        if (StarRec_PAL_SemaWait(r->sema) == 0) {
            if ((ret = sGCFRouter_FindChannel(r, channel, &node)) == 0) {
                r->defChannel = node;
            }
            if (StarRec_PAL_SemaSignal(r->sema) != 0) {
                ret = 12;
            }
        }
    }
    return ret;
}
