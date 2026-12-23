#include "scp.h"

typedef struct MonitorCom {
    int (*open)(struct MonitorCom *self);
    int (*close)(struct MonitorCom *self);
    int (*send)(struct MonitorCom *self);
    int (*waitConnect)(struct MonitorCom *self);
    int (*receive)(struct MonitorCom *self, void *buf, unsigned int size, int *len);
} MonitorCom;

typedef struct MonitorIfVt {
    int (*init)(MonitorCom **com, void *config);
    void *deInit;
    void *a8;
    void *config;
} MonitorIfVt;

typedef struct MonitorOwner {
    const char *name;
    int a4;
    MonitorIfVt *vt;
} MonitorOwner;

typedef struct MonitorSvc {
    void *disp;
    MonitorOwner *owner;
    int a8[5];
    MonitorCom *com;
    int comStatus;
    int a36[14];
    int receiveEnable;
    int a96[3];
    void *resp;
    int a112[4];
    StarRec_PAL_Sema sema;
} MonitorSvc;

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_SendGCFStruct2Router(void *d, void *gcf);
int GCFStruct_AppendIdentFV(void *gcf, const char *name, const char *value);
int GCFStruct_FreeGCFStruct(void *gcf);
int GCFDecollator_Init(void **decollator, void *cb, void *arg, int *a, int *b);
unsigned int GCFDecollator_NewData(void *decollator, void *data, int len);
int GCFDecollator_DeInit(void **decollator);
int sMonitorSvc_SetComStatus(MonitorSvc *m, int status) __asm__("FUN_00018b84");
int sMonitorSvc_DecollatorCb(void *arg, void *msg) __asm__("FUN_000198f0") __attribute__((visibility("hidden")));
int sMonitorSvc_ReceiveThread(void *arg) __asm__("FUN_00018da8");

const char monitorOk[] __attribute__((visibility("hidden"), aligned(4))) = "MONITOR_OK";
static const char msgCalloc[] __attribute__((aligned(4))) = "receiveThread(): StarRec_PAL_calloc() failed";
static const char msgDecollatorInit[] __attribute__((aligned(4))) = "receiveThread(): GCFDecollator_Init() failed";
static const char msgComInit[] __attribute__((aligned(4))) = "receiveThread(): pfnComInit failed";
static const char msgSetComStatus[] __attribute__((aligned(4))) = "receiveThread(): monitorSvcSetComStatus() failed";
const char monitorError[] __attribute__((visibility("hidden"), aligned(4))) = "MONITOR_ERROR";
const char monitorErrorKey[] __attribute__((visibility("hidden"), aligned(4))) = "monitor_error";

