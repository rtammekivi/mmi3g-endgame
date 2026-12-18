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
int StarRec_LL_addLast(void *ll, void *item);
int sEventMgr_AppendNewDest(EvtMgr *m, EvtItem *item, const char *dest) __asm__("FUN_000362f4");

int sEventMgr_AppendNewDest(EvtMgr *m, EvtItem *item, const char *dest)
{
    int ret = 0;
    char *copy;

    if (m == NULL) {
        ret = 2;
    } else if (item == NULL) {
        ret = 2;
        CDispatcher_SendError2Router(m->disp, "sEventMgr_AppendNewDest(), invalid parameter \"pEvtItem\".");
    } else if (dest == NULL) {
        ret = 2;
        CDispatcher_SendError2Router(m->disp, "sEventMgr_AppendNewDest(), invalid parameter \"pEventDestination\".");
    } else if ((copy = internStarRec_PAL_calloc(StarRec_PAL_strlen(dest) + 1, 1)) == NULL) {
        ret = 1;
        CDispatcher_SendError2Router(m->disp,
                                     "sEventMgr_AppendNewDest(), function call StarRec_PAL_calloc(2) failed.");
    } else if (StarRec_LL_addLast(item->list, copy) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->disp, "sEventMgr_AppendNewDest(), function call StarRec_LL_addLast() failed.");
    } else {
        StarRec_PAL_strcpy(copy, dest);
    }
    return ret;
}
