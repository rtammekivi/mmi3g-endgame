#include "scp.h"

typedef struct EvMgrNew {
    int list;
    void *disp;
} EvMgrNew;

int CDispatcher_SendError2Router(void *d, const char *text);
int StarRec_LL_init(void *list);

int EventMgr_Init(EvMgrNew **pp, void *disp)
{
    int ret = 0;
    EvMgrNew *m;

    if (disp == NULL) {
        ret = 2;
    } else if (pp == NULL) {
        ret = 2;
        CDispatcher_SendError2Router(disp, "EventMgr_Init(), invalid parameter \"ppEventMgr\".");
    } else if (*pp != NULL) {
        ret = 2;
        CDispatcher_SendError2Router(disp, "EventMgr_Init(), invalid parameter \"*ppEventMgr\".");
    } else {
        m = internStarRec_PAL_malloc(8);
        if (m == NULL) {
            ret = 1;
            CDispatcher_SendError2Router(disp, "EventMgr_Init(), function call StarRec_PAL_malloc() failed.");
        } else {
            StarRec_PAL_memset(m, 0, 8);
            m->disp = disp;
            if (StarRec_LL_init(m) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(disp, "EventMgr_Init(), function call StarRec_LL_init() failed.");
            } else {
                *pp = m;
            }
        }
    }
    return ret;
}
