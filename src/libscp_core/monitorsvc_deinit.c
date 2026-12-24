#include "scp.h"

typedef struct MonitorIf {
    int a0;
    int (*stop)(struct MonitorIf *self);
} MonitorIf;

typedef struct MonitorIfVt {
    int a0;
    int (*deInit)(MonitorIf **pp);
} MonitorIfVt;

typedef struct MonitorOwner {
    int a0[2];
    MonitorIfVt *vt;
} MonitorOwner;

typedef struct MonitorHandle {
    void *queue;
} MonitorHandle;

typedef struct MonitorSvc {
    void *disp;
    MonitorOwner *owner;
    int a8;
    StarRec_PAL_Thread receiveThread;
    StarRec_PAL_Thread sendThread;
    StarRec_PAL_Thread readFileThread;
    void *queue;
    MonitorIf *com;
    unsigned int comStatus;
    void *router;
    int mode;
    StarRec_PAL_Mutex mutex44;
    StarRec_PAL_Mutex mutex48;
    int a52[3];
    void *file;
    int a68[3];
    char *fileName;
    int fileOpen;
    int a88[2];
    int routerCb;
    int a100[3];
    MonitorHandle *handle;
    int a116[3];
    StarRec_PAL_Sema sema;
    int receiving;
    int sending;
    int running;
    void *list;
    StarRec_PAL_Mutex mutex148;
    int a152;
    void *parser;
    void *toFile;
    StarRec_PAL_Mutex toFileMutex;
} MonitorSvc;

extern const char monitorFile[] __attribute__((visibility("hidden")));

int CDispatcher_SendError2Router(void *d, const char *text);
void CDC_ThrowMsg(void *d, const char *text, const char *file, int line, int type, int ret);
int GCFRouter_SetMonitorCallback(void *router, void *cb, void *arg);
int MsgQueue_SendMsg(void *queue, void *msg, int type);
int StarRec_PAL_fclose(void *file);
int StarRec_LL_getFirst(void *ll, void *item);
int StarRec_LL_deInit(void *ll);
int sMonitorSvc_SetComStatus(MonitorSvc *m, int status) __asm__("FUN_00018b84");
int sMonitorSvc_ToFileCloseElem(MonitorSvc *m, void **pp) __asm__("FUN_00018c04");
int sMonitorSvc_DrainList(MonitorSvc *m) __asm__("FUN_00019a40");
int monitorSvcDeInit(MonitorSvc **pp);

const char monitorFcloseFailed[] __attribute__((visibility("hidden"), aligned(4))) =
    "sendThread(): StarRec_PAL_fclose() failed.";

static __inline__ int sMonitorSvc_ToFileCloseElems(MonitorSvc *m)
{
    int ret = 0;
    void *item = NULL;
    int rc;

    if (m == NULL) {
        CDC_ThrowMsg(NULL, "sMonitorSvc_ToFileCloseElems(): invalid parameter \"pMonitor\".", monitorFile, 3082, 1, 1);
        ret = 1;
    } else if (m->toFile == NULL) {
        CDC_ThrowMsg(m->disp,
                     "sMonitorSvc_ToFileCloseElems(): invalid parameter "
                     "\"pMonitor->pLLToFileData\".", monitorFile, 3088, 1, 1);
        ret = 1;
    } else {
        do {
            rc = StarRec_LL_getFirst(m->toFile, &item);
            if (rc != 0 && rc != 3) {
                CDC_ThrowMsg(m->disp,
                             "sMonitorSvc_ToFileCloseElems(): StarRec_LL_getFirst() failed.", monitorFile, 3104, 1, 1);
                ret = 1;
            } else if (rc != 3) {
                ret = sMonitorSvc_ToFileCloseElem(m, &item);
                if (ret != 0) {
                    CDC_ThrowMsg(m->disp,
                                 "sMonitorSvc_ToFileCloseElems(): sMonitorSvc_ToFileCloseElem() "
                                 "failed.", monitorFile, 3117, 1, 1);
                }
            }
        } while (rc != 3 && ret == 0);
        if (ret == 0) {
            if (StarRec_LL_deInit(&m->toFile) != 0) {
                CDC_ThrowMsg(m->disp,
                             "sMonitorSvc_ToFileCloseElems(): StarRec_LL_deInit() failed.", monitorFile, 3130, 1, 1);
                ret = 1;
            }
        }
    }
    return ret;
}

