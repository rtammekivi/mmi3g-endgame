#include "scp.h"

int GCFParse_Parse(void *parser, const char *text, void **result);
int GCFParse_FreeGCFStruct(void *parser, void *msg);
int MsgQueue_TrySendMsg(MsgQueue *q, void *msg, int prio);
int sRouter_QueueMsg(GCFRouterIf *router, void *src, char *text, int prio) __asm__("FUN_0000b170");

int sRouter_QueueMsg(GCFRouterIf *router, void *src, char *text, int prio)
{
    int ret = 0;
    void *gcf = NULL;
    GCFRouterData *d;
    int rc;
    void **hdr;

    if (router == NULL) {
        ret = 1;
    } else if (src == NULL) {
        ret = 1;
    } else if (text == NULL) {
        ret = 2;
    } else if ((d = router->data) == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(d->listMutex) != 0) {
        ret = 12;
    } else {
        if (GCFParse_Parse(d->parser, text, &gcf) != 0) {
            ret = 12;
        } else if (GCFParse_FreeGCFStruct(d->parser, gcf) != 0) {
            ret = 12;
        }
        if (ret == 0) {
            hdr = (void **)(text - 8);
            *hdr = src;
            rc = MsgQueue_TrySendMsg(d->queue, hdr, prio);
            if (rc != 0) {
                if (rc == 4) {
                    ret = 6;
                } else {
                    ret = 12;
                }
            }
        }
        if (StarRec_PAL_MutexSignal(d->listMutex) != 0) {
            ret = 12;
        }
    }
    return ret;
}
