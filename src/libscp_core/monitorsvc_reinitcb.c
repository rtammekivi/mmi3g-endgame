#include "scp.h"

extern const char monitorError[] __asm__("d_00043fcc") __attribute__((visibility("hidden")));
extern const char monitorErrorKey[] __asm__("d_00043fdc") __attribute__((visibility("hidden")));

typedef struct RiConn {
    int a0;
    int (*close)(struct RiConn *c);
} RiConn;

typedef struct RiOps {
    int a0;
    int (*deInit)(RiConn **c);
} RiOps;

typedef struct RiCfg {
    int a0;
    int a4;
    RiOps *ops;
} RiCfg;

typedef struct RiSvc {
    void *disp;
    RiCfg *cfg;
    int a8;
    StarRec_PAL_Thread recvThread;
    StarRec_PAL_Thread sendThread;
    int a20;
    int a24;
    RiConn *conn;
    int mode;
    int a36[18];
    int header;
    MsgQueue **queue;
} RiSvc;

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_CreateRespHeader(int *msg, int *header);
int MsgQueue_SendMsg(MsgQueue *queue, void *msg, int timeout);
int sMonitorSvc_SetComStatus(RiSvc *s, int status) __asm__("FUN_00018b84");
int sMonitor_SendFVResp(RiSvc *s, int *msg, const char *key, const char *value, int a, int b) __asm__("FUN_0001afb0");
int sMonitorSvc_ReceiveThread(void *arg) __asm__("FUN_00018da8") __attribute__((visibility("hidden")));
int sMonitorSvc_SendThread(void *arg) __asm__("FUN_0001cd04") __attribute__((visibility("hidden")));
int sMonitorSvc_CBReInit(RiSvc *s, int *msg) __asm__("FUN_0001dfb8");

int sMonitorSvc_CBReInit(RiSvc *s, int *msg)
{
    int ret = 0;
    int status = 0;
    int mode;
    RiSvc *d;

    if (s == NULL) {
        ret = 1;
    } else if (d = s, mode = s->mode, msg == NULL) {
        CDispatcher_SendError2Router(s->disp, "monitorReInitCb(): invalid message.");
        ret = 1;
    } else if (*msg != 1) {
        CDispatcher_SendError2Router(s->disp, "monitorReInitCb(): invalid message type.");
        ret = 1;
    } else if (s->header != 0) {
        if (sMonitor_SendFVResp(s, msg, monitorErrorKey, monitorError, 0, 0) != 0) {
            CDispatcher_SendError2Router(d->disp, "monitorReInitCb(): monitorSvcSendFVResp() failed.");
            ret = 1;
        }
    } else if (sMonitorSvc_SetComStatus(s, 4) != 0) {
        ret = 1;
    } else {
        if (d->sendThread != NULL) {
            if (MsgQueue_SendMsg(*d->queue, NULL, 256) != 0 || StarRec_PAL_ThreadWait(d->sendThread, (int)&status) != 0) {
                ret = 1;
            }
        }
        if (ret == 0) {
            if (d->recvThread != NULL) {
                if (mode == 2 || mode == 3) {
                    if (d->conn->close(d->conn) != 0) {
                        ret = 1;
                    }
                }
                if (ret == 0) {
                    if (StarRec_PAL_ThreadWait(d->recvThread, (int)&status) != 0) {
                        ret = 1;
                    }
                }
            }
            if (ret == 0) {
                if (d->conn != NULL) {
                    if (d->cfg->ops->deInit(&d->conn) != 0) {
                        if (sMonitor_SendFVResp(d, msg, monitorErrorKey, monitorError, 0, 0) != 0) {
                            CDispatcher_SendError2Router(d->disp,
                                                         "monitorReInitCb(): monitorSvcSendFVResp() failed.");
                            ret = 1;
                        }
                    } else if (GCFStruct_CreateRespHeader(msg, &d->header) != 0) {
                        CDispatcher_SendError2Router(d->disp,
                                                     "monitorReInitCb(): GCFStruct_CreateRespHeader() failed.");
                        ret = 1;
                    } else if (sMonitorSvc_SetComStatus(d, 0) != 0 ||
                               StarRec_PAL_ThreadCreate(d->recvThread, sMonitorSvc_ReceiveThread, d) != 0 ||
                               StarRec_PAL_ThreadCreate(d->sendThread, sMonitorSvc_SendThread, d) != 0) {
                        ret = 1;
                    }
                }
            }
        }
    }
    return ret;
}
