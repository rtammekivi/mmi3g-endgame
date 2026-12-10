#include "scp.h"

typedef struct RmssUnPriv {
    int a0[6];
    StarRec_PAL_Mutex mutex;
    int a28[5];
    int state;
    int rcvid;
} RmssUnPriv;

typedef struct RmssUnOcb {
    int a0[11];
    RmssUnPriv *priv;
} RmssUnOcb;

extern const char rmssFile[] __asm__("d_000572c0") __attribute__((visibility("hidden")));

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int iofunc_unblock_default(void *ctp, void *msg, RmssUnOcb *ocb);
int MsgError(int rcvid, int err);
int *__get_errno_ptr(void);
int sRmssSub_RmUnblock(void *ctp, void *msg, RmssUnOcb *ocb) __asm__("FUN_0003dc0c");

int sRmssSub_RmUnblock(void *ctp, void *msg, RmssUnOcb *ocb)
{
    int ret = 0x80000001;
    RmssUnPriv *p;
    RmssUnPriv *q;

    if (ocb == NULL) {
        CDM_ThrowMsg(NULL, "StarRec_RmssSub_RmUnblock(): invalid parameter \"pResMgrOcb\".", rmssFile, 2033, 1, 1);
    } else if ((p = ocb->priv) == NULL) {
        CDM_ThrowMsg(NULL, "StarRec_RmssSub_RmUnblock(): invalid parameter \"pRmssSubPriv\".", rmssFile, 2042, 1, 1);
    } else if (q = p, msg == NULL) {
        CDM_ThrowMsg(p, "StarRec_RmssSub_RmUnblock(): invalid parameter \"pIoPulse\".", rmssFile, 2051, 1, 1);
    } else if (ctp == NULL) {
        CDM_ThrowMsg(p, "StarRec_RmssSub_RmUnblock(): invalid parameter \"pResMgrContext\".", rmssFile, 2056, 1, 1);
    } else {
        ret = iofunc_unblock_default(ctp, msg, ocb);
        if (ret == 0x80000001) {
            if (StarRec_PAL_MutexWait(p->mutex) != 0) {
                CDM_ThrowMsg(p, "StarRec_RmssSub_RmUnblock(): StarRec_PAL_MutexWait() failed.", rmssFile, 2081, 1, 1);
            } else {
                if (p->state == 1) {
                    if (MsgError(p->rcvid, 9) == -1 && *__get_errno_ptr() != 3)
                        CDM_ThrowMsg(p, "StarRec_RmssSub_RmUnblock(): MsgError() failed.", rmssFile, 2093, 1, 1);
                    p->state = 0;
                }
                if (StarRec_PAL_MutexSignal(p->mutex) != 0)
                    CDM_ThrowMsg(q, "StarRec_RmssSub_RmUnblock(): StarRec_PAL_MutexSignal() failed.", rmssFile, 2104,
                                 1, 1);
            }
        }
    }
    return ret;
}
