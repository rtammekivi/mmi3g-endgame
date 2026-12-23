#include "scp.h"

typedef struct RmssDcPriv {
    int a0[6];
    StarRec_PAL_Mutex mutex;
    int a28[4];
    int msgLen;
} RmssDcPriv;

typedef struct RmssDcOcb {
    int a0[11];
    RmssDcPriv *priv;
} RmssDcOcb;

typedef struct RmssDcMsg {
    int type;
    int dcmd;
    int nbytes;
    int zero;
} RmssDcMsg;

typedef struct RmssDcIov {
    void *base;
    int len;
} RmssDcIov;

typedef struct RmssDcCtp {
    int a0[21];
    RmssDcIov iov[1];
} RmssDcCtp;

extern const char rmssFile[] __asm__("d_000572c0") __attribute__((visibility("hidden")));

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int iofunc_devctl_default(RmssDcCtp *ctp, RmssDcMsg *msg, RmssDcOcb *ocb);
int sRmssSub_MsgTryGet(RmssDcPriv *p) __asm__("FUN_0003c6ec");
int sRmssSub_RmDevCtl(RmssDcCtp *ctp, RmssDcMsg *msg, RmssDcOcb *ocb) __asm__("FUN_0003d8e4");

static __inline__ int sRmssSub_MsgLen(RmssDcPriv *p, int *len)
{
    int ret;

    *len = 0;
    if (p == NULL) {
        CDM_ThrowMsg(NULL, "sRmssSub_MsgLen(): invalid parameter \"pRmssSubPriv\".", rmssFile, 985, 1, 1);
        ret = 1;
    } else {
        ret = sRmssSub_MsgTryGet(p);
        switch (ret) {
        case 0:
            *len = p->msgLen;
            break;
        case 4:
            ret = 0;
            break;
        default:
            CDM_ThrowMsg(p, "sRmssSub_MsgLen(): sRmssSub_MsgTryGet() failed.", rmssFile, 1028, 1, 1);
            break;
        }
    }
    return ret;
}

int sRmssSub_RmDevCtl(RmssDcCtp *ctp, RmssDcMsg *msg, RmssDcOcb *ocb)
{
    int ret;
    int len = 0;
    int handle = 0;
    int *data;
    RmssDcPriv *p;
    RmssDcPriv *q;

    if (ocb == NULL) {
        CDM_ThrowMsg(NULL, "StarRec_RmssSub_RmDevCtl(): invalid parameter \"pResMgrOcb\".", rmssFile, 1867, 1, 1);
        ret = 22;
    } else if ((q = ocb->priv) == NULL) {
        CDM_ThrowMsg(NULL, "StarRec_RmssSub_RmDevCtl(): invalid parameter \"pRmssSubPriv\".", rmssFile, 1877, 1, 1);
        ret = 22;
    } else if (p = q, msg == NULL) {
        CDM_ThrowMsg(p, "StarRec_RmssSub_RmDevCtl(): invalid parameter \"pIoDevCtl\".", rmssFile, 1887, 1, 1);
        ret = 22;
    } else if (ctp == NULL) {
        CDM_ThrowMsg(p, "StarRec_RmssSub_RmDevCtl(): invalid parameter \"pResMgrContext\".", rmssFile, 1893, 1, 1);
        ret = 22;
    } else {
        ret = iofunc_devctl_default(ctp, msg, ocb);
        switch (ret) {
        case (int)0x80000001:
            ret = 0;
            handle = 1;
            break;
        case 0:
            break;
        default:
            CDM_ThrowMsg(p, "StarRec_RmssSub_RmDevCtl(): iofunc_devctl_default() failed.", rmssFile, 1919, 1, 1);
            ret = 14;
            break;
        }
        if (ret == 0 && handle) {
            data = (int *)(msg + 1);
            if (data == NULL) {
                CDM_ThrowMsg(p, "StarRec_RmssSub_RmDevCtl(): invalid parameter \"pData\".", rmssFile, 1936, 1, 1);
                ret = 22;
            } else {
                switch (msg->dcmd) {
                case 0x40040501:
                    if (StarRec_PAL_MutexWait(q->mutex) != 0) {
                        CDM_ThrowMsg(p, "StarRec_RmssSub_RmDevCtl(): StarRec_PAL_MutexWait() failed.", rmssFile, 1952,
                                     1, 1);
                        ret = 14;
                    } else {
                        if (sRmssSub_MsgLen(q, data) != 0) {
                            CDM_ThrowMsg(p, "StarRec_RmssSub_RmDevCtl(): sRmssSub_MsgLen() failed.", rmssFile, 1963, 1,
                                         1);
                            ret = 14;
                        } else {
                            len = sizeof(int);
                        }
                        if (StarRec_PAL_MutexSignal(q->mutex) != 0) {
                            CDM_ThrowMsg(p, "StarRec_RmssSub_RmDevCtl(): StarRec_PAL_MutexSignal() failed.", rmssFile,
                                         1974, 1, 1);
                            ret = 14;
                        }
                    }
                    break;
                default:
                    CDM_ThrowMsg(p, "StarRec_RmssSub_RmDevCtl(): invalid device control message received.", rmssFile,
                                 1982, 1, 1);
                    ret = 89;
                    break;
                }
            }
        }
        if (ret == 0) {
            StarRec_PAL_memset(msg, 0, sizeof(RmssDcMsg));
            msg->nbytes = len;
            ctp->iov[0].base = msg;
            ctp->iov[0].len = len + sizeof(RmssDcMsg);
            ret = -1;
        }
    }
    return ret;
}
