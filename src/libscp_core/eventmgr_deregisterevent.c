#include "scp.h"

typedef struct EvtMgr {
    void *list;
    void *disp;
} EvtMgr;

typedef struct EvtItem {
    const char *name;
    void *list;
} EvtItem;

int CDispatcher_SendError2Router(void *d, const char *text);
int StarRec_LL_getFirst(void *ll, EvtItem **item);
int StarRec_LL_getNext(void *ll, EvtItem **item);
int sEventMgr_RemoveDest(EvtMgr *m, void *list, const char *dest) __asm__("FUN_00036a08");
int sEventMgr_ChkRemoveEvtFromList(EvtMgr *m, EvtItem *item) __asm__("FUN_00036b4c");
int EventMgr_DeRegisterEvent(EvtMgr *m, const char *name, const char *dest);

int EventMgr_DeRegisterEvent(EvtMgr *m, const char *name, const char *dest)
{
    int ret = 0;
    EvtItem *cur = NULL;
    int rc;

    if (m == NULL) {
        ret = 2;
    } else if (name == NULL) {
        ret = 2;
        CDispatcher_SendError2Router(m->disp, "EventMgr_DeRegisterEvent(), invalid parameter \"pEventName\".");
    } else if (dest == NULL) {
        ret = 2;
        CDispatcher_SendError2Router(m->disp, "EventMgr_DeRegisterEvent(), invalid parameter \"pEventDestination\".");
    } else {
        rc = StarRec_LL_getFirst(m->list, &cur);
        if (rc == 3) {
            cur = NULL;
        } else if (rc != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->disp,
                                         "EventMgr_DeRegisterEvent(), function call StarRec_LL_getFirst() failed.");
        } else {
            while (cur != NULL) {
                if (StarRec_PAL_strcmp(name, cur->name) == 0) {
                    ret = sEventMgr_RemoveDest(m, cur->list, dest);
                    if (ret == 0) {
                        ret = sEventMgr_ChkRemoveEvtFromList(m, cur);
                    }
                    cur = NULL;
                } else {
                    rc = StarRec_LL_getNext(m->list, &cur);
                    if (rc == 3) {
                        cur = NULL;
                        ret = 0;
                    } else if (rc != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(
                            m->disp, "EventMgr_DeRegisterEvent(), function call StarRec_LL_getFirst(1) failed.");
                    }
                }
            }
        }
    }
    return ret;
}
