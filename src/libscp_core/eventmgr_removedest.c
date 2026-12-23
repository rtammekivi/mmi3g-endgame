#include "scp.h"

typedef struct EvtMgr {
    void *list;
    void *disp;
} EvtMgr;

int CDispatcher_SendError2Router(void *d, const char *text);
int StarRec_LL_getFirst(void *ll, void *item);
int StarRec_LL_getNext(void *ll, void *item);
int StarRec_LL_remove(void *ll, void *item);
int sEventMgr_RemoveDest(EvtMgr *m, void *list, const char *dest) __asm__("FUN_00036a08");

int sEventMgr_RemoveDest(EvtMgr *m, void *list, const char *dest)
{
    int ret = 0;
    char *cur = NULL;
    int rc;

    if (m == NULL) {
        ret = 2;
    } else if (list == NULL) {
        ret = 2;
        CDispatcher_SendError2Router(m->disp, "sEventMgr_RemoveDest(), invalid parameter \"pEvtDestList\".");
    } else if (dest == NULL) {
        ret = 2;
        CDispatcher_SendError2Router(m->disp, "sEventMgr_RemoveDest(), invalid parameter \"pEventDest\".");
    } else {
        rc = StarRec_LL_getFirst(list, &cur);
        if (rc == 3) {
        } else if (rc != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->disp, "sEventMgr_RemoveDest(), function call StarRec_LL_getFirst() failed.");
        } else {
            while (cur != NULL) {
                if (StarRec_PAL_strcmp(cur, dest) != 0) {
                    cur = NULL;
                    rc = StarRec_LL_getNext(list, &cur);
                    if (rc == 3) {
                        ret = 0;
                        cur = NULL;
                    } else if (rc != 0) {
                        cur = NULL;
                        ret = 1;
                        CDispatcher_SendError2Router(m->disp,
                                                     "sEventMgr_RemoveDest(), function call StarRec_LL_getNext() failed.");
                    }
                } else if (StarRec_LL_remove(list, cur) != 0) {
                    cur = NULL;
                    ret = 1;
                    CDispatcher_SendError2Router(m->disp,
                                                 "sEventMgr_RemoveDest(), function call StarRec_LL_remove() failed.");
                } else {
                    internStarRec_PAL_free(cur);
                    cur = NULL;
                }
            }
        }
    }
    return ret;
}