int monitorSvcDeInit(MonitorSvc **pp)
{
    int ret = 0;
    int result = 0;
    unsigned int status;
    MonitorSvc *m;

    if (pp == NULL || (m = *pp) == NULL) {
        ret = 1;
    } else {
        if (m->routerCb != 0 && m->sending != 0) {
            if (GCFRouter_SetMonitorCallback(m->router, NULL, NULL) != 0) {
                ret = 1;
            }
        }
        status = m->comStatus;
        if (m->receiving != 0) {
            if (sMonitorSvc_SetComStatus(m, 4) != 0) {
                ret = 1;
            }
        } else {
            m->comStatus = 4;
        }
        m->running = 0;
        if (m->fileOpen != 0) {
            if (StarRec_PAL_fclose(m->file) != 0) {
                CDispatcher_SendError2Router(m->disp, monitorFcloseFailed);
            } else {
                m->fileOpen = 0;
                StarRec_PAL_msleep(50);
            }
        }
        if (ret == 0 && m->readFileThread != NULL) {
            if (StarRec_PAL_ThreadWait(m->readFileThread, (int)&result) != 0) {
                ret = 1;
            }
        }
        if (ret == 0 && m->sending != 0) {
            if (MsgQueue_SendMsg(m->handle->queue, NULL, 256) != 0
                || StarRec_PAL_ThreadWait(m->sendThread, (int)&result) != 0) {
                ret = 1;
            }
        }
        if (ret == 0 && m->receiving != 0) {
            if (status == 2 || status == 3) {
                if (m->com->stop(m->com) != 0) {
                    ret = 1;
                }
            }
            if (ret == 0) {
                if (StarRec_PAL_ThreadWait(m->receiveThread, (int)&result) != 0) {
                    ret = 1;
                }
            }
        }
        if (ret == 0) {
            if (m->queue != NULL) {
                if (MsgQueue_DeInit((MsgQueue **)&m->queue) != 0) {
                    ret = 1;
                }
            }
            if (m->readFileThread != NULL) {
                if (StarRec_PAL_ThreadDeInit(&m->readFileThread) != 0) {
                    ret = 1;
                }
            }
            if (m->sendThread != NULL) {
                if (StarRec_PAL_ThreadDeInit(&m->sendThread) != 0) {
                    ret = 1;
                }
            }
            if (m->receiveThread != NULL) {
                if (StarRec_PAL_ThreadDeInit(&m->receiveThread) != 0) {
                    ret = 1;
                }
            }
            if (m->com != NULL) {
                if (m->owner->vt->deInit(&m->com) != 0) {
                    ret = 1;
                }
            }
            if (sMonitorSvc_DrainList(m) == 0) {
                ret = 1;
            }
            if (m->list != NULL) {
                if (StarRec_LL_deInit(&m->list) != 0) {
                    ret = 1;
                }
            }
            if (m->parser != NULL) {
                if (GCFParse_DeInit(&m->parser) != 0) {
                    ret = 1;
                }
            }
            if (m->toFile != NULL) {
                if (m->toFileMutex != NULL) {
                    if (StarRec_PAL_MutexWait(m->toFileMutex) != 0) {
                        CDC_ThrowMsg(m->disp,
                                     "monitorSvcDeInit(): StarRec_PAL_MutexWait() failed.", monitorFile, 1281, 1, 1);
                    }
                }
                ret = sMonitorSvc_ToFileCloseElems(m);
                if (ret != 0) {
                    CDC_ThrowMsg(m->disp,
                                 "monitorSvcDeInit(): sMonitorSvc_ToFileCloseElems() failed.", monitorFile, 1291, 1, 1);
                }
            }
            if (m->toFileMutex != NULL) {
                if (StarRec_PAL_MutexDeInit(&m->toFileMutex) != 0) {
                    ret = 1;
                }
            }
            if (m->mutex148 != NULL) {
                if (StarRec_PAL_MutexDeInit(&m->mutex148) != 0) {
                    ret = 1;
                }
            }
            if (m->mutex44 != NULL) {
                if (StarRec_PAL_MutexDeInit(&m->mutex44) != 0) {
                    ret = 1;
                }
            }
            if (m->mutex48 != NULL) {
                if (StarRec_PAL_MutexDeInit(&m->mutex48) != 0) {
                    ret = 1;
                }
            }
            if (m->sema != NULL) {
                if (StarRec_PAL_SemaDeInit(&m->sema) != 0) {
                    ret = 1;
                }
            }
            if (m->fileName != NULL) {
                internStarRec_PAL_free(m->fileName);
                m->fileName = NULL;
            }
            internStarRec_PAL_free(m);
            *pp = NULL;
        }
    }
    return ret;
}