int sMonitorSvc_ReceiveThread(void *arg)
{
    int ret = 0;
    int len = 0;
    void *decollator = NULL;
    int a = 0;
    int b = 0;
    const char *status = monitorOk;
    char *buf;
    MonitorSvc *m;

    if (arg == NULL) {
        ret = 1;
    } else {
        m = arg;
        if ((buf = internStarRec_PAL_calloc(1024, 1)) == NULL) {
            CDispatcher_SendError2Router(m->disp, msgCalloc);
            ret = 1;
        } else if (GCFDecollator_Init(&decollator, sMonitorSvc_DecollatorCb, m, &a, &b) != 0) {
            CDispatcher_SendError2Router(m->disp, msgDecollatorInit);
            ret = 1;
        } else if (m->owner->vt->init(&m->com, m->owner->vt->config) != 0) {
            CDispatcher_SendError2Router(m->disp, msgComInit);
            ret = 1;
        } else if (sMonitorSvc_SetComStatus(m, 1) != 0) {
            CDispatcher_SendError2Router(m->disp, msgSetComStatus);
            ret = 1;
        }
        if (ret != 0) {
            status = monitorError;
            if (m->resp != NULL) {
                if (GCFStruct_AppendIdentFV(m->resp, monitorErrorKey, status) != 0) {
                    CDispatcher_SendError2Router(m->disp, "receiveThread(): GCFStruct_AppendIdentFV() failed.");
                    GCFStruct_FreeGCFStruct(m->resp);
                    ret = 1;
                } else if (CDispatcher_SendGCFStruct2Router(m->disp, m->resp) != 0) {
                    CDispatcher_SendError2Router(m->disp,
                                                 "receiveThread(): CDispatcher_SendGCFStruct2Router() failed.");
                    GCFStruct_FreeGCFStruct(m->resp);
                    ret = 1;
                }
                m->resp = NULL;
            } else if (StarRec_PAL_SemaSignal(m->sema) != 0) {
                CDispatcher_SendError2Router(m->disp, "receiveThread(): StarRec_PAL_SemaSignal() failed.");
                ret = 1;
            }
        } else {
            do {
                if (m->com->open(m->com) != 0) {
                    CDispatcher_SendError2Router(m->disp, "receiveThread(): comOpen() failed");
                    ret = 1;
                    status = monitorError;
                } else if (sMonitorSvc_SetComStatus(m, 2) != 0) {
                    CDispatcher_SendError2Router(m->disp, msgSetComStatus);
                    ret = 1;
                }
                if (m->resp != NULL) {
                    if (GCFStruct_AppendIdentFV(m->resp, monitorErrorKey, status) != 0) {
                        CDispatcher_SendError2Router(m->disp, "receiveThread(): GCFStruct_AppendIdentFV() failed.");
                        GCFStruct_FreeGCFStruct(m->resp);
                        ret = 1;
                    } else if (CDispatcher_SendGCFStruct2Router(m->disp, m->resp) != 0) {
                        CDispatcher_SendError2Router(m->disp,
                                                     "receiveThread(): CDispatcher_SendGCFStruct2Router() failed.");
                        GCFStruct_FreeGCFStruct(m->resp);
                        ret = 1;
                    }
                    m->resp = NULL;
                } else if (StarRec_PAL_SemaSignal(m->sema) != 0) {
                    CDispatcher_SendError2Router(m->disp, "receiveThread(): StarRec_PAL_SemaSignal() failed.");
                    ret = 1;
                }
                if (ret == 0) {
                    if (m->com->waitConnect(m->com) != 0) {
                        if (m->comStatus != 4) {
                            CDispatcher_SendError2Router(m->disp, "receiveThread(): comWaitConnect() failed");
                            ret = 1;
                        }
                    } else if (sMonitorSvc_SetComStatus(m, 3) != 0) {
                        CDispatcher_SendError2Router(m->disp, msgSetComStatus);
                        ret = 1;
                    } else {
                        do {
                            if (m->com->receive(m->com, buf, 1024, &len) != 0 || len == 0) {
                                if (m->comStatus == 3) {
                                    if (sMonitorSvc_SetComStatus(m, 2) != 0) {
                                        CDispatcher_SendError2Router(m->disp, msgSetComStatus);
                                        ret = 1;
                                    }
                                }
                            } else if (m->receiveEnable != 0) {
                                if (GCFDecollator_NewData(decollator, buf, len) > 1) {
                                    CDispatcher_SendError2Router(m->disp,
                                                                 "receiveThread(): GCFDecollator_NewData() failed");
                                }
                            }
                        } while (m->comStatus == 3 && ret == 0);
                    }
                    if (m->comStatus != 4) {
                        if (m->com->close(m->com) != 0) {
                            CDispatcher_SendError2Router(m->disp, "receiveThread(): comClose() failed");
                            ret = 1;
                        } else if (sMonitorSvc_SetComStatus(m, 1) != 0) {
                            CDispatcher_SendError2Router(m->disp, msgSetComStatus);
                            ret = 1;
                        }
                    }
                }
            } while (m->comStatus != 4 && ret == 0);
        }
        if (decollator != NULL) {
            if (GCFDecollator_DeInit(&decollator) != 0) {
                CDispatcher_SendError2Router(m->disp, "receiveThread(): GCFDecollator_DeInit() failed");
                ret = 1;
            }
        }
        internStarRec_PAL_free(buf);
    }
    return ret;
}
