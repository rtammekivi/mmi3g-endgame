#include "scp.h"

typedef struct RmssWrRouter RmssWrRouter;

struct RmssWrRouter {
    int (*requestBuf)(RmssWrRouter *r, int size, char **buf);
    int (*releaseBuf)(RmssWrRouter *r, char *buf);
    int a8;
    int (*tryRouteMsg)(RmssWrRouter *r, int id, char *buf, int flags);
};

typedef struct RmssWrPriv {
    int a0;
    int id;
    RmssWrRouter *router;
} RmssWrPriv;

typedef struct RmssWrAttr {
    int a0;
    int flags;
} RmssWrAttr;

typedef struct RmssWrOcb {
    RmssWrAttr *attr;
    int a4[10];
    RmssWrPriv *priv;
} RmssWrOcb;

typedef struct RmssWrMsg {
    int type;
    int nbytes;
    unsigned int xtype;
    int zero;
} RmssWrMsg;

typedef struct RmssWrCtp {
    int a0[17];
    unsigned int msgMaxSize;
    int status;
} RmssWrCtp;

extern const char rmssFile[] __asm__("d_000572c0") __attribute__((visibility("hidden")));

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int iofunc_write_verify(RmssWrCtp *ctp, RmssWrMsg *msg, RmssWrOcb *ocb, int *nonblock);
int iofunc_attr_lock(RmssWrAttr *attr);
int iofunc_attr_unlock(RmssWrAttr *attr);
int resmgr_msgread(RmssWrCtp *ctp, void *msg, int size, int offset);
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n);
int sRmssSub_RmWrite(RmssWrCtp *ctp, RmssWrMsg *msg, RmssWrOcb *ocb) __asm__("FUN_0003d5c8");

int sRmssSub_RmWrite(RmssWrCtp *ctp, RmssWrMsg *msg, RmssWrOcb *ocb)
{
    int ret = 0;
    char *buf = NULL;
    int rc;
    RmssWrPriv *p;
    RmssWrPriv *q;
    RmssWrAttr *attr;

    if (ocb == NULL) {
        CDM_ThrowMsg(NULL, "StarRec_RmssSub_RmWrite(): invalid parameter \"pResMgrOcb\".", rmssFile, 1663, 1, 1);
        ret = 22;
    } else if ((q = ocb->priv) == NULL) {
        CDM_ThrowMsg(NULL, "StarRec_RmssSub_RmWrite(): invalid parameter \"pRmssSubPriv\".", rmssFile, 1673, 1, 1);
        ret = 22;
    } else if (p = q, msg == NULL) {
        CDM_ThrowMsg(p, "StarRec_RmssSub_RmWrite(): invalid parameter \"pIoWrite\".", rmssFile, 1683, 1, 1);
        ret = 22;
    } else if (ctp == NULL) {
        CDM_ThrowMsg(p, "StarRec_RmssSub_RmWrite(): invalid parameter \"pResMgrContext\".", rmssFile, 1689, 1, 1);
        ret = 22;
    } else if ((ret = iofunc_write_verify(ctp, msg, ocb, NULL)) != 0) {
        CDM_ThrowMsg(p, "StarRec_RmssSub_RmWrite(): iofunc_write_verify() failed.", rmssFile, 1703, 1, 1);
    } else if ((msg->xtype & 0xff) != 0) {
        CDM_ThrowMsg(p, "StarRec_RmssSub_RmWrite(): no extended type information supported.", rmssFile, 1712, 1, 1);
        ret = 89;
    } else if (p->router->requestBuf(p->router, msg->nbytes + 1, &buf) != 0) {
        CDM_ThrowMsg(p, "StarRec_RmssSub_RmWrite(): pRouter->fpRequestMsgBuffer() failed.", rmssFile, 1723, 1, 1);
        ret = 12;
    } else {
        if (msg->nbytes + 16 <= ctp->msgMaxSize) {
            StarRec_PAL_memcpy(buf, msg + 1, msg->nbytes);
        } else if (msg->nbytes != resmgr_msgread(ctp, buf, msg->nbytes, 16)) {
            CDM_ThrowMsg(p, "StarRec_RmssSub_RmWrite(): resmgr_msgread() failed.", rmssFile, 1752, 1, 1);
            ret = 14;
        }
        if (ret == 0) {
            buf[msg->nbytes] = 0;
            rc = p->router->tryRouteMsg(p->router, p->id, buf, 256);
            if (rc != 0) {
                if (rc == 6) {
                    CDM_ThrowMsg(p,
                                 "StarRec_RmssSub_RmWrite(): pRouter->fpTryRouteMsg() failed with error "
                                 "\"ROUTER_ERROR_QUEUE_FULL\" .",
                                 rmssFile, 1776, 1, 1);
                } else {
                    CDM_ThrowMsg(p, "StarRec_RmssSub_RmWrite(): pRouter->fpTryRouteMsg() failed.", rmssFile, 1780, 1,
                                 1);
                }
                ret = 14;
            } else {
                ctp->status = msg->nbytes;
                if (msg->nbytes > 0) {
                    attr = ocb->attr;
                    if ((ret = iofunc_attr_lock(attr)) != 0) {
                        CDM_ThrowMsg(p, "StarRec_RmssSub_RmWrite(): iofunc_attr_lock() failed.", rmssFile, 1806, 1, 1);
                    } else {
                        attr->flags |= 5;
                        if ((ret = iofunc_attr_unlock(attr)) != 0) {
                            CDM_ThrowMsg(p, "StarRec_RmssSub_RmWrite(): iofunc_attr_unlock() failed.", rmssFile, 1819,
                                         1, 1);
                        }
                    }
                }
            }
        }
        if (ret != 0) {
            p->router->releaseBuf(p->router, buf);
        }
    }
    return ret;
}
