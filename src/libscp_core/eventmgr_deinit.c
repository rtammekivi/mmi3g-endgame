#include "scp.h"

typedef struct EvItemDe {
    void *name;
    void *list;
} EvItemDe;

typedef struct EvMgrDe {
    void *list;
    void *disp;
} EvMgrDe;

int CDispatcher_SendError2Router(void *d, const char *text);
int StarRec_LL_deInit(void **ll);
int StarRec_LL_getFirst(void *ll, void **item);
int StarRec_LL_getNext(void *ll, void **item);

int EventMgr_DeInit(EvMgrDe **pp)
{
    int ret = 0;
    EvItemDe *item = NULL;
    void *sub = NULL;
    EvMgrDe *m;
    int rc;

    if (pp == NULL || *pp == NULL) {
        ret = 2;
    } else {
        m = *pp;
        if (m->list != NULL) {
            rc = StarRec_LL_getFirst(m->list, (void **)&item);
            if (rc != 0 && rc != 3) {
                CDispatcher_SendError2Router(m->disp, "EventMgr_DeInit(), function call StarRec_LL_getFirst(1) failed.");
                ret = 1;
            } else {
                while (item != NULL) {
                    rc = StarRec_LL_getFirst(item->list, &sub);
                    if (rc != 0 && rc != 3) {
                        CDispatcher_SendError2Router(m->disp, "EventMgr_DeInit(), function call StarRec_LL_getFirst(2) failed.");
                        ret = 1;
                    } else {
                        while (sub != NULL) {
                            internStarRec_PAL_free(sub);
                            sub = NULL;
                            rc = StarRec_LL_getNext(item->list, &sub);
                            if (rc != 0 && rc != 3) {
                                sub = NULL;
                                ret = 1;
                                CDispatcher_SendError2Router(m->disp, "EventMgr_DeInit(), function call StarRec_LL_getNext(1) failed.");
                            }
                        }
                    }
                    if (StarRec_LL_deInit(&item->list) != 0) {
                        CDispatcher_SendError2Router(m->disp, "EventMgr_DeInit(), function call StarRec_LL_deInit(1) failed.");
                        ret = 1;
                    }
                    internStarRec_PAL_free(item->name);
                    internStarRec_PAL_free(item);
                    item = NULL;
                    rc = StarRec_LL_getNext(m->list, (void **)&item);
                    if (rc != 0 && rc != 3) {
                        item = NULL;
                        ret = 1;
                        CDispatcher_SendError2Router(m->disp, "EventMgr_DeInit(), function call StarRec_LL_getNext(2) failed.");
                    }
                }
            }
            if (StarRec_LL_deInit(&m->list) != 0) {
                CDispatcher_SendError2Router(m->disp, "EventMgr_DeInit(), function call StarRec_LL_deInit(2) failed.");
                ret = 1;
            }
        }
        internStarRec_PAL_free(m);
        m = NULL;
        *pp = m;
    }
    return ret;
}
