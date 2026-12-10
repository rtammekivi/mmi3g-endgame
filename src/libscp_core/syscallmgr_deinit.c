#include "scp.h"

typedef struct SysSlot {
    int id;
    int a4;
    StarRec_PAL_Sema sema;
    int a12;
    int a16;
} SysSlot;

typedef struct SysMgr {
    unsigned int count;
    int a4;
    StarRec_PAL_Mutex mutex;
    SysSlot *slots;
    void *disp;
} SysMgr;

typedef struct SysWorker {
    StarRec_PAL_Sema sema;
    StarRec_PAL_Thread thread;
    int quit;
    SysMgr *mgrs[30];
    unsigned int count;
} SysWorker;

extern SysWorker *sysWorker __asm__("d_00059e08") __attribute__((visibility("hidden")));

int CDispatcher_SendError2Router(void *d, const char *text);

int SysCallMgr_DeInit(SysMgr **pp)
{
    int ret = 0;
    unsigned int i;
    SysMgr *m;

    if (pp == NULL) {
        ret = 2;
    } else if (*pp == NULL) {
        ret = 2;
    } else if (sysWorker == NULL) {
        ret = 1;
    } else {
        m = *pp;
        i = ret;
        if (i < sysWorker->count) {
            do {
                if (sysWorker->mgrs[i] == m) {
                    if (i != sysWorker->count - 1) {
                        sysWorker->mgrs[i] = sysWorker->mgrs[sysWorker->count - 1];
                    }
                    sysWorker->count = sysWorker->count - 1;
                    break;
                }
                i++;
            } while (i < sysWorker->count);
        }
        if (sysWorker->count == 0) {
            sysWorker->quit = 1;
            if (sysWorker->sema != NULL && StarRec_PAL_SemaSignal(sysWorker->sema) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->disp, "SysCallMgr_DeInit(), function call StarRec_PAL_SemaSignal() failed.");
            }
            if (sysWorker->thread != NULL) {
                if (StarRec_PAL_ThreadWait(sysWorker->thread, 0) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->disp, "SysCallMgr_DeInit(), function call StarRec_PAL_ThreadWait() failed.");
                }
                if (StarRec_PAL_ThreadDeInit(&sysWorker->thread) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->disp, "SysCallMgr_DeInit(), function call StarRec_PAL_ThreadDeInit() failed.");
                }
            }
            if (sysWorker->sema != NULL && StarRec_PAL_SemaDeInit(&sysWorker->sema) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->disp, "SysCallMgr_DeInit(), function call StarRec_PAL_SemaDeInit() failed.");
            }
            internStarRec_PAL_free(sysWorker);
            sysWorker = NULL;
        }
        if (m->mutex != NULL && StarRec_PAL_MutexDeInit(&m->mutex) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->disp, "SysCallMgr_DeInit(), function call StarRec_PAL_MutexDeInit() failed.");
        }
        if (m->slots != NULL) {
            for (i = 0; i < m->count; i++) {
                if (StarRec_PAL_SemaDeInit(&m->slots[i].sema) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->disp, "SysCallMgr_DeInit(), function call StarRec_PAL_SemaDeInit() failed.");
                }
            }
            internStarRec_PAL_free(m->slots);
            m->slots = NULL;
        }
        internStarRec_PAL_free(*pp);
        *pp = NULL;
    }
    return ret;
}
