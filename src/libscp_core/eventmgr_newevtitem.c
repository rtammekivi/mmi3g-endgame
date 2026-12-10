#include "scp.h"

typedef struct EvItem {
    char *name;
    void *dests;
} EvItem;

typedef struct EvMgr {
    void *list;
    void *disp;
} EvMgr;

int CDispatcher_SendError2Router(void *d, const char *text);
int StarRec_LL_init(void *list);
int StarRec_LL_addLast(void *list, void *item);
int sEventMgr_NewEvtItem(EvMgr *m, const char *name, const char *dest) __asm__("FUN_000363e0");

int sEventMgr_NewEvtItem(EvMgr *m, const char *name, const char *dest)
{
    int ret = 0;
    EvItem *item;
    char *d;

    if (m == NULL) {
        ret = 2;
    } else if (name == NULL) {
        ret = 2;
        CDispatcher_SendError2Router(m->disp, "sEventMgr_AddNewEvent(), invalid parameter \"pEventName\".");
    } else if (dest == NULL) {
        ret = 2;
        CDispatcher_SendError2Router(m->disp, "sEventMgr_AddNewEvent(), invalid parameter \"pEventDestination\".");
    } else {
        item = internStarRec_PAL_malloc(8);
        if (item == NULL) {
            ret = 1;
            CDispatcher_SendError2Router(m->disp, "sEventMgr_AddNewEvent(), function call StarRec_PAL_malloc() failed.");
        } else {
            StarRec_PAL_memset(item, 0, 8);
            item->name = internStarRec_PAL_calloc(StarRec_PAL_strlen(name) + 1, 1);
            if (item->name == NULL) {
                ret = 1;
                internStarRec_PAL_free(item);
                CDispatcher_SendError2Router(m->disp, "sEventMgr_AddNewEvent(), function call StarRec_PAL_calloc(1) failed.");
            } else {
                d = internStarRec_PAL_calloc(StarRec_PAL_strlen(dest) + 1, 1);
                if (d == NULL) {
                    internStarRec_PAL_free(item->name);
                    item->name = NULL;
                    ret = 1;
                    internStarRec_PAL_free(item);
                    CDispatcher_SendError2Router(m->disp, "sEventMgr_AddNewEvent(), function call StarRec_PAL_calloc(2) failed.");
                } else if (StarRec_LL_init(&item->dests) != 0) {
                    internStarRec_PAL_free(d);
                    internStarRec_PAL_free(item->name);
                    item->name = NULL;
                    ret = 1;
                    internStarRec_PAL_free(item);
                    CDispatcher_SendError2Router(m->disp, "sEventMgr_AddNewEvent(), function call StarRec_LL_init() failed.");
                } else if (StarRec_LL_addLast(item->dests, d) != 0) {
                    internStarRec_PAL_free(d);
                    internStarRec_PAL_free(item->name);
                    item->name = NULL;
                    ret = 1;
                    internStarRec_PAL_free(item);
                    CDispatcher_SendError2Router(m->disp, "sEventMgr_AddNewEvent(), function call StarRec_LL_addLast() failed.");
                } else if (StarRec_LL_addLast(m->list, item) != 0) {
                    internStarRec_PAL_free(d);
                    internStarRec_PAL_free(item->name);
                    item->name = NULL;
                    ret = 1;
                    internStarRec_PAL_free(item);
                    CDispatcher_SendError2Router(m->disp, "sEventMgr_AddNewEvent(), function call StarRec_LL_addLast() failed.");
                } else {
                    StarRec_PAL_strcpy(d, dest);
                    StarRec_PAL_strcpy(item->name, name);
                }
            }
        }
    }
    return ret;
}
