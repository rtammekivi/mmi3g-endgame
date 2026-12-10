#include "scp.h"

typedef struct MsgMgrDe {
    int a0;
    void *items;
    StarRec_PAL_Thread thread;
    StarRec_PAL_Sema sema;
    int a16[3];
    StarRec_PAL_Mutex mutex;
    int state;
} MsgMgrDe;

int GCFMsgMgr_DiscardAll(MsgMgrDe *m);

int GCFMsgMgr_DeInit(MsgMgrDe **pp)
{
    int ret = 0;
    MsgMgrDe *m;

    if (pp == NULL || *pp == NULL) {
        ret = 2;
    } else {
        m = *pp;
        GCFMsgMgr_DiscardAll(m);
        if (m->mutex != NULL) {
            if (StarRec_PAL_MutexWait(m->mutex) != 0) {
                ret = 1;
            }
            m->state = 1;
            if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
                ret = 1;
            }
        } else {
            m->state = 1;
        }
        if (m->sema != NULL) {
            if (StarRec_PAL_SemaSignal(m->sema) != 0) {
                ret = 1;
            }
        }
        if (m->thread != NULL) {
            if (StarRec_PAL_ThreadWait(m->thread, 0) != 0) {
                ret = 1;
            }
            if (StarRec_PAL_ThreadDeInit(&m->thread) != 0) {
                ret = 1;
            }
        }
        if (m->sema != NULL) {
            if (StarRec_PAL_SemaDeInit(&m->sema) != 0) {
                ret = 1;
            }
        }
        if (m->mutex != NULL) {
            if (StarRec_PAL_MutexDeInit(&m->mutex) != 0) {
                ret = 1;
            }
        }
        internStarRec_PAL_free(m->items);
        m->items = NULL;
        internStarRec_PAL_free(m);
        m = NULL;
        *pp = m;
    }
    return ret;
}
