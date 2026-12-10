#include "scp.h"

typedef struct MsgItem {
    int a0;
    int a4;
    int a8;
    int a12;
} MsgItem;

typedef struct MsgMgrIn {
    unsigned int size;
    MsgItem *items;
    StarRec_PAL_Thread thread;
    StarRec_PAL_Sema sema;
    int a16;
    int a20;
    int a24;
    StarRec_PAL_Mutex mutex;
    int state;
} MsgMgrIn;

int sGCFMsgMgr_Thread(void *arg) __asm__("FUN_00035e14") __attribute__((visibility("hidden")));
int GCFMsgMgr_DeInit(MsgMgrIn **pp);

int GCFMsgMgr_Init(MsgMgrIn **pp, unsigned int size, const char *name, int priority)
{
    int ret = 0;
    MsgMgrIn *m = NULL;
    unsigned int i;
    MsgItem *it;
    MsgMgrIn *mgr;

    if (pp == NULL) {
        ret = 2;
    } else if (*pp != NULL) {
        ret = 2;
    } else if (size == 0) {
        ret = 2;
    } else if (name == NULL) {
        ret = 2;
    } else {
        m = internStarRec_PAL_malloc(36);
        if (m == NULL) {
            ret = 4;
        } else {
            StarRec_PAL_memset(m, 0, 36);
            mgr = m;
            mgr->a16 = 0;
            mgr->a20 = 0;
            mgr->items = NULL;
            mgr->mutex = NULL;
            mgr->sema = NULL;
            mgr->size = size;
            mgr->thread = NULL;
            mgr->a24 = 0;
            mgr->state = 0;
            it = internStarRec_PAL_calloc(size, 16);
            mgr->items = it;
            if (it == NULL) {
                ret = 4;
            } else {
                for (i = 0; i < m->size; i++) {
                    m->items[i].a0 = 0;
                    m->items[i].a4 = 0;
                    m->items[i].a8 = 0;
                    m->items[i].a12 = 0;
                }
                if (StarRec_PAL_MutexInit(&m->mutex) != 0) {
                    ret = 1;
                } else if (StarRec_PAL_SemaInit(&m->sema, 0) != 0) {
                    ret = 1;
                } else if (StarRec_PAL_ThreadInit(&m->thread, name, priority) != 0) {
                    ret = 1;
                } else if (StarRec_PAL_ThreadCreate(m->thread, sGCFMsgMgr_Thread, m) != 0) {
                    ret = 1;
                }
            }
            if (ret != 0) {
                GCFMsgMgr_DeInit(&m);
            }
            *pp = m;
        }
    }
    return ret;
}
