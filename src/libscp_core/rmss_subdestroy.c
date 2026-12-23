#include "scp.h"

typedef struct RmssSdSub {
    int a0[6];
    int chan;
} RmssSdSub;

typedef struct RmssSdNode {
    RmssSdSub *sub;
    struct RmssSdNode *next;
} RmssSdNode;

typedef struct RmssSdCd {
    int a0;
    int a4;
    void *router;
    int a12;
    int a16;
    RmssSdNode *subs;
} RmssSdCd;

typedef struct RmssSd {
    char a0[276];
    RmssSdCd cd;
} RmssSd;

extern const char rmssFile2[] __asm__("d_00055c2c") __attribute__((visibility("hidden")));

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int GCFRouter_RemoveChannel(void *router, int *chan);
int StarRec_RmssSub_DeInit(RmssSdSub **pp) __asm__("FUN_0003ceb4");
int sRmss_SubDestroy(RmssSd *p, RmssSdSub **psub) __asm__("FUN_0003ad84");

static __inline__ int sRmss_SubListRemove(RmssSd *p, RmssSdSub *sub)
{
    int ret = 3;
    RmssSdNode *n;
    RmssSdNode *prev;

    if (sub == NULL) {
        CDM_ThrowMsg(&p->cd, "sRmss_SubListRemove(): invalid parameter \"pRmssSub\".", rmssFile2, 1630, 1, 1);
        ret = 1;
    } else {
        n = p->cd.subs;
        prev = n;
        while (n != NULL && ret == 3) {
            if (n->sub == sub) {
                if (n == prev) {
                    p->cd.subs = n->next;
                } else {
                    prev->next = n->next;
                }
                internStarRec_PAL_free(n);
                n = NULL;
                ret = 0;
            } else {
                prev = n;
                n = n->next;
            }
        }
    }
    return ret;
}

int sRmss_SubDestroy(RmssSd *p, RmssSdSub **psub)
{
    int ret;

    if (p == NULL) {
        CDM_ThrowMsg(NULL, "sRmss_SubDestroy(): invalid parameter \"pRmss\".", rmssFile2, 1844, 1, 1);
        ret = 1;
    } else if (psub == NULL) {
        CDM_ThrowMsg(&p->cd, "sRmss_SubDestroy(): invalid parameter \"ppRmssSub\".", rmssFile2, 1850, 1, 1);
        ret = 1;
    } else if (*psub == NULL) {
        CDM_ThrowMsg(&p->cd, "sRmss_SubDestroy(): invalid parameter \"(*ppRmssSub)\".", rmssFile2, 1856, 1, 1);
        ret = 1;
    } else if (GCFRouter_RemoveChannel(p->cd.router, &(*psub)->chan) != 0) {
        CDM_ThrowMsg(&p->cd, "sRmss_SubDestroy(): GCFRouter_RemoveChannel() failed.", rmssFile2, 1865, 1, 1);
        ret = 5;
    } else {
        ret = sRmss_SubListRemove(p, *psub);
        if (ret != 0) {
            CDM_ThrowMsg(&p->cd, "sRmss_SubDestroy(): sRmss_SubListRemove() failed.", rmssFile2, 1878, 1, 1);
        } else {
            ret = StarRec_RmssSub_DeInit(psub);
            if (ret != 0) {
                CDM_ThrowMsg(&p->cd, "sRmss_SubDestroy(): StarRec_RmssSub_DeInit() failed.", rmssFile2, 1890, 1, 1);
            }
        }
    }
    return ret;
}
