#include "scp.h"

typedef struct EvItem {
    const char *name;
} EvItem;

typedef struct EvMgr {
    void *list;
    void *disp;
} EvMgr;

int CDispatcher_SendError2Router(void *d, const char *text);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_LL_getFirst(void *ll, void **item);
int StarRec_LL_getNext(void *ll, void **item);

int sEventMgr_GetEvtItem(EvMgr *m, const char *name, EvItem **pp) __asm__("FUN_000361d8");

int sEventMgr_GetEvtItem(EvMgr *m, const char *name, EvItem **pp)
{
    int ret = 0;
    EvItem *cur = NULL;
    int rc;

    if (m == NULL) {
        ret = 2;
    } else if (name == NULL) {
        ret = 2;
        CDispatcher_SendError2Router(m->disp, "sEventMgr_GetEvtItem(), invalid parameter \"pEventName\".");
    } else if (pp == NULL) {
        ret = 2;
        CDispatcher_SendError2Router(m->disp, "sEventMgr_GetEvtItem(), invalid parameter \"ppEvtItem\".");
    } else {
        *pp = NULL;
        rc = StarRec_LL_getFirst(m->list, (void **)&cur);
        if ((rc != 0) & (rc != 3)) {
            ret = 1;
            cur = NULL;
            CDispatcher_SendError2Router(m->disp, "sEventMgr_GetEvtItem(), function call StarRec_LL_getFirst() failed.");
        } else {
            while (cur != NULL) {
                if (StarRec_PAL_strcmp(name, cur->name) == 0) {
                    *pp = cur;
                    cur = NULL;
                } else {
                    cur = NULL;
                    rc = StarRec_LL_getNext(m->list, (void **)&cur);
                    if ((rc != 0) & (rc != 3)) {
                        ret = 1;
                        cur = NULL;
                        CDispatcher_SendError2Router(m->disp, "sEventMgr_GetEvtItem(), function call StarRec_LL_getNext() failed.");
                    }
                }
            }
        }
    }
    return ret;
}
