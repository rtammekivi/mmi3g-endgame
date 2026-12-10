#include "scp.h"

typedef struct EvMgr {
    int a0;
    void *disp;
} EvMgr;

int CDispatcher_SendError2Router(void *d, const char *text);
int sEventMgr_GetEvtItem(EvMgr *m, const char *name, void **item) __asm__("FUN_000361d8");
int sEventMgr_AppendNewDest(EvMgr *m, void *item, const char *dest) __asm__("FUN_000362f4");
int sEventMgr_NewEvtItem(EvMgr *m, const char *name, const char *dest) __asm__("FUN_000363e0");

int EventMgr_RegisterEvent(EvMgr *m, const char *name, const char *dest)
{
    int ret = 0;
    void *item = NULL;

    if (m == NULL) {
        ret = 2;
    } else if (name == NULL) {
        ret = 2;
        CDispatcher_SendError2Router(m->disp, "EventMgr_RegisterEvent(), invalid parameter \"pEventName\".");
    } else if (dest == NULL) {
        ret = 2;
        CDispatcher_SendError2Router(m->disp, "EventMgr_RegisterEvent(), invalid parameter \"pEventDestination\".");
    } else if (sEventMgr_GetEvtItem(m, name, &item) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->disp, "EventMgr_RegisterEvent(), function call sEventMgr_GetEvtItem() failed.");
    } else if (item == NULL) {
        ret = sEventMgr_NewEvtItem(m, name, dest);
    } else {
        ret = sEventMgr_AppendNewDest(m, item, dest);
    }
    return ret;
}
