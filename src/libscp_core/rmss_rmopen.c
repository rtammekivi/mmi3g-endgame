#include "scp.h"

typedef struct RmssOpSub {
    int a0[6];
    int chan;
} RmssOpSub;

typedef struct RmssOpNode {
    RmssOpSub *sub;
    struct RmssOpNode *next;
} RmssOpNode;

typedef struct RmssOpCd {
    int a0;
    int a4;
    void *router;
    int a12;
    int a16;
    RmssOpNode *subs;
    int a24;
    void *config;
} RmssOpCd;

typedef struct RmssOp {
    char a0[132];
    char mount[144];
    RmssOpCd cd;
} RmssOp;

extern const char rmssFile2[] __asm__("d_00055c2c") __attribute__((visibility("hidden")));

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int GCFRouter_AddChannel(void *router, int *chan);
int iofunc_attr_lock(void *attr);
int iofunc_attr_unlock(void *attr);
int iofunc_open(void *ctp, void *msg, void *attr, void *dattr, void *info);
int iofunc_ocb_attach(void *ctp, void *msg, void *ocb, void *attr, void *funcs);
int StarRec_RmssSub_Init(RmssOpSub **pp, void *config) __asm__("FUN_0003d070");
int sRmss_SubDestroy(RmssOp *p, RmssOpSub **psub) __asm__("FUN_0003ad84");
int sRmss_RmOpen(void *ctp, void *msg, RmssOp *h, void *extra) __asm__("FUN_0003b11c");

static __inline__ int sRmss_SubListAdd(RmssOp *p, RmssOpSub *sub)
{
    int ret = 0;
    RmssOpNode *n;

    if (sub == NULL) {
        CDM_ThrowMsg(&p->cd, "sRmss_SubListAdd(): invalid parameter \"pRmssSub\".", rmssFile2, 1538, 1, 1);
        ret = 1;
    } else {
        n = internStarRec_PAL_calloc(1, sizeof(RmssOpNode));
        if (n == NULL) {
            CDM_ThrowMsg(&p->cd, "sRmss_SubListAdd(): no memory available.", rmssFile2, 1551, 1, 1);
            ret = 2;
        } else {
            n->sub = sub;
            n->next = p->cd.subs;
            p->cd.subs = n;
        }
    }
    return ret;
}

static __inline__ int sRmss_SubCreate(RmssOp *p, RmssOpSub **psub)
{
    int ret;

    ret = StarRec_RmssSub_Init(psub, p->cd.config);
    if (ret != 0) {
        CDM_ThrowMsg(&p->cd, "sRmss_SubCreate(): StarRec_RmssSub_Init() failed.", rmssFile2, 1750, 1, 1);
    } else {
        ret = sRmss_SubListAdd(p, *psub);
        if (ret != 0) {
            CDM_ThrowMsg(&p->cd, "sRmss_SubCreate(): sRmss_SubListAdd() failed.", rmssFile2, 1762, 1, 1);
        } else if (GCFRouter_AddChannel(p->cd.router, &(*psub)->chan) != 0) {
            CDM_ThrowMsg(&p->cd, "sRmss_SubCreate(): GCFRouter_AddChannel() failed.", rmssFile2, 1772, 1, 1);
            ret = 5;
        }
        if (ret != 0) {
            sRmss_SubDestroy(p, psub);
        }
    }
    return ret;
}

int sRmss_RmOpen(void *ctp, void *msg, RmssOp *h, void *extra)
{
    int ret = 0;
    RmssOpSub *sub = NULL;
    void *cdm;

    if (h == NULL) {
        CDM_ThrowMsg(NULL, "sRmss_RmOpen(): invalid parameter \"pResMgrHandle\".", rmssFile2, 768, 1, 1);
        ret = 22;
    } else if (cdm = &h->cd, ctp == NULL) {
        CDM_ThrowMsg(cdm, "sRmss_RmOpen(): invalid parameter \"pResMgrContext\".", rmssFile2, 778, 1, 1);
        ret = 22;
    } else if (msg == NULL) {
        CDM_ThrowMsg(cdm, "sRmss_RmOpen(): invalid parameter \"pIoOpen\".", rmssFile2, 784, 1, 1);
        ret = 22;
    } else if (sRmss_SubCreate(h, &sub) != 0) {
        CDM_ThrowMsg(cdm, "sRmss_RmOpen(): sRmss_SubCreate() failed.", rmssFile2, 793, 1, 1);
        ret = 14;
    } else if (iofunc_attr_lock(h) != 0) {
        CDM_ThrowMsg(cdm, "sRmss_RmOpen(): iofunc_attr_lock() failed.", rmssFile2, 802, 1, 1);
        ret = 14;
    } else {
        if ((ret = iofunc_open(ctp, msg, h, NULL, NULL)) != 0) {
            CDM_ThrowMsg(cdm, "sRmss_RmOpen(): iofunc_open() failed.", rmssFile2, 815, 1, 1);
        } else if ((ret = iofunc_ocb_attach(ctp, msg, sub, h, h->mount)) != 0) {
            CDM_ThrowMsg(cdm, "sRmss_RmOpen(): iofunc_ocb_attach() failed.", rmssFile2, 830, 1, 1);
        }
        if (iofunc_attr_unlock(h) != 0) {
            CDM_ThrowMsg(cdm, "sRmss_RmOpen(): iofunc_attr_unlock() failed.", rmssFile2, 839, 1, 1);
            ret = 14;
        }
    }
    return ret;
}
