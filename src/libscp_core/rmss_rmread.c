#include "scp.h"

typedef struct RmssRdPriv {
    int a0[6];
    StarRec_PAL_Mutex mutex;
    int a28[5];
    int state;
    char ctp[92];
    int nbytes;
    int ocb;
} RmssRdPriv;

typedef struct RmssRdOcb {
    int a0[11];
    RmssRdPriv *priv;
} RmssRdOcb;

typedef struct RmssRdMsg {
    int type;
    int nbytes;
    unsigned int xtype;
} RmssRdMsg;

extern const char rmssFile[] __asm__("d_000572c0") __attribute__((visibility("hidden")));

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int iofunc_read_verify(void *ctp, RmssRdMsg *msg, RmssRdOcb *ocb, int *nonblock);
int sRmssSub_MsgSynchRead(RmssRdPriv *p, RmssRdOcb *ocb, void *ctp, int max) __asm__("FUN_0003ca08");
int sRmssSub_RmRead(void *ctp, RmssRdMsg *msg, RmssRdOcb *ocb) __asm__("FUN_0003d34c");

int sRmssSub_RmRead(void *ctp, RmssRdMsg *msg, RmssRdOcb *ocb)
{
    int ret = 0;
    int nonblock = 0;
    int rc;
    RmssRdPriv *p;
    RmssRdPriv *q;

    if (ocb == NULL) {
        CDM_ThrowMsg(NULL, "StarRec_RmssSub_RmRead(): invalid parameter \"pResMgrOcb\".", rmssFile, 1508, 1, 1);
        ret = 22;
    } else if ((q = ocb->priv) == NULL) {
        CDM_ThrowMsg(NULL, "StarRec_RmssSub_RmRead(): invalid parameter \"pRmssSubPriv\".", rmssFile, 1518, 1, 1);
        ret = 22;
    } else if (p = q, msg == NULL) {
        CDM_ThrowMsg(p, "StarRec_RmssSub_RmRead(): invalid parameter \"pIoRead\".", rmssFile, 1528, 1, 1);
        ret = 22;
    } else if (ctp == NULL) {
        CDM_ThrowMsg(p, "StarRec_RmssSub_RmRead(): invalid parameter \"pResMgrContext\".", rmssFile, 1534, 1, 1);
        ret = 22;
    } else if ((ret = iofunc_read_verify(ctp, msg, ocb, &nonblock)) != 0) {
        CDM_ThrowMsg(p, "StarRec_RmssSub_RmRead(): iofunc_read_verify() failed.", rmssFile, 1548, 1, 1);
    } else if ((msg->xtype & 0xff) != 0) {
        CDM_ThrowMsg(p, "StarRec_RmssSub_RmRead(): no extended type information supported.", rmssFile, 1557, 1, 1);
        ret = 89;
    } else if (StarRec_PAL_MutexWait(p->mutex) != 0) {
        CDM_ThrowMsg(p, "StarRec_RmssSub_RmRead(): StarRec_PAL_MutexWait() failed.", rmssFile, 1566, 1, 1);
        ret = 14;
    } else {
        rc = sRmssSub_MsgSynchRead(p, ocb, ctp, msg->nbytes);
        if (rc != 0) {
            if (rc == 4) {
                if (p->state == 1) {
                    CDM_ThrowMsg(p, "StarRec_RmssSub_RmRead(): asynchronous read flag already set.", rmssFile, 1588,
                                 1, 1);
                    ret = 14;
                } else {
                    p->state = 1;
                    StarRec_PAL_memcpy(p->ctp, ctp, 92);
                    ret = 0x80000000;
                    p->ocb = (int)ocb;
                    p->nbytes = msg->nbytes;
                }
            } else {
                CDM_ThrowMsg(p, "StarRec_RmssSub_RmRead(): sRmssSub_MsgSynchRead() failed.", rmssFile, 1615, 1, 1);
                ret = 14;
            }
        }
        if (StarRec_PAL_MutexSignal(q->mutex) != 0) {
            CDM_ThrowMsg(p, "StarRec_RmssSub_RmRead(): StarRec_PAL_MutexSignal() failed.", rmssFile, 1625, 1, 1);
            ret = 14;
        }
    }
    return ret;
}
