#include "scp.h"

typedef struct EvtMgr {
    void *list;
    void *disp;
} EvtMgr;

typedef struct EvtItem {
    void *name;
    void *list;
} EvtItem;

int CDispatcher_SendError2Router(void *d, const char *text);
int StarRec_LL_isEmpty(void *ll, int *empty);
int StarRec_LL_deInit(void **ll);
int StarRec_LL_remove(void *ll, void *item);
int sEventMgr_ChkRemoveEvtFromList(EvtMgr *m, EvtItem *item) __asm__("FUN_00036b4c");

int sEventMgr_ChkRemoveEvtFromList(EvtMgr *m, EvtItem *item)
{
    int ret = 0;
    int empty = ret;

    if (m == NULL) {
        ret = 2;
    } else if (item == NULL) {
        ret = 2;
        CDispatcher_SendError2Router(m->disp, "sEventMgr_ChkRemoveEvtFromList(), invalid parameter \"pEvtItem\".");
    } else if (StarRec_LL_isEmpty(item->list, &empty) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->disp,
                                     "sEventMgr_ChkRemoveEvtFromList(), function call StarRec_LL_isEmpty() failed.");
    } else if (empty == 1) {
        if (StarRec_LL_deInit(&item->list) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->disp,
                                         "sEventMgr_ChkRemoveEvtFromList(), function call StarRec_LL_deInit() failed.");
        } else if (StarRec_LL_remove(m->list, item) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->disp,
                                         "sEventMgr_ChkRemoveEvtFromList(), function call StarRec_LL_remove() failed.");
        }
        internStarRec_PAL_free(item->name);
        item->name = NULL;
        internStarRec_PAL_free(item);
    }
    return ret;
}
