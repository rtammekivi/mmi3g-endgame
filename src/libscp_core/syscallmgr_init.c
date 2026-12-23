#include "scp.h"

typedef struct SysSlot {
    int id;
    void *info;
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
    int nextId;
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
void *sSysCallMgr_ProcessThread(void *arg) __asm__("FUN_00034fc4") __attribute__((visibility("hidden")));
int SysCallMgr_DeInit(SysMgr **pp);

int SysCallMgr_Init(SysMgr **pp, void *disp, unsigned int size, int timeout, int startId)
{
    int ret = 0;
    unsigned int i;
    SysMgr *m;
    int id = startId;

    if (disp == NULL) {
        ret = 2;
    } else if (pp == NULL) {
        ret = 2;
        CDispatcher_SendError2Router(disp, "SysCallMgr_Init(), invalid parameter \"ppHandle\".");
    } else if (*pp != NULL) {
        ret = 2;
        CDispatcher_SendError2Router(disp, "SysCallMgr_Init(), invalid parameter \"*ppHandle\".");
    } else if (size == 0) {
        ret = 2;
        CDispatcher_SendError2Router(disp, "SysCallMgr_Init(), invalid parameter \"size\".");
    } else if (id < 0) {
        ret = 2;
        CDispatcher_SendError2Router(disp, "SysCallMgr_Init(), invalid parameter \"startCallid\".");
    } else if (sysWorker == NULL) {
        sysWorker = internStarRec_PAL_malloc(sizeof(SysWorker));
        if (sysWorker == NULL) {
            ret = 1;
            CDispatcher_SendError2Router(disp, "SysCallMgr_Init(): Error allocating thread data.");
        } else {
            StarRec_PAL_memset(sysWorker->mgrs, 0, sizeof(sysWorker->mgrs));
            sysWorker->count = 0;
            sysWorker->quit = 0;
            if (StarRec_PAL_SemaInit(&sysWorker->sema, 0) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(disp, "SysCallMgr_Init(), function call StarRec_PAL_SemaInit() failed.");
            } else if (StarRec_PAL_ThreadInit(&sysWorker->thread, "sSysCallMgr_ProcessThread", 3) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(disp, "SysCallMgr_Init(), function call StarRec_PAL_ThreadInit() failed.");
            } else if (StarRec_PAL_ThreadCreate(sysWorker->thread, sSysCallMgr_ProcessThread, sysWorker) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(disp, "SysCallMgr_Init(), function call StarRec_PAL_ThreadCreate() failed.");
            }
        }
    }
    if (ret == 0) {
        m = internStarRec_PAL_malloc(sizeof(SysMgr));
        if (m == NULL) {
            ret = 1;
            CDispatcher_SendError2Router(disp, "SysCallMgr_Init(), function call StarRec_PAL_malloc() failed.");
        } else {
            m->a4 = timeout;
            m->mutex = NULL;
            m->slots = NULL;
            m->disp = disp;
            m->count = size;
            m->nextId = id;
            m->slots = internStarRec_PAL_calloc(size, sizeof(SysSlot));
            if (m->slots == NULL) {
                ret = 1;
                CDispatcher_SendError2Router(disp, "SysCallMgr_Init(), function call StarRec_PAL_calloc() failed.");
            } else {
                for (i = 0; i < m->count; i++) {
                    m->slots[i].id = 0;
                    m->slots[i].info = NULL;
                    m->slots[i].sema = NULL;
                    m->slots[i].a12 = 0;
                    m->slots[i].a16 = 0;
                }
                if (StarRec_PAL_MutexInit(&m->mutex) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(disp, "SysCallMgr_Init(), function call StarRec_PAL_MutexInit() failed.");
                } else {
                    for (i = 0; i < m->count; i++) {
                        if (StarRec_PAL_SemaInit(&m->slots[i].sema, 0) != 0) {
                            i = m->count;
                            ret = 1;
                            CDispatcher_SendError2Router(disp, "SysCallMgr_Init(), function call StarRec_PAL_SemaInit() failed.");
                        }
                    }
                }
            }
        }
        if (sysWorker->count < 30) {
            sysWorker->mgrs[sysWorker->count] = m;
            sysWorker->count = sysWorker->count + 1;
        } else {
            ret = 1;
            CDispatcher_SendError2Router(disp, "SysCallMgr_Init(): No space left in instance list.");
        }
        *pp = m;
    }
    if (ret != 0) {
        SysCallMgr_DeInit(pp);
    }
    return ret;
}
