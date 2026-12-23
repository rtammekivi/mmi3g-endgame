#include "scp.h"

typedef struct RmssRouter {
    void *fn0;
    int (*releaseMsgBuffer)(struct RmssRouter *r, char *msg);
} RmssRouter;

typedef struct RmssSr {
    int a0;
    int a4;
    RmssRouter *router;
    int a[5];
    MsgQueue *queue;
    char *msg;
    int pos;
    int size;
} RmssSr;

typedef struct RmssAttr {
    int a0;
    int flags;
} RmssAttr;

typedef struct RmssOcb {
    RmssAttr *attr;
} RmssOcb;

typedef struct RmssCtp {
    int a[18];
    int offset;
} RmssCtp;

extern const char rmssFile[] __asm__("d_000572c0") __attribute__((visibility("hidden")));

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int resmgr_msgwrite(RmssCtp *ctp, const void *msg, int n, int offset);
int iofunc_attr_lock(RmssAttr *attr);
int iofunc_attr_unlock(RmssAttr *attr);
int sRmssSub_MsgTryGet(RmssSr *p) __asm__("FUN_0003c6ec");
int sRmssSub_MsgSynchRead(RmssSr *p, RmssOcb *ocb, RmssCtp *ctp, int max) __asm__("FUN_0003ca08");

int sRmssSub_MsgSynchRead(RmssSr *s, RmssOcb *ocb, RmssCtp *ctp, int max)
{
    RmssSr *p;
    register RmssSr *q __asm__ ("r4") = s;
    int ret;
    int n;
    int written;
    RmssAttr *attr;

    if (q == NULL) {
        CDM_ThrowMsg(q, "sRmssSub_MsgSynchRead(): invalid parameter \"pRmssSubPriv\".", rmssFile, 1102, 1, 1);
        ret = 1;
    } else if (p = q, ocb == NULL) {
        CDM_ThrowMsg(q, "sRmssSub_MsgSynchRead(): invalid parameter \"pResMgrOcb\".", rmssFile, 1112, 1, 1);
        ret = 1;
    } else if (ctp == NULL) {
        CDM_ThrowMsg(q, "sRmssSub_MsgSynchRead(): invalid parameter \"pResMgrContext\".", rmssFile, 1118, 1, 1);
        ret = 1;
    } else if (max == 0) {
        CDM_ThrowMsg(q, "sRmssSub_MsgSynchRead(): invalid parameter \"uMaxBytesToRead\".", rmssFile, 1124, 1, 1);
        ret = 1;
    } else {
        ret = sRmssSub_MsgTryGet(p);
        if (ret != 0) {
            if (ret != 4) {
                CDM_ThrowMsg(p, "sRmssSub_MsgSynchRead(): sRmssSub_MsgTryGet() failed.", rmssFile, 1147, 1, 1);
            }
        } else {
            n = p->size;
            if ((unsigned int)n > (unsigned int)max) {
                n = max;
            }
            if (n > 0) {
                written = resmgr_msgwrite(ctp, p->msg + p->pos, n, 0);
                if (written != n) {
                    CDM_ThrowMsg(p, "sRmssSub_MsgSynchRead(): resmgr_msgwrite() failed.", rmssFile, 1169, 1, 1);
                    ret = 5;
                } else {
                    ctp->offset = written;
                    p->size -= written;
                    p->pos += written;
                    if (p->size == 0) {
                        if (p->router->releaseMsgBuffer(p->router, p->msg) != 0) {
                            CDM_ThrowMsg(p, "sRmssSub_MsgSynchRead(): pRouter->fpReleaseMsgBuffer() failed.", rmssFile,
                                         1188, 1, 1);
                            ret = 5;
                        } else {
                            attr = ocb->attr;
                            p->msg = NULL;
                            p->size = 0;
                            p->pos = 0;
                            if (iofunc_attr_lock(attr) != 0) {
                                CDM_ThrowMsg(p, "sRmssSub_MsgSynchRead(): iofunc_attr_lock() failed.", rmssFile, 1208, 1,
                                             1);
                                ret = 5;
                            } else {
                                attr->flags |= 2;
                                if (iofunc_attr_unlock(attr) != 0) {
                                    CDM_ThrowMsg(p, "sRmssSub_MsgSynchRead(): iofunc_attr_unlock() failed.", rmssFile,
                                                 1220, 1, 1);
                                    ret = 5;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return ret;
}
